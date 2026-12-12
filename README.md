# Balloone — Grupo 4 · Processo Trainee Titans 2026/2

Robô teleoperado por Wi-Fi, com câmera em primeira pessoa, que estoura balões na Praça Solar da UnB Gama (FCTE). Projeto do Grupo 4 no Processo Trainee 2026/2 da Equipe de Robótica Titans.

**Relatório final:** 11/12/2026 · **Competição:** 12/12/2026

📄 [Relatório final (PDF)](docs/relatorio/Relatorio_Balloone_Grupo4.pdf)

## Como funciona

- Uma **ESP32-WROVER com câmera OV2640** cria a própria rede Wi-Fi, sem roteador nem internet.
- O operador conecta o celular ou o notebook nessa rede e abre **http://192.168.4.1**. A interface vem da própria placa, sem instalar nada.
- A página mostra o vídeo da câmera (MJPEG na porta 81) e envia os comandos de direção (HTTP na porta 80) enquanto o botão ou a tecla estão pressionados.
- Dois motores DC são acionados por uma ponte H **MX1616**. Se ninguém estiver conectado à rede, o robô freia e o LED pisca.

| Comando | Rota | Tecla |
|---|---|---|
| Frente | `/F` | ↑ ou W |
| Ré | `/B` | ↓ ou S |
| Girar à esquerda | `/L` | ← ou A |
| Girar à direita | `/R` | → ou D |
| Reiniciar a placa | `/restart` | — |

## Onde cada coisa mora

| Pasta | Conteúdo |
|---|---|
| [`firmware/`](firmware) | Código da ESP32 (PlatformIO): motores, LED, câmera, servidores e a interface embarcada (`include/Interface.h`) |
| [`testes/teste_camera/`](testes/teste_camera) | Programa de diagnóstico da câmera (PSRAM, pinagem, brownout e vídeo) |
| [`testes/medidor-latencia.html`](testes/medidor-latencia.html) | Página que mede FPS e travamentos do vídeo |
| [`cad/`](cad) | Imagens do modelo do chassi no Autodesk Fusion |
| [`eletronica/`](eletronica) | Esquemático elétrico |
| [`docs/relatorio/`](docs/relatorio) | Relatório final em PDF e o código LaTeX (ABNT) |

## Como gravar o firmware

1. Instale o VS Code e a extensão **PlatformIO IDE**.
2. Abra a pasta `firmware/` no VS Code (File → Open Folder).
3. Conecte a placa por USB e clique em **Upload** (seta → na barra inferior).
4. Abra o **Serial Monitor** a 115200 baud.

A placa usada é a `esp-wrover-kit`. A flag `-DBOARD_HAS_PSRAM` do `platformio.ini` é obrigatória: sem ela a câmera não entrega imagem.

## Como usar

1. Ligue o robô na chave. O LED de energia acende.
2. No celular ou no notebook, conecte na rede **Balloone - Grupo 4**.
3. Abra **http://192.168.4.1** no navegador.
4. Use os botões da tela ou as setas / WASD do teclado.

## Grupo

| Integrante | Área |
|---|---|
| André Luís Livio Alvaro dos Santos | Firmware |
| Heitor Mendes Fernandes | Eletrônica |
| Igor Alves Rodrigues | Interface, testes e organização |
| Italo Araújo Silva | Mecânica (CAD) |
| Lucas Emanuel de Sousa Araújo | Firmware e montagem |
