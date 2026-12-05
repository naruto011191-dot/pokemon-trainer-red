'use strict';

const input = document.getElementById('rom');
const apply = document.getElementById('apply');
const compatibility = document.getElementById('compatibility');
const patchStatus = document.getElementById('patch-status');
const progressArea = document.getElementById('progress-area');
const progress = document.getElementById('progress');
const progressLabel = document.getElementById('progress-label');
const result = document.getElementById('result');
let patchReady = false;
let romReady = false;

function status(element, message, state = '') {
  element.textContent = message;
  element.dataset.state = state;
}

function showResult(message, state) {
  result.hidden = false;
  status(result, message, state);
}

function showProgress(stage, step) {
  progressArea.hidden = false;
  progressLabel.textContent = stage;
  progress.value = step;
}

function download(bytes) {
  const url = URL.createObjectURL(new Blob([bytes], { type: 'application/octet-stream' }));
  const link = document.createElement('a');
  link.href = url;
  link.download = 'PokemonTrainerRed.gba';
  document.body.append(link);
  link.click();
  link.remove();
  // Give mobile browsers time to open the download before releasing the Blob.
  setTimeout(() => URL.revokeObjectURL(url), 60_000);
}

function initialize() {
  if (!window.crypto?.subtle || !window.Worker) {
    status(patchStatus, 'Open this site over HTTPS or localhost in a current browser.', 'error');
    return;
  }

  const worker = new Worker('./patch-worker.js' + new URL(document.currentScript.src).search);
  const updateButton = () => { apply.disabled = !(patchReady && romReady); };
  status(patchStatus, 'Loading and verifying…');
  worker.postMessage({ type: 'load' });

  input.addEventListener('change', () => {
    romReady = false;
    updateButton();
    result.hidden = true;
    progressArea.hidden = true;
    const file = input.files[0];
    status(compatibility, file ? 'Checking ROM…' : 'No ROM selected');
    input.disabled = Boolean(file);
    worker.postMessage({ type: 'validate', file });
  });

  apply.addEventListener('click', () => {
    if (!patchReady || !romReady || apply.disabled)
      return;
    apply.disabled = true;
    input.disabled = true;
    result.hidden = true;
    showProgress('Preparing patch…', 0);
    worker.postMessage({ type: 'apply' });
  });

  worker.onmessage = ({ data }) => {
    switch (data.type) {
      case 'patch-ready':
        patchReady = true;
        status(patchStatus, 'Loaded and verified', 'ready');
        input.disabled = false;
        updateButton();
        break;
      case 'rom-ready':
        romReady = true;
        input.disabled = false;
        status(compatibility, 'Compatible · Pokémon Emerald USA', 'ready');
        updateButton();
        break;
      case 'progress':
        showProgress(data.stage, data.step);
        break;
      case 'done':
        showProgress('Complete', 3);
        download(data.bytes);
        showResult('ROM verified. Download started: PokemonTrainerRed.gba', 'ready');
        input.disabled = false;
        updateButton();
        break;
      case 'error':
        if (data.operation === 'load') {
          status(patchStatus, data.message, 'error');
        } else if (data.operation === 'validate') {
          status(compatibility, data.message, 'error');
          input.value = '';
          input.disabled = false;
        } else {
          progressArea.hidden = true;
          showResult(data.message, 'error');
          input.disabled = false;
        }
        updateButton();
        break;
    }
  };

  worker.onerror = () => {
    patchReady = false;
    apply.disabled = true;
    input.disabled = true;
    progressArea.hidden = true;
    status(patchStatus, 'Patcher unavailable. Reload to try again.', 'error');
  };
}

initialize();
