$InputDir = "assets/svg"
$OutputDir = "assets/png"

# Ensure output root exists
if (!(Test-Path -Path $OutputDir)) { New-Item -ItemType Directory -Path $OutputDir | Out-Null }

# Get all SVG files
$svgFiles = Get-ChildItem -Path $InputDir -Recurse -Filter *.svg

foreach ($file in $svgFiles) {
    # Calculate relative path
    $relativePath = $file.FullName.Substring((Get-Item $InputDir).FullName.Length + 1)
    
    # Get folder and name (e.g. "walk" and "00")
    $parentFolder = Split-Path $relativePath -Parent
    $name = [System.IO.Path]::GetFileNameWithoutExtension($file.Name)

    # Define scales
    $scales = @{
        "1" = 96
        "2" = 192
        "4" = 384
    }

    foreach ($scale in $scales.Keys) {
        $dpi = $scales[$scale]
        
        # Construct target path: assets/png/{scale}/{folder}/{name}.png
        $targetFolder = Join-Path $OutputDir (Join-Path $scale $parentFolder)
        if (!(Test-Path -Path $targetFolder)) { New-Item -ItemType Directory -Path $targetFolder -Force | Out-Null }
        
        $targetFile = Join-Path $targetFolder "$name.png"

        # Check if rebuild is needed (if target missing or svg is newer)
        $needsBuild = $false
        if (!(Test-Path $targetFile)) {
            $needsBuild = $true
        } else {
            if ($file.LastWriteTime -gt (Get-Item $targetFile).LastWriteTime) {
                $needsBuild = $true
            }
        }

        if ($needsBuild) {
            Write-Host "Exporting ($scale`x): $relativePath"
            # Call Inkscape
            # Assumes 'inkscape' is in PATH. If not, user needs to add it or specify full path.
            & inkscape "$($file.FullName)" --export-type=png --export-filename="$targetFile" --export-dpi=$dpi
        }
    }
}

Write-Host "Export Complete."
