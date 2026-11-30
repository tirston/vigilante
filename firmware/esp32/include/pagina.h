// Vigilante — página de controle servida pelo ESP32 (abre no celular).
#pragma once
#include <Arduino.h>

const char PAGINA_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="pt-br">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, user-scalable=no">
<title>Vigilante</title>
<style>
  * { box-sizing: border-box; -webkit-user-select: none; user-select: none; -webkit-touch-callout: none; }
  html, body { height: 100%; }
  body { margin: 0; font-family: system-ui, sans-serif; background: #111; color: #eee;
         display: flex; flex-direction: column; }
  header { padding: 10px 16px; display: flex; justify-content: space-between; align-items: center; }
  #estado { font-size: 14px; opacity: .8; }
  main { flex: 1; display: flex; gap: 12px; padding: 12px; }
  .coluna { flex: 1; display: flex; flex-direction: column; gap: 12px; }
  .linha { flex: 1; display: flex; gap: 12px; }
  button { flex: 1; font-size: 26px; border: 0; border-radius: 16px; background: #2a2a2a;
           color: #eee; touch-action: none; }
  button.ativo { background: #2e7d32; }
  #parar { flex: 0 0 72px; background: #b71c1c; font-size: 20px; font-weight: bold; }
  footer { padding: 12px 16px 20px; }
  input[type=range] { width: 100%; }
</style>
</head>
<body>
<header><strong>Vigilante</strong><span id="estado">conectando...</span></header>
<main>
  <div class="coluna">
    <button data-t="1">&#9650; frente</button>
    <button data-t="-1">&#9660; r&eacute;</button>
  </div>
  <div class="coluna">
    <div class="linha">
      <button data-d="-1">&#9664;</button>
      <button data-d="1">&#9654;</button>
    </div>
    <button id="parar">PARAR</button>
  </div>
</main>
<footer>
  <label>For&ccedil;a: <span id="forcaTxt">60</span>%</label>
  <input id="forca" type="range" min="30" max="100" value="60">
</footer>
<script>
  // t = tracao (-1 re, 0 parado, 1 frente) | d = direcao (-1 esquerda, 0 centro, 1 direita)
  let t = 0, d = 0, ocupado = false, pendente = false;
  const estado = document.getElementById('estado');
  const forca = document.getElementById('forca');
  forca.oninput = () => { document.getElementById('forcaTxt').textContent = forca.value; };

  function enviar() {
    if (ocupado) { pendente = true; return; }
    ocupado = true;
    fetch('/cmd?t=' + (t * forca.value) + '&d=' + d)
      .then(() => { estado.textContent = (t || d) ? 'andando' : 'parado'; })
      .catch(() => { estado.textContent = 'sem conexao'; })
      .finally(() => { ocupado = false; if (pendente) { pendente = false; enviar(); } });
  }

  document.querySelectorAll('button[data-t], button[data-d]').forEach((b) => {
    const eTracao = b.dataset.t !== undefined;
    b.addEventListener('pointerdown', (e) => {
      e.preventDefault();
      b.classList.add('ativo');
      if (eTracao) t = +b.dataset.t; else d = +b.dataset.d;
      enviar();
    });
    ['pointerup', 'pointercancel', 'pointerleave'].forEach((ev) => b.addEventListener(ev, (e) => {
      if (!b.classList.contains('ativo')) return;
      e.preventDefault();
      b.classList.remove('ativo');
      if (eTracao) t = 0; else d = 0;
      enviar();
    }));
  });

  document.getElementById('parar').addEventListener('pointerdown', () => {
    t = 0; d = 0;
    document.querySelectorAll('button.ativo').forEach((b) => b.classList.remove('ativo'));
    enviar();
  });

  // Com botao apertado, repete o comando. Se o celular sumir, o ESP32 para sozinho (failsafe).
  setInterval(() => { if (t || d) enviar(); }, 150);
  enviar();
</script>
</body>
</html>
)HTML";
