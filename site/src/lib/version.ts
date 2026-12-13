// ─────────────────────────────────────────────
// Orbiscreen - Version and changelog access
// https://github.com/shadow-x78/orbiscreen
// ─────────────────────────────────────────────

import { readFileSync } from 'node:fs';
import { resolve } from 'node:path';

import { repoRoot } from './repo-root';

function readReleaseVersion(): string {
  const data = JSON.parse(readFileSync(resolve(repoRoot, 'version.json'), 'utf8'));
  if (typeof data.version !== 'string' || !data.version) {
    throw new Error('version.json: version not found');
  }
  return data.version;
}

function readRustVersion(): string {
  const cargo = readFileSync(resolve(repoRoot, 'Cargo.toml'), 'utf8');
  const match = cargo.match(/^\s*rust-version\s*=\s*"([^"]+)"/m);
  return match ? match[1] : '1.92';
}

export const VERSION = readReleaseVersion();
export const VERSION_TAG = `v${VERSION}`;
export const RUST_VERSION = readRustVersion();
