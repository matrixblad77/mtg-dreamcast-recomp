# Run from the x64 Visual Studio developer shell. All installation files stay
# beside the port source. The GDI and its tracks are read-only inputs.
[CmdletBinding()]
param(
    [string]$Disc,
    [Parameter(ParameterSetName = 'Run')][switch]$RunOnly,
    [Parameter(ParameterSetName = 'Build')][switch]$BuildOnly
)

$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$exe = Join-Path $root 'build/game/magic-the-gathering-recomp.exe'
$local = Join-Path $root '.dreamcomp/local.json'
$config = Join-Path $root 'game/mtg.toml'
$framework = Join-Path $root 'dreamcomp'

function Invoke-Checked {
    param([string]$Program, [string[]]$Arguments)
    & $Program @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "$Program failed with exit code $LASTEXITCODE."
    }
}

if (!$Disc -and (Test-Path -LiteralPath $local -PathType Leaf)) {
    $Disc = (Get-Content -LiteralPath $local -Raw | ConvertFrom-Json).disc
}
if (!$Disc -or [IO.Path]::GetExtension($Disc) -ine '.gdi' -or
    !(Test-Path -LiteralPath $Disc -PathType Leaf)) {
    throw 'Pass -Disc with the path to your English v1.2 .gdi descriptor.'
}
$Disc = (Resolve-Path -LiteralPath $Disc).Path

if (!$RunOnly) {
    # The setup wizard starts from the desktop rather than a developer shell.
    if (!$env:VCToolsInstallDir) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        if (!(Test-Path -LiteralPath $vswhere)) {
            throw 'Install Visual Studio 2022 Build Tools with C++ and Clang. See docs/ALPHA.md.'
        }
        $vsPath = & $vswhere -latest -products '*' -version '[17.0,18.0)' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if (!$vsPath) { throw 'Visual Studio 2022 x64 C++ tools were not found.' }
        $vcvars = Join-Path $vsPath 'VC/Auxiliary/Build/vcvars64.bat'
        $setup = 'call "{0}" >nul && set' -f $vcvars
        $variables = & cmd.exe /d /c $setup
        if ($LASTEXITCODE -ne 0) { throw 'Could not initialize the x64 C++ build tools.' }
        foreach ($variable in $variables) {
            if ($variable -match '^([^=]+)=(.+)$') {
                # On Windows PowerShell, setting an empty value removes the
                # variable. Preserve inherited empty values used by tools.
                [Environment]::SetEnvironmentVariable($Matches[1], $Matches[2], 'Process')
            }
        }
        $llvm = Join-Path $vsPath 'VC/Tools/Llvm/x64/bin'
        $env:Path = "$llvm;$env:Path"
    }
    if ($env:VULKAN_SDK) {
        $env:Path = "$(Join-Path $env:VULKAN_SDK 'Bin');$env:Path"
    }
    foreach ($program in 'git', 'python', 'cmake', 'ninja', 'clang-cl', 'llvm-rc', 'glslc') {
        if (!(Get-Command $program -ErrorAction SilentlyContinue)) {
            throw "Missing $program. See docs/ALPHA.md and open the x64 developer shell."
        }
    }

    $revision = '2f7b7c333e1600ba70c506b86ae1789edf8d5447'
    if (!(Test-Path -LiteralPath $framework)) {
        Invoke-Checked git @('clone', 'https://github.com/danielgomesvieira2000/dreamcomp.git', $framework)
        Invoke-Checked git @('-C', $framework, 'checkout', '--detach', $revision)
    }
    $current = & git -C $framework rev-parse HEAD
    if ($LASTEXITCODE -ne 0 -or $current -ne $revision) {
        throw "The existing Dreamcomp checkout must be at $revision."
    }
    Invoke-Checked git @('-C', $framework, 'submodule', 'update', '--init', '--recursive')

    foreach ($name in 'linear-texture-stride.patch', 'vmu-integrity.patch', 'mtg-frontend-sound-text.patch') {
        $patch = Join-Path $root "patches/dreamcomp/$name"
        # The reverse check is expected to fail on an unpatched checkout.
        $checkErrorPreference = $ErrorActionPreference
        try {
            $ErrorActionPreference = 'Continue'
            & git -C $framework apply --ignore-space-change --reverse --check $patch 2>$null
            $alreadyApplied = $LASTEXITCODE -eq 0
        } finally {
            $ErrorActionPreference = $checkErrorPreference
        }
        if (!$alreadyApplied) {
            Invoke-Checked git @('-C', $framework, 'apply', '--ignore-space-change', '--check', $patch)
            Invoke-Checked git @('-C', $framework, 'apply', '--ignore-space-change', $patch)
        }
    }

    $dc = Join-Path $framework 'tools/dc.py'
    Invoke-Checked python @((Join-Path $PSScriptRoot 'Verify-AlphaGdi.py'), $framework, $Disc, $config)
    Invoke-Checked python @($dc, 'deps')
    $boot = Join-Path $root 'game/extracted/fs/1ST_READ.BIN'
    if (!(Test-Path -LiteralPath $boot)) {
        Invoke-Checked python @($dc, 'setup', $root, '--disc', $Disc)
    } elseif ((Get-FileHash -LiteralPath $boot -Algorithm SHA1).Hash -ne
        '80a9ab2b1759ee5d76555cb9199aa4485dfaeed5') {
        throw 'The existing extracted boot file differs from the tested Alpha input. Use a fresh source folder.'
    }
    $build = Join-Path $root 'build'
    Invoke-Checked cmake @(
        '-S', $root, '-B', $build, '-G', 'Ninja', '-DCMAKE_BUILD_TYPE=Release',
        '-DCMAKE_C_COMPILER=clang-cl', '-DCMAKE_CXX_COMPILER=clang-cl',
        '-DWITH_LZMA_ASM=OFF', "-DDREAMCOMP_DIR=$framework"
    )
    Invoke-Checked cmake @('--build', $build, '--target', 'mtg_boot', '--parallel', '4')
}
if (!(Test-Path -LiteralPath $exe -PathType Leaf)) {
    throw 'The executable has not been built. Run the setup script without -RunOnly.'
}
if ($BuildOnly) {
    Write-Output "Built $exe"
    return
}
if ($RunOnly) {
    Invoke-Checked python @((Join-Path $PSScriptRoot 'Verify-AlphaGdi.py'), $framework, $Disc, $config)
}
if (Get-Process -Name 'magic-the-gathering-recomp' -ErrorAction SilentlyContinue) {
    throw 'Close the open game or launcher before starting another instance.'
}
# Dreamcomp stores the disc selected in its launcher. Let that selection
# control the subsequent game session instead of forcing a CLI override.
Invoke-Checked $exe @('--config', $config, '--launcher')
