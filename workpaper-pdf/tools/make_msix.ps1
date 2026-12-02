# Builds the MSIX packages for Workpaper PDF. Run from workpaper-pdf\ after the Release build.
#   dist\WorkpaperPDF-Store.msix  unsigned, for upload to Partner Center (Microsoft signs it). Only when
#                                 msix\store-identity.json holds the real Partner Center values.
#   dist\WorkpaperPDF-Test.msix   signed with a throwaway certificate, so the build can install and launch it.
param(
  [string]$SourceDir = "build\Release",
  [string]$TestPublisher = "CN=WorkpaperPDF Test"
)
$ErrorActionPreference = "Stop"

$kit = Get-ChildItem "${env:ProgramFiles(x86)}\Windows Kits\10\bin\10.*" -Directory | Sort-Object { [version]$_.Name } -Descending |
  Where-Object { Test-Path "$($_.FullName)\x64\makeappx.exe" } | Select-Object -First 1
if (-not $kit) { throw "Windows SDK tools (makeappx) not found" }
$bin = "$($kit.FullName)\x64"
Write-Host "Using Windows SDK tools in $bin"

# Store versions are a.b.c.0 (the last part must be 0).
$m = Select-String -Path src\main.cpp -Pattern 'APP_VERSION L"(\d+)\.(\d+)\.(\d+)'
$g = $m.Matches[0].Groups
$version = "$($g[1].Value).$($g[2].Value).$($g[3].Value).0"
Write-Host "Package version $version"

$id = Get-Content msix\store-identity.json -Raw | ConvertFrom-Json
$storeReady = -not ($id.IdentityName -like "PASTE*" -or $id.Publisher -like "PASTE*" -or $id.PublisherDisplayName -like "PASTE*")

New-Item -ItemType Directory -Force dist | Out-Null

function Build-Package($identityName, $publisher, $publisherDisplay, $out) {
  $layout = "msix-layout"
  if (Test-Path $layout) { Remove-Item $layout -Recurse -Force }
  New-Item -ItemType Directory -Force $layout | Out-Null
  Copy-Item "$SourceDir\WorkpaperPDF.exe", "$SourceDir\pdfium.dll", THIRD-PARTY-NOTICES.txt $layout
  Copy-Item README.md "$layout\README.txt"
  Copy-Item msix\Assets "$layout\Assets" -Recurse
  $xml = (Get-Content msix\AppxManifest.template.xml -Raw).
    Replace("{{IdentityName}}", [Security.SecurityElement]::Escape($identityName)).
    Replace("{{Publisher}}", [Security.SecurityElement]::Escape($publisher)).
    Replace("{{PublisherDisplayName}}", [Security.SecurityElement]::Escape($publisherDisplay)).
    Replace("{{DisplayName}}", "Workpaper PDF").
    Replace("{{Version}}", $version)
  [IO.File]::WriteAllText("$PWD\$layout\AppxManifest.xml", $xml, (New-Object Text.UTF8Encoding $false))

  # resources.pri lets Windows pick the right logo size (scale-200, taskbar sizes).
  Push-Location $layout
  & "$bin\makepri.exe" createconfig /cf ..\priconfig.xml /dq lang-en-US /pv 10.0.0 /o | Out-Host
  if ($LASTEXITCODE -ne 0) { throw "makepri createconfig failed" }
  & "$bin\makepri.exe" new /pr . /cf ..\priconfig.xml /mn AppxManifest.xml /of resources.pri /o | Out-Host
  if ($LASTEXITCODE -ne 0) { throw "makepri new failed" }
  Pop-Location

  & "$bin\makeappx.exe" pack /d $layout /p $out /o | Out-Host
  if ($LASTEXITCODE -ne 0) { throw "makeappx pack failed for $out" }
}

# Test package: same contents, throwaway publisher, signed so Windows will install it.
Build-Package "WorkpaperPDF.Test" $TestPublisher "Workpaper PDF (test)" "dist\WorkpaperPDF-Test.msix"
$cert = New-SelfSignedCertificate -Type Custom -Subject $TestPublisher -KeyUsage DigitalSignature -FriendlyName "Workpaper PDF test" `
  -CertStoreLocation Cert:\CurrentUser\My -TextExtension @("2.5.29.37={text}1.3.6.1.5.5.7.3.3", "2.5.29.19={text}")
& "$bin\signtool.exe" sign /fd SHA256 /sha1 $cert.Thumbprint /s My dist\WorkpaperPDF-Test.msix | Out-Host
if ($LASTEXITCODE -ne 0) { throw "signing the test package failed" }
Export-Certificate -Cert $cert -FilePath dist\WorkpaperPDF-Test.cer | Out-Null

if ($storeReady) {
  Build-Package $id.IdentityName $id.Publisher $id.PublisherDisplayName "dist\WorkpaperPDF-Store.msix"
  Write-Host "Built dist\WorkpaperPDF-Store.msix for Partner Center"
  "store=1" | Set-Content dist\msix-status.txt
} else {
  Write-Host "::warning::msix/store-identity.json still has placeholders, so no Store upload package was built. Fill it in from Partner Center > Product identity."
  "store=0" | Set-Content dist\msix-status.txt
}
