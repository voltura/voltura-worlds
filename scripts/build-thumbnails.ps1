param([Parameter(Mandatory)][string]$Destination)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$root = Split-Path $PSScriptRoot
$folder = Split-Path $Destination
New-Item -ItemType Directory -Force $folder | Out-Null
$resources = foreach ($poster in Get-ChildItem "$root/site/assets/*.jpg" | Where-Object BaseName -ne 'social-preview') {
    $source = [Drawing.Image]::FromFile($poster.FullName)
    $thumb = [Drawing.Bitmap]::new(192,108,[Drawing.Imaging.PixelFormat]::Format24bppRgb)
    $graphics = [Drawing.Graphics]::FromImage($thumb)
    try {
        $graphics.InterpolationMode = [Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
        $graphics.DrawImage($source,0,0,192,108)
        $file = Join-Path $folder ($poster.BaseName + '.bmp')
        $thumb.Save($file,[Drawing.Imaging.ImageFormat]::Bmp)
        'WORLD_' + $poster.BaseName.ToUpperInvariant() + ' BITMAP "' + $file.Replace('\','/') + '"'
    } finally {
        $graphics.Dispose()
        $thumb.Dispose()
        $source.Dispose()
    }
}
$resources | Set-Content -LiteralPath $Destination -Encoding utf8NoBOM
