// Runs build-web.ps1 with whichever PowerShell there is. What's after -- goes to it:
//   npm run wasm -- -Force
import { spawnSync } from 'node:child_process';
import { dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const script = resolve(dirname(fileURLToPath(import.meta.url)), '..', 'build-web.ps1');
const shells = process.platform === 'win32' ? ['pwsh', 'powershell'] : ['pwsh'];
for (const shell of shells) {
  const result = spawnSync(shell, ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', script, ...process.argv.slice(2)], { stdio: 'inherit' });
  if (result.error?.code === 'ENOENT') continue;
  if (result.error) throw result.error;
  process.exit(result.status ?? 1);
}
console.error("PowerShell isn't installed, so whether the WebAssembly is up to date can't be checked. To build with what's there, use: npm run build");
process.exit(1);
