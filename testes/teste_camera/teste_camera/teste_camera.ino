// Teste da camera da ESP32 (Balloone G4)
//
// O que faz:
//   1. Mostra no Monitor Serial (115200) se a placa tem PSRAM e por que ela reiniciou.
//   2. Tenta ligar a camera com cada pinagem conhecida (Freenove WROVER e AI-Thinker)
//      e diz qual funcionou. Se nenhuma funcionar, o problema NAO e so pinagem.
//   3. Tira algumas fotos de teste e mostra o tamanho e o FPS.
//   4. Cria a rede Wi-Fi "TESTE-CAMERA" (senha 12345678). Conecte e abra
//      http://192.168.4.1 para ver o video ao vivo.
//
// Nao precisa mudar nada no codigo: e so gravar e abrir o Monitor Serial.

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "esp_camera.h"

// ---------------------------------------------------------------- pinagens
struct Pinagem {
  const char *nome;
  int pwdn, reset, xclk, sda, scl;
  int d7, d6, d5, d4, d3, d2, d1, d0;  // Y9..Y2
  int vsync, href, pclk;
};

const Pinagem PINAGENS[] = {
  // Freenove ESP32-WROVER CAM / ESP32-WROVER-DEV (a placa do projeto)
  {"Freenove WROVER (WROVER_KIT)", -1, -1, 21, 26, 27, 35, 34, 39, 36, 19, 18, 5, 4, 25, 23, 22},
  // ESP32-CAM AI-Thinker
  {"AI-Thinker ESP32-CAM", 32, -1, 0, 26, 27, 35, 34, 39, 36, 21, 19, 18, 5, 25, 23, 22},
};
const int N_PINAGENS = sizeof(PINAGENS) / sizeof(PINAGENS[0]);

// ---------------------------------------------------------------- estado
const char *AP_NOME = "TESTE-CAMERA";
const char *AP_SENHA = "12345678";

WebServer servidor(80);
String diagnostico;          // o mesmo texto do Serial, mostrado na pagina
bool cameraOk = false;
const char *pinagemUsada = "nenhuma";

void registrar(const String &s) {
  Serial.println(s);
  diagnostico += s + "\n";
}

const char *motivoReset() {
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON:  return "ligou na energia (normal)";
    case ESP_RST_SW:       return "reinicio por software";
    case ESP_RST_PANIC:    return "TRAVOU (panic/excecao)";
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:      return "watchdog (travou)";
    case ESP_RST_BROWNOUT: return "BROWNOUT: faltou energia! Troque o cabo/porta USB";
    case ESP_RST_EXT:      return "botao de reset";
    default:               return "outro";
  }
}

const char *nomeErro(esp_err_t e) {
  switch (e) {
    case ESP_OK:                return "OK";
    case ESP_ERR_NOT_FOUND:     return "camera NAO encontrada (pinagem errada ou cabo flat solto/invertido)";
    case ESP_ERR_NO_MEM:        return "sem memoria (PSRAM desligada?)";
    case ESP_ERR_INVALID_STATE: return "estado invalido";
    case ESP_ERR_NOT_SUPPORTED: return "sensor nao suportado";
    case ESP_FAIL:              return "falha generica";
    default:                    return esp_err_to_name(e);
  }
}

const char *nomeSensor(uint16_t pid) {
  switch (pid) {
    case OV2640_PID: return "OV2640";
    case OV3660_PID: return "OV3660";
    case OV5640_PID: return "OV5640";
    case OV7725_PID: return "OV7725";
    default:         return "desconhecido";
  }
}

// ---------------------------------------------------------------- camera
esp_err_t tentarPinagem(const Pinagem &p, int xclkHz) {
  camera_config_t c = {};
  c.pin_pwdn = p.pwdn;
  c.pin_reset = p.reset;
  c.pin_xclk = p.xclk;
  c.pin_sccb_sda = p.sda;
  c.pin_sccb_scl = p.scl;
  c.pin_d7 = p.d7; c.pin_d6 = p.d6; c.pin_d5 = p.d5; c.pin_d4 = p.d4;
  c.pin_d3 = p.d3; c.pin_d2 = p.d2; c.pin_d1 = p.d1; c.pin_d0 = p.d0;
  c.pin_vsync = p.vsync;
  c.pin_href = p.href;
  c.pin_pclk = p.pclk;
  c.xclk_freq_hz = xclkHz;
  c.ledc_timer = LEDC_TIMER_0;
  c.ledc_channel = LEDC_CHANNEL_0;
  c.pixel_format = PIXFORMAT_JPEG;
  c.grab_mode = CAMERA_GRAB_LATEST;
  c.jpeg_quality = 12;
  if (psramFound()) {
    c.frame_size = FRAMESIZE_VGA;  // 640x480
    c.fb_location = CAMERA_FB_IN_PSRAM;
    c.fb_count = 2;
  } else {
    c.frame_size = FRAMESIZE_QVGA;  // 320x240, cabe sem PSRAM
    c.fb_location = CAMERA_FB_IN_DRAM;
    c.fb_count = 1;
  }
  return esp_camera_init(&c);
}

// Tira algumas fotos para ver se a camera entrega imagem de verdade
bool testarFotos() {
  int ok = 0;
  size_t menor = SIZE_MAX, maior = 0;
  uint32_t t0 = millis();
  for (int i = 0; i < 10; i++) {
    camera_fb_t *fb = esp_camera_fb_get();
    if (!fb) continue;
    bool jpeg = fb->len > 2 && fb->buf[0] == 0xFF && fb->buf[1] == 0xD8;
    if (jpeg) {
      ok++;
      menor = min(menor, fb->len);
      maior = max(maior, fb->len);
    }
    if (i == 0) registrar("  1a foto: " + String(fb->width) + "x" + String(fb->height) + ", " +
                    String(fb->len) + " bytes, JPEG " + (jpeg ? "valido" : "INVALIDO"));
    esp_camera_fb_return(fb);
  }
  float seg = (millis() - t0) / 1000.0f;
  registrar("  fotos boas: " + String(ok) + "/10, " + String(ok / seg, 1) + " fps");
  if (ok > 0) {
    registrar("  tamanho: " + String(menor) + " a " + String(maior) + " bytes");
    if (maior < 3000) registrar("  AVISO: fotos muito pequenas -> imagem preta? Tire a pelicula da lente / tem luz?");
  }
  return ok > 0;
}

void iniciarCamera() {
  for (int i = 0; i < N_PINAGENS && !cameraOk; i++) {
    const int freqs[] = {20000000, 10000000};
    for (int f = 0; f < 2 && !cameraOk; f++) {
      registrar("Tentando pinagem: " + String(PINAGENS[i].nome) + " (XCLK " + String(freqs[f] / 1000000) + " MHz)");
      esp_err_t e = tentarPinagem(PINAGENS[i], freqs[f]);
      if (e != ESP_OK) {
        registrar("  init falhou: 0x" + String(e, HEX) + " " + nomeErro(e));
        break;  // nem achou o sensor: trocar o clock nao adianta, vai para a proxima pinagem
      }
      sensor_t *s = esp_camera_sensor_get();
      registrar("  sensor encontrado: " + String(nomeSensor(s->id.PID)) + " (PID 0x" + String(s->id.PID, HEX) + ")");
      if (testarFotos()) {
        cameraOk = true;
        pinagemUsada = PINAGENS[i].nome;
      } else {
        registrar("  achou o sensor mas nao veio foto");
        esp_camera_deinit();
      }
    }
  }

  registrar("");
  if (cameraOk) {
    registrar(">>> CAMERA OK com a pinagem: " + String(pinagemUsada));
  } else {
    registrar(">>> CAMERA NAO FUNCIONOU com nenhuma pinagem. Confira:");
    registrar("    - cabo flat bem encaixado, contatos virados para o lado certo, trava fechada");
    registrar("    - a camera e a placa sao as mesmas do projeto (ESP32-WROVER / ESP32-CAM)?");
    registrar("    - PSRAM habilitada (Ferramentas > PSRAM: Enabled) se aparecer 'sem memoria'");
    registrar("    - cabo USB de dados bom, direto no PC (sem hub)");
  }
}

// ---------------------------------------------------------------- web
void paginaInicial() {
  String h = "<!DOCTYPE html><html><head><meta charset='utf-8'>"
             "<meta name='viewport' content='width=device-width,initial-scale=1'>"
             "<title>Teste camera</title><style>body{font-family:sans-serif;background:#111;color:#ddd;margin:10px}"
             "img{max-width:100%;border:1px solid #444}pre{background:#000;padding:8px;white-space:pre-wrap;font-size:12px}"
             "</style></head><body><h2>Teste da camera</h2>";
  if (cameraOk) h += "<img src='/stream'><p><a href='/foto' style='color:#8cf'>foto unica (JPG)</a></p>";
  else h += "<p style='color:#f66'><b>Camera nao iniciou. Veja o diagnostico abaixo.</b></p>";
  h += "<pre>" + diagnostico + "</pre></body></html>";
  servidor.send(200, "text/html", h);
}

void fotoUnica() {
  camera_fb_t *fb = cameraOk ? esp_camera_fb_get() : nullptr;
  if (!fb) { servidor.send(500, "text/plain", "sem foto"); return; }
  servidor.sendHeader("Cache-Control", "no-store");
  servidor.send_P(200, "image/jpeg", (const char *)fb->buf, fb->len);
  esp_camera_fb_return(fb);
}

// Video MJPEG. Prende o servidor enquanto alguem esta assistindo (ok para teste).
void stream() {
  if (!cameraOk) { servidor.send(500, "text/plain", "camera off"); return; }
  WiFiClient cli = servidor.client();
  cli.print("HTTP/1.1 200 OK\r\n"
            "Content-Type: multipart/x-mixed-replace; boundary=quadro\r\n"
            "Cache-Control: no-store\r\n\r\n");
  uint32_t t0 = millis(), quadros = 0;
  while (cli.connected()) {
    camera_fb_t *fb = esp_camera_fb_get();
    if (!fb) { Serial.println("stream: esp_camera_fb_get falhou"); delay(50); continue; }
    cli.printf("--quadro\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n", fb->len);
    cli.write(fb->buf, fb->len);
    cli.print("\r\n");
    esp_camera_fb_return(fb);
    quadros++;
    if (millis() - t0 >= 3000) {
      Serial.printf("stream: %.1f fps\n", quadros * 1000.0f / (millis() - t0));
      t0 = millis();
      quadros = 0;
    }
  }
  Serial.println("stream: cliente saiu");
}

// ---------------------------------------------------------------- main
void setup() {
  Serial.begin(115200);
  delay(1500);  // tempo para abrir o Monitor Serial
  registrar("");
  registrar("===== TESTE DA CAMERA =====");
  registrar("Chip: " + String(ESP.getChipModel()) + " rev " + String(ESP.getChipRevision()));
  registrar("Motivo do reinicio: " + String(motivoReset()));
  if (psramFound()) registrar("PSRAM: OK, " + String(ESP.getPsramSize() / 1024) + " KB");
  else {
    registrar("PSRAM: NAO encontrada! Vou usar 320x240.");
    registrar("  Arduino IDE: Ferramentas > PSRAM: Enabled (ou placa ESP32 Wrover Module)");
    registrar("  PlatformIO: falta build_flags = -DBOARD_HAS_PSRAM -mfix-esp32-psram-cache-issue");
  }
  registrar("");

  iniciarCamera();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_NOME, AP_SENHA);
  servidor.on("/", paginaInicial);
  servidor.on("/foto", fotoUnica);
  servidor.on("/stream", stream);
  servidor.begin();
  registrar("");
  registrar("Wi-Fi: conecte na rede " + String(AP_NOME) + " (senha " + AP_SENHA + ")");
  registrar("e abra http://" + WiFi.softAPIP().toString());
}

void loop() {
  servidor.handleClient();
  delay(2);
}
