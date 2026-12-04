#ifndef Interface_H
#define Interface_H

String interface = R"interface(
<!DOCTYPE html>
<html lang="pt-br">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, user-scalable=no">
  <title>Balloone G4</title>
  <style>
    * { box-sizing: border-box; margin: 0; }
    html, body { height: 100%; }
    body {
      display: flex;
      flex-direction: column;
      background: #0d0606;
      color: #ddd;
      font: 13px sans-serif;
      user-select: none;
      -webkit-user-select: none;
      -webkit-touch-callout: none;
      -webkit-tap-highlight-color: transparent;
    }

    header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      padding: 10px 14px;
      border-bottom: 1px solid #2a1410;
    }
    h1 { font-size: 14px; letter-spacing: 2px; color: #ff4a1c; }
    h1 span { color: #f5a623; font-weight: normal; }

    #info { color: #888; }
    #info::before {
      content: "";
      display: inline-block;
      width: 8px;
      height: 8px;
      margin-right: 6px;
      border-radius: 50%;
      background: #555;
    }
    #info.ok::before { background: #3c3; }
    #info.erro::before { background: #e33; }

    main { flex: 1; display: flex; flex-direction: column; min-height: 0; }

    #video { flex: 1; min-height: 0; position: relative; background: #000; }
    #video img { display: block; width: 100%; height: 100%; object-fit: contain; }
    #video p {
      position: absolute;
      inset: 0;
      display: none;
      align-items: center;
      justify-content: center;
      color: #555;
    }
    #video.sem-sinal p { display: flex; }

    #controles {
      --tam: min(22vw, 84px);
      display: grid;
      grid-template-columns: repeat(3, var(--tam));
      grid-auto-rows: var(--tam);
      gap: 8px;
      place-content: center;
      padding: 16px;
    }
    button {
      display: flex;
      align-items: center;
      justify-content: center;
      border: 1px solid #3a1a12;
      border-radius: 14px;
      background: #1a0b08;
      color: #ff5a2a;
      touch-action: none;
    }
    button.ativo { background: #ff4a1c; color: #0d0606; }

    /* seta desenhada com duas bordas de um quadrado girado */
    button::before {
      content: "";
      width: 16px;
      height: 16px;
      border-top: 4px solid;
      border-right: 4px solid;
    }
    #F { grid-area: 1 / 2; }
    #L { grid-area: 2 / 1; }
    #R { grid-area: 2 / 3; }
    #B { grid-area: 3 / 2; }
    #F::before { transform: rotate(-45deg); margin-top: 8px; }
    #L::before { transform: rotate(-135deg); margin-left: 8px; }
    #R::before { transform: rotate(45deg); margin-right: 8px; }
    #B::before { transform: rotate(135deg); margin-bottom: 8px; }

    /* celular deitado: vídeo na esquerda, botões na direita */
    @media (orientation: landscape) {
      main { flex-direction: row; }
      #controles { --tam: min(22vh, 84px); }
    }
  </style>
</head>
<body>
  <header>
    <h1>BALLOONE <span>TITANS G4</span></h1>
    <div id="info">--</div>
  </header>
  <main>
    <div id="video">
      <img alt="">
      <p>sem vídeo</p>
    </div>
    <div id="controles">
      <button id="F" title="Frente"></button>
      <button id="L" title="Esquerda"></button>
      <button id="R" title="Direita"></button>
      <button id="B" title="Ré"></button>
    </div>
  </main>

  <script>
    const PORTA_VIDEO = 81;
    const TECLAS = {
      ArrowUp: "F", KeyW: "F",
      ArrowDown: "B", KeyS: "B",
      ArrowLeft: "L", KeyA: "L",
      ArrowRight: "R", KeyD: "R"
    };

    const info = document.getElementById("info");
    const video = document.getElementById("video");
    const img = video.querySelector("img");

    let atual = null;     // comando do botão apertado agora
    let ocupado = false;  // ainda esperando a resposta do último pedido
    let repetir = null;
    let dedo = null;
    let tecla = null;

    function enviar(cmd, forcar) {
      // se a ESP ainda não respondeu, pula esse envio em vez de acumular pedidos
      if (ocupado && !forcar) return;
      ocupado = true;

      const inicio = Date.now();
      const ctrl = new AbortController();
      const limite = setTimeout(() => ctrl.abort(), 800);

      fetch("/" + cmd, { cache: "no-store", signal: ctrl.signal })
        .then(r => mostrarStatus(r.ok, Date.now() - inicio))
        .catch(() => mostrarStatus(false))
        .finally(() => {
          clearTimeout(limite);
          ocupado = false;
        });
    }

    function mostrarStatus(ok, ms) {
      info.className = ok ? "ok" : "erro";
      info.textContent = ok ? ms + " ms" : "sem conexão";
    }

    function mover(cmd) {
      if (cmd === atual) return;
      if (atual) document.getElementById(atual).classList.remove("ativo");
      clearInterval(repetir);
      atual = cmd;

      if (cmd) {
        document.getElementById(cmd).classList.add("ativo");
        enviar(cmd, true);
        repetir = setInterval(() => enviar(atual), 150);
      } else {
        enviar("S", true);
      }
    }

    function pararTudo() {
      dedo = null;
      tecla = null;
      mover(null);
    }

    // toque e mouse
    document.querySelectorAll("button").forEach(botao => {
      botao.addEventListener("pointerdown", e => {
        e.preventDefault();
        botao.setPointerCapture(e.pointerId);
        dedo = e.pointerId;
        mover(botao.id);
      });
    });

    function soltar(e) {
      if (e.pointerId === dedo) pararTudo();
    }
    document.addEventListener("pointerup", soltar);
    document.addEventListener("pointercancel", soltar);

    // teclado (setas ou WASD)
    document.addEventListener("keydown", e => {
      const cmd = TECLAS[e.code];
      if (!cmd) return;
      e.preventDefault();
      if (e.repeat) return;
      tecla = e.code;
      mover(cmd);
    });
    document.addEventListener("keyup", e => {
      if (e.code === tecla) pararTudo();
    });

    // se trocar de app ou de aba, o robô para
    window.addEventListener("blur", pararTudo);
    document.addEventListener("visibilitychange", () => {
      if (document.hidden) pararTudo();
    });
    document.addEventListener("contextmenu", e => e.preventDefault());

    // vídeo: se cair, tenta de novo a cada 2 s
    function conectarVideo() {
      img.src = "http://" + location.hostname + ":" + PORTA_VIDEO + "/stream?t=" + Date.now();
    }
    img.onload = () => video.classList.remove("sem-sinal");
    img.onerror = () => {
      video.classList.add("sem-sinal");
      setTimeout(conectarVideo, 2000);
    };
    conectarVideo();
  </script>
</body>
</html>
)interface";

#endif
