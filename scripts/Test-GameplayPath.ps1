# Run one repeatable visual check with an isolated copy of the player's card.
# Frame numbers for button presses use the guest clock. Screenshot numbers use
# the presentation clock and the log records the corresponding guest frames.
[CmdletBinding()]
param(
    [ValidateSet('Demo', 'Deck', 'Training', 'Starter', 'CardText')][string]$Scenario = 'Demo',
    [ValidateRange(1, 100000)][int]$Frames = 4800,
    [string]$Screenshots = '3200,4100,4700',
    [string]$Press,
    [switch]$BlankCard,
    [string]$SourceVmu = (Join-Path $env:APPDATA 'dreamcomp/mtg/vmu_a1.bin')
)
$ErrorActionPreference = 'Stop'
if ($Scenario -ne 'Demo') {
    # Starter needs a save from before choosing a deck. Deck, Training and
    # CardText use the town fixture with the original white starter deck.
    # The load confirmation defaults to No; Left explicitly selects Yes.
    $loadTown = 'start@1850,down@2000,a@2060,a@2210,left@2350,a@2420,a@2720,a@2820,a@2940'
    if ($Scenario -eq 'Starter') {
        $route = "$loadTown,start@3600,start@4000,a@4300,down@5000"
        $lastFrame = 5350
        $shots = '2390,4370,4700,5200'
    } elseif ($Scenario -in 'Deck', 'CardText') {
        $route = "$loadTown,up@3420,up@3460,up@3500,up@3540,up@3580,a@3750,a@3970,a@4130,a@4280,a@4440,a@4600,a@4760,a@4930"
        $lastFrame = 6000
        $shots = '2390,3600,3880,4850,5200,5800'
        if ($Scenario -eq 'CardText') {
            # Open Edit, inspect Ardent Militia, then choose Card Text.
            $route += ',a@5200,a@5450,down@5750,down@5850,a@5980'
            $lastFrame = 6400
            $shots = '5250,5550,5890,6070,6200'
        }
    } else {
        $route = "$loadTown,up@3420,up@3460,a@3750"
        foreach ($frame in (0..46)) { $route += ',a@' + (3970 + 120 * $frame) }
        $lastFrame = 9850
        $shots = '2390,3800,4550,5300,6150,7000,8100,9650'
    }
    if (!$PSBoundParameters.ContainsKey('Press')) { $Press = $route }
    if (!$PSBoundParameters.ContainsKey('Frames')) { $Frames = $lastFrame }
    if (!$PSBoundParameters.ContainsKey('Screenshots')) { $Screenshots = $shots }
}
if (Get-Process -Name 'magic-the-gathering-recomp' -ErrorAction SilentlyContinue) {
    throw 'Close the current game window before starting another gameplay test.'
}
$root = Split-Path $PSScriptRoot -Parent
$disc = (Get-Content -Raw -LiteralPath "$root/.dreamcomp/local.json" | ConvertFrom-Json).disc
$folder = New-Item -ItemType Directory -Path "$root/.regress/gameplay-$([Guid]::NewGuid().ToString('N'))"
$card = Join-Path $folder.FullName 'test-vmu.bin'
if (!$BlankCard) { Copy-Item -LiteralPath $SourceVmu -Destination $card }
$oldAppData = $env:APPDATA
Push-Location $folder.FullName
try {
    $env:APPDATA = $folder.FullName
    $options = @('--config', "$root/game/mtg.toml", '--disc', $disc,
        '--no-launcher', '--vmu', $card, '--window',
        '--rtc-seed', '123', '--max-frames', $Frames, '--screenshot-at', $Screenshots)
    if ($Press) { $options += @('--press', $Press) }
    if (!$BlankCard) { $options += '--no-create-vmu' }
    Write-Output "Gameplay capture in $($folder.FullName)"
    & "$root/build/game/magic-the-gathering-recomp.exe" @options > 'output.log' 2> 'diagnostics.log'
    if ($LASTEXITCODE) { throw "Game exited with code $LASTEXITCODE. See $($folder.FullName)." }
} finally {
    Pop-Location
    $env:APPDATA = $oldAppData
}
