# Started by build-windows.bat. Gets Python into the project's own folder; tools\switch_build.py does the rest.
# Has to run with the PowerShell 5.1 that Windows comes with; only plain ASCII in this file.
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
$Root = Split-Path -Parent $PSScriptRoot
$PythonUrl = 'https://www.python.org/ftp/python/3.12.10/python-3.12.10-embed-amd64.zip'
$PythonSha256 = '4ACBED6DD1C744B0376E3B1CF57CE906F9DC9E95E68824584C8099A63025A3C3'
$Options = @($args)
$Yes = $Options -contains '--yes'
$OnlyLooking = ($Options -contains '--help') -or ($Options -contains '-h') -or ($Options -contains '--check')

function Stop-Here($Text) {
    Write-Host ''
    Write-Host $Text
    exit 1
}

function Confirm-Step($Question) {
    if ($Yes) { return $true }
    $answer = ([string](Read-Host "$Question [Y/n]")).Trim().ToLower()
    return ($answer -eq '') -or ($answer -eq 'y') -or ($answer -eq 'yes')
}

if (-not [Environment]::Is64BitOperatingSystem) { Stop-Here 'This needs a 64-bit Windows.' }
if (-not (Get-Command curl.exe -CommandType Application -ErrorAction SilentlyContinue)) {
    Stop-Here 'This needs Windows 10 (version 1803 or newer) or Windows 11.'
}

$folder = Join-Path $Root '.deps\python'
$python = Join-Path $folder 'python.exe'
$ready = Join-Path $folder '3dswitchland.ready'
if (-not (Test-Path -LiteralPath $ready)) {
    if ($OnlyLooking) { Stop-Here 'Nothing is installed yet. Start build-windows.bat without options to begin.' }
    Write-Host 'Super Mario 3D Land for the Switch: first what this computer needs.'
    Write-Host ''
    Write-Host 'This script is written in Python. A copy of it (11 MB) goes into the project''s own folder .deps.'
    Write-Host 'Nothing is installed in Windows itself.'
    if (-not (Confirm-Step 'Download it now?')) { Stop-Here 'Nothing was downloaded. The build needs Python.' }
    $downloads = Join-Path $Root '.deps\downloads'
    $archive = Join-Path $downloads 'python.zip'
    New-Item -ItemType Directory -Force -Path $downloads | Out-Null
    try {
        [Net.ServicePointManager]::SecurityProtocol = [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12
        Invoke-WebRequest -UseBasicParsing -Uri $PythonUrl -OutFile $archive
    } catch {
        Stop-Here "Python could not be downloaded: $($_.Exception.Message)`nCheck the internet connection and start the script again."
    }
    if ((Get-FileHash -Algorithm SHA256 -LiteralPath $archive).Hash -ne $PythonSha256) {
        Remove-Item -LiteralPath $archive
        Stop-Here 'Python did not arrive as expected (wrong checksum), so it was deleted. Start the script again.'
    }
    if (Test-Path -LiteralPath $folder) { Remove-Item -LiteralPath $folder -Recurse -Force }
    Expand-Archive -LiteralPath $archive -DestinationPath $folder
    Remove-Item -LiteralPath $archive
    & $python '-c' 'import ctypes, lzma, zipfile'
    if ($LASTEXITCODE -ne 0) { Stop-Here 'The downloaded Python does not run on this computer. The lines above say why.' }
    Set-Content -LiteralPath $ready -Value '3.12.10'
}

# Never pipe or store the output: only then it goes straight to the window, with the questions that end without a new line.
& $python '-X' 'utf8' (Join-Path $PSScriptRoot 'switch_build.py') @Options
exit $LASTEXITCODE
