'use strict';

importScripts(
  './vendor/rom-patcher-js/modules/HashCalculator.js',
  './vendor/rom-patcher-js/modules/BinFile.js',
  './vendor/rom-patcher-js/modules/RomPatcher.format.bps.js'
);

const expected = {
  sourceSize: 16 * 1024 * 1024,
  sourceCRC: 0x1f1c08fb,
  sourceSHA1: 'f3ae088181bf583e55daf962a92bb46f4f1d07b7',
  patchSize: 23320676,
  patchSHA256: '46320860c95f5a72a8f95dd0986c7964c0836f5dcd7a7186c3be0def270f539d',
  targetSize: 32 * 1024 * 1024,
  targetCRC: 0x1804a19d,
  targetSHA256: '0658a24fa05debcf57075e0b939f7bcfe53661f0b9abd97b3c749cfb119c1271'
};

let patch;
let rom;

async function digest(algorithm, bytes) {
  const hash = new Uint8Array(await crypto.subtle.digest(algorithm, bytes));
  return Array.from(hash, byte => byte.toString(16).padStart(2, '0')).join('');
}

async function loadPatch() {
  const response = await fetch('./PokemonTrainerRed.bps' + self.location.search, { credentials: 'omit' });
  if (!response.ok)
    throw new Error('The patch could not be loaded. Reload to try again.');

  const bytes = await response.arrayBuffer();
  if (bytes.byteLength !== expected.patchSize || await digest('SHA-256', bytes) !== expected.patchSHA256)
    throw new Error('The patch failed its size or SHA-256 integrity check.');

  const parsed = BPS.fromFile(new BinFile(bytes));
  if (parsed.sourceSize !== expected.sourceSize || parsed.sourceChecksum !== expected.sourceCRC
      || parsed.targetSize !== expected.targetSize || parsed.targetChecksum !== expected.targetCRC)
    throw new Error('The patch has unexpected ROM validation data.');

  patch = parsed;
  postMessage({ type: 'patch-ready' });
}

async function validateRom(file) {
  rom = undefined;
  if (!file)
    return;
  if (file.size !== expected.sourceSize)
    throw new Error('Incompatible ROM. Select an unmodified 16 MiB Pokémon Emerald USA ROM.');

  const bytes = await file.arrayBuffer();
  const candidate = new BinFile(bytes);
  if (candidate.hashCRC32() !== expected.sourceCRC || await digest('SHA-1', bytes) !== expected.sourceSHA1)
    throw new Error('Incompatible ROM. The checksum does not match Pokémon Emerald USA.');

  rom = candidate;
  postMessage({ type: 'rom-ready' });
}

async function applyPatch() {
  if (!patch || !rom)
    throw new Error('Both the patch and the original ROM must pass validation.');

  postMessage({ type: 'progress', stage: 'Applying patch…', step: 1 });
  const result = patch.apply(rom, true);
  postMessage({ type: 'progress', stage: 'Verifying output…', step: 2 });
  const bytes = result._u8array;
  if (bytes.byteLength !== expected.targetSize || await digest('SHA-256', bytes) !== expected.targetSHA256)
    throw new Error('The output ROM did not pass verification.');

  postMessage({ type: 'done', bytes }, [bytes.buffer]);
}

self.onmessage = async ({ data }) => {
  try {
    if (data.type === 'load')
      await loadPatch();
    else if (data.type === 'validate')
      await validateRom(data.file);
    else if (data.type === 'apply')
      await applyPatch();
  } catch (error) {
    postMessage({ type: 'error', operation: data.type, message: error.message });
  }
};
