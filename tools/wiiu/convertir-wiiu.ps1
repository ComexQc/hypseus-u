<#
  convertir-wiiu.ps1 - prepare Singe games for Hypseus U (Wii U).

  The Wii U cannot decode HD MPEG-2 in real time. This script copies the
  chosen game folders and re-encodes every .m2v video to 480p, keeping
  exactly the same frames (Singe addresses the video by frame number).
  The original files are never modified.

  Usage (from the Hypseus Singe folder, e.g. ...\Singe2):
    powershell -ExecutionPolicy Bypass -File convertir-wiiu.ps1 Maddog_HD CP_HD
  Output: .\wiiu_sd\hypseus\  (copy its content to SD:/hypseus)
  Needs ffmpeg in the PATH:  winget install Gyan.FFmpeg
#>
# every argument is a game folder name (no named parameters, so a .bat
# wrapper can pass them through as-is)
$Games   = @($args)
$Height  = 480
$Quality = 4   # mpeg2 qscale: 2 = best/biggest, 6 = smaller
if ($Games.Count -eq 0) {
    Write-Host "Usage : convertir-wiiu.bat NomDuJeu [AutreJeu ...]" -ForegroundColor Yellow
    exit 1
}

$ErrorActionPreference = 'Stop'
$root = Get-Location
$out  = Join-Path $root 'wiiu_sd\hypseus'

if (-not (Get-Command ffmpeg -ErrorAction SilentlyContinue)) {
    Write-Host "ffmpeg introuvable. Installe-le avec : winget install Gyan.FFmpeg" -ForegroundColor Red
    exit 1
}

# shared folders and the .bat files that point at the chosen games
foreach ($d in 'fonts', 'sound', 'pics', 'bezels') {
    if (Test-Path $d) { robocopy $d (Join-Path $out $d) /E /NFL /NDL /NJH /NJS | Out-Null }
}
New-Item -ItemType Directory -Force (Join-Path $out 'batch') | Out-Null
if (Test-Path 'hypinput.ini') { Copy-Item 'hypinput.ini' $out -Force }

foreach ($g in $Games) {
    $src = Join-Path $root "singe\$g"
    if (-not (Test-Path $src)) { Write-Host "Jeu introuvable : $src" -ForegroundColor Red; continue }
    $dst = Join-Path $out "singe\$g"
    Write-Host "== $g" -ForegroundColor Cyan

    # everything except videos and their (now invalid) .dat index files
    robocopy $src $dst /E /XF *.m2v *.dat /NFL /NDL /NJH /NJS | Out-Null

    Get-ChildItem $src -Recurse -Filter *.m2v | ForEach-Object {
        $rel    = $_.FullName.Substring($src.Length).TrimStart('\')
        $target = Join-Path $dst $rel
        New-Item -ItemType Directory -Force (Split-Path $target) | Out-Null
        if (Test-Path $target) { Write-Host "  deja fait : $rel"; return }
        Write-Host "  conversion : $rel"
        # same frames and frame rate, width kept proportional (multiple of 16)
        & ffmpeg -hide_banner -loglevel error -stats -i $_.FullName `
            -map 0:v:0 -an -fps_mode passthrough `
            -vf "scale=-16:${Height}:flags=bicubic" `
            -c:v mpeg2video -q:v $Quality -g 15 -bf 2 -f mpeg2video $target
        if ($LASTEXITCODE -ne 0) { throw "ffmpeg a echoue sur $rel" }
    }

    # the .bat files that launch this game
    $needle = "singe\$g\"
    foreach ($bat in Get-ChildItem 'batch' -Filter *.bat) {
        $text = [System.IO.File]::ReadAllText($bat.FullName)
        if ($text.IndexOf($needle, [System.StringComparison]::OrdinalIgnoreCase) -ge 0) {
            Copy-Item -LiteralPath $bat.FullName -Destination (Join-Path $out 'batch') -Force
        }
    }
}

Write-Host "Termine. Copie le contenu de $out dans SD:/hypseus" -ForegroundColor Green
