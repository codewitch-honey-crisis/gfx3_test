# Builds the designer's surface (wasm\) to WebAssembly, only when its inputs changed.
#
# Output: src\designer\wasm (checked in, so the site builds without Emscripten):
#   uix_<format>.js, uix_<format>.wasm   one pair for each pixel format in wasm\CMakeLists.txt
#   inputs.sha256                        fingerprint of the inputs that they were built from
#
# The inputs are wasm\ (minus its build folder), and the src folders of uix and gfx. It works the
# way Espmon's build-web.ps1 does: when a rebuild is needed and there's no Emscripten yet, it
# clones emsdk into .emsdk (gitignored) and installs the version that -EmsdkVersion says.
#
# Needs: git, cmake and ninja. cmake/ninja come from PATH, or from the copies that Visual Studio
# ships (found with vswhere).
#
#   -Force     rebuild whatever the fingerprint says (it reuses wasm\build)
#   -Clean     delete wasm\build first, so that everything compiles again. It implies -Force
#   -UixDir    where uix is, if it isn't ..\uix. gfx is looked for beside it. If there's no uix
#              there, CMake gets the released one from GitHub
#   -UsePath   use the Emscripten that's on PATH already, and not .emsdk

param(
    [string]$EmsdkVersion = "latest",
    [string]$UixDir = "",
    [switch]$UsePath,
    [switch]$Force,
    [switch]$Clean
)

if ($Clean) { $Force = $true }

$scriptRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
if (-not $UixDir) { $UixDir = Join-Path (Split-Path -Parent $scriptRoot) "uix" }
$wasmDir = Join-Path $scriptRoot "wasm"
$buildDir = Join-Path $wasmDir "build"
$outputDir = Join-Path (Join-Path (Join-Path $scriptRoot "src") "designer") "wasm"
$stampPath = Join-Path $outputDir "inputs.sha256"
$emsdkDir = Join-Path $scriptRoot ".emsdk"
# Windows PowerShell 5 has no $IsWindows, and is only on Windows
$onWindows = ($PSVersionTable.PSVersion.Major -lt 6) -or $IsWindows

$inputDirs = @($wasmDir)
if (Test-Path $UixDir) {
    $UixDir = (Resolve-Path $UixDir).Path
    $inputDirs += Join-Path $UixDir "src"
    $gfxSource = Join-Path (Join-Path (Split-Path -Parent $UixDir) "gfx") "src"
    if (Test-Path $gfxSource) { $inputDirs += $gfxSource }
}

# Folders (anywhere under the input dirs) that are never inputs
$excludeFolders = @("build", ".git", ".vs", ".vscode")

Write-Host "Checking if the WebAssembly build is needed..." -ForegroundColor Cyan

# One hash over every input file's path and content, with line endings normalized. The paths are
# relative to each input folder, so moving the folders doesn't count as a change.
function Get-InputFingerprint {
    $sha = [System.Security.Cryptography.SHA256]::Create()
    $latin1 = [System.Text.Encoding]::GetEncoding(28591)
    $lines = [System.Collections.Generic.List[string]]::new()
    $number = 0
    foreach ($dir in $inputDirs) {
        $root = (Resolve-Path $dir).Path.TrimEnd('\', '/')
        foreach ($file in Get-ChildItem -Path $root -Recurse -File -ErrorAction SilentlyContinue) {
            $relative = $file.FullName.Substring($root.Length + 1).Replace('\', '/')
            $parts = $relative -split '/'
            $skip = $false
            for ($i = 0; $i -lt $parts.Length - 1; $i++) {
                if ($excludeFolders -contains $parts[$i]) { $skip = $true; break }
            }
            if ($skip) { continue }
            $text = $latin1.GetString([System.IO.File]::ReadAllBytes($file.FullName)).Replace("`r`n", "`n")
            $hash = [System.BitConverter]::ToString($sha.ComputeHash($latin1.GetBytes($text))).Replace("-", "")
            $lines.Add("$number/$relative $hash")
        }
        $number++
    }
    if ($lines.Count -eq 0) { return $null }
    # (ordinal, so that it's the same order whatever the computer's language is)
    $sorted = $lines.ToArray()
    [System.Array]::Sort($sorted, [System.StringComparer]::Ordinal)
    $all = [System.Text.Encoding]::UTF8.GetBytes(($sorted -join "`n"))
    return [System.BitConverter]::ToString($sha.ComputeHash($all)).Replace("-", "").ToLowerInvariant()
}

# Finds a tool on PATH, else in Visual Studio's bundled CMake folder.
function Find-Tool([string]$Name, [string]$VsRelative) {
    $cmd = Get-Command $Name -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
    if (-not $onWindows) { return $null }
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (Test-Path $vswhere) {
        $vs = & $vswhere -latest -prerelease -products * -property installationPath | Select-Object -First 1
        if ($vs) {
            $candidate = Join-Path $vs $VsRelative
            if (Test-Path $candidate) { return $candidate }
        }
    }
    return $null
}

# Makes sure an Emscripten SDK is installed in .emsdk and its environment is
# loaded into this process.
function Initialize-Emsdk {
    if ($UsePath) {
        if (-not (Get-Command emcmake -ErrorAction SilentlyContinue)) { throw "-UsePath was given, and emcmake isn't on PATH" }
        return
    }
    $emsdk = Join-Path $emsdkDir $(if ($onWindows) { "emsdk.bat" } else { "emsdk" })
    if (-not (Test-Path $emsdk)) {
        Write-Host "Installing the Emscripten SDK into $emsdkDir ..." -ForegroundColor Yellow
        & git clone --depth 1 https://github.com/emscripten-core/emsdk.git $emsdkDir
        if ($LASTEXITCODE -ne 0) { throw "git clone of emsdk failed" }
    }
    $marker = Join-Path $emsdkDir ".uix-installed"
    $installed = if (Test-Path $marker) { (Get-Content $marker -Raw).Trim() } else { "" }
    if ($installed -ne $EmsdkVersion) {
        Write-Host "emsdk install/activate $EmsdkVersion ..." -ForegroundColor Yellow
        & $emsdk install $EmsdkVersion
        if ($LASTEXITCODE -ne 0) { throw "emsdk install $EmsdkVersion failed" }
        & $emsdk activate $EmsdkVersion
        if ($LASTEXITCODE -ne 0) { throw "emsdk activate $EmsdkVersion failed" }
        [System.IO.File]::WriteAllText($marker, "$EmsdkVersion`n")
    }
    # Loads EMSDK, PATH etc. into this PowerShell session
    . (Join-Path $emsdkDir "emsdk_env.ps1") | Out-Null
    if (-not (Get-Command emcmake -ErrorAction SilentlyContinue)) {
        throw "emcmake not found after loading $emsdkDir\emsdk_env.ps1"
    }
}

foreach ($dir in $inputDirs) { Write-Host "  - $dir" -ForegroundColor Gray }
$fingerprint = Get-InputFingerprint
if (-not $fingerprint) {
    Write-Warning "No input files found!"
    exit 1
}

if ($Force) {
    Write-Host "`nA rebuild was asked for." -ForegroundColor Yellow
}
elseif (-not (Test-Path (Join-Path $outputDir "*.wasm"))) {
    Write-Host "`nThere's no output yet. Build is required." -ForegroundColor Yellow
}
elseif (-not (Test-Path $stampPath)) {
    Write-Host "`nNo record of what the output was built from. Build is required." -ForegroundColor Yellow
}
elseif ((Get-Content $stampPath -Raw).Trim() -ne $fingerprint) {
    Write-Host "`nThe inputs changed since the last build. Build is required." -ForegroundColor Yellow
}
else {
    Write-Host "`nThe WebAssembly is up to date. Skipping build." -ForegroundColor Green
    exit 0
}

# A failed build must not leave a stamp saying the old output matches the new inputs
if (Test-Path $stampPath) { Remove-Item $stampPath -Force }

try {
    $cmake = Find-Tool "cmake" "Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
    if (-not $cmake) { throw "cmake not found on PATH or in Visual Studio" }
    $ninja = Find-Tool "ninja" "Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe"
    if (-not $ninja) { throw "ninja not found on PATH or in Visual Studio" }

    Initialize-Emsdk

    if ($Clean -and (Test-Path $buildDir)) {
        Write-Host "Deleting $buildDir for a clean build..." -ForegroundColor Yellow
        Remove-Item $buildDir -Recurse -Force
    }

    # (forward slashes, as CMake would take a backslash for an escape)
    $uixArgument = "-DUIX_DIR=" + $UixDir.Replace('\', '/')
    & emcmake $cmake -S $wasmDir -B $buildDir -G Ninja "-DCMAKE_MAKE_PROGRAM=$ninja" -DCMAKE_BUILD_TYPE=Release $uixArgument
    if ($LASTEXITCODE -ne 0) { throw "CMake configure (emcmake) failed" }
    & $cmake --build $buildDir
    if ($LASTEXITCODE -ne 0) { throw "WebAssembly build failed" }

    if (-not (Test-Path $outputDir)) { New-Item -ItemType Directory -Path $outputDir | Out-Null }
    Copy-Item (Join-Path $buildDir "uix_*.js") $outputDir -Force
    Copy-Item (Join-Path $buildDir "uix_*.wasm") $outputDir -Force
}
catch {
    Write-Host "ERROR: $_" -ForegroundColor Red
    exit 1
}

# Record what this output was built from
[System.IO.File]::WriteAllText($stampPath, "$fingerprint`n", [System.Text.UTF8Encoding]::new($false))
Write-Host "`nBuild completed. The output is in $outputDir" -ForegroundColor Green
