# Flash CYD-OBD-BLE to a 2.8" CYD over USB (CH340). Usage: .\flash.ps1  [-Port COM9]
param([string]$Port)
$ErrorActionPreference = 'Stop'
$bin = Join-Path $PSScriptRoot 'bin'
if (-not $Port) {
  $dev = Get-PnpDevice -Class Ports -PresentOnly | Where-Object { $_.FriendlyName -match 'CH340|CH9102|CP210' } | Select-Object -First 1
  if (-not $dev) { throw 'No CYD found (CH340 / CH9102 / CP210x). Plug it in or pass -Port COMx.' }
  $Port = [regex]::Match($dev.FriendlyName, 'COM\d+').Value
}
Write-Host "Flashing CYD-OBD-BLE on $Port"
& "$env:USERPROFILE\.platformio\penv\Scripts\python.exe" -m esptool --chip esp32 --port $Port --baud 921600 write-flash `
  0x1000 "$bin\bootloader.bin" 0x8000 "$bin\partitions.bin" 0xe000 "$bin\boot_app0.bin" 0x10000 "$bin\firmware.bin"
