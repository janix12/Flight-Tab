param([switch]$Setup, [string]$InstallPort)
$ErrorActionPreference = 'Stop'
if ($PSScriptRoot.Length -gt 15) {
    $letter = 90..69 | ForEach-Object { [char]$_ } | Where-Object { !(Test-Path "${_}:\") } | Select-Object -First 1
    if (!$letter) { throw 'Nincs szabad ideiglenes meghajtóbetűjel.' }
    $drive = "${letter}:"
    $callerDirectory = Get-Location
    subst $drive $PSScriptRoot
    if ($LASTEXITCODE) { throw 'A rövid meghajtóútvonal létrehozása sikertelen.' }
    try { & "$drive\build.ps1" -Setup:$Setup -InstallPort $InstallPort } finally { Set-Location $callerDirectory; subst $drive /D }
    return
}
Set-Location $PSScriptRoot
$toolsRoot = if ($env:FLIGHT_TAB_TOOLS) { $env:FLIGHT_TAB_TOOLS } else { "$PSScriptRoot\.tools" }
$env:ARDUINO_DIRECTORIES_DATA = "$toolsRoot\arduino-data"
$env:ARDUINO_DIRECTORIES_USER = "$toolsRoot\sketchbook"
$env:ARDUINO_DIRECTORIES_DOWNLOADS = "$toolsRoot\downloads"
$cli = "$toolsRoot\arduino-cli\arduino-cli.exe"
$index = 'https://espressif.github.io/arduino-esp32/package_esp32_index.json'
function Check-Result { if ($LASTEXITCODE) { throw "Hibakód: $LASTEXITCODE" } }
if ($Setup) {
    New-Item -ItemType Directory -Force $toolsRoot | Out-Null
    if (!(Test-Path $cli)) {
        Invoke-WebRequest 'https://downloads.arduino.cc/arduino-cli/arduino-cli_1.6.0_Windows_64bit.zip' -OutFile "$toolsRoot/arduino.zip"
        Expand-Archive "$toolsRoot/arduino.zip" "$toolsRoot/arduino-cli"
    }
    & $cli core update-index --additional-urls $index
    Check-Result
    & $cli core install esp32:esp32@3.3.7 --additional-urls $index
    Check-Result
    & $cli lib update-index
    Check-Result
    & $cli lib install 'M5GFX@0.3.0' 'M5Unified@0.3.0' 'M5Unit-ENV@1.7.4' 'TinyGPSPlus@1.0.3' 'ArduinoJson@7.4.2' 'PNGdec@1.1.6' 'SdFat@2.3.0' 'StreamUtils@1.9.2'
    Check-Result
}
$fqbn = 'esp32:esp32:m5stack_tab5:ChipVariant=prev3,PSRAM=enabled,USBMode=hwcdc,CDCOnBoot=cdc,PartitionScheme=app3M_fat9M_16MB'
& $cli compile --jobs 8 --fqbn $fqbn --build-property "compiler.S.extra_flags=-Wa,-I$PSScriptRoot/FlightTab" --build-path "$PSScriptRoot\.tools\build" --output-dir "$PSScriptRoot\firmware" FlightTab
Check-Result

# A chip-specific image and the offline map share the same layout as partitions.csv.
$esptool = "$env:ARDUINO_DIRECTORIES_DATA/packages/esp32/tools/esptool_py/5.1.0/esptool.exe"
$ota = "$env:ARDUINO_DIRECTORIES_DATA/packages/esp32/hardware/esp32/3.3.7/tools/partitions/boot_app0.bin"
$segments = @(
    '0x2000',  'firmware/FlightTab.ino.bootloader.bin',
    '0x8000',  'firmware/FlightTab.ino.partitions.bin',
    '0xe000',  $ota,
    '0x10000', 'firmware/FlightTab.ino.bin',
    '0x6d0000','maps/WORLD.FDM'
)
$worldMap = Get-Content maps/world.json -Raw | ConvertFrom-Json
if ((Get-FileHash maps/WORLD.FDM).Hash -ne $worldMap.sha256 -or (Get-Item maps/WORLD.FDM).Length -ne $worldMap.size) {
    throw 'A világtérkép eltér a firmware-ben rögzített változattól.'
}
& $esptool --chip esp32p4 merge-bin -o firmware/FlightTab-Tab5-full.bin @segments
Check-Result
if ($InstallPort) {
    & $esptool --chip esp32p4 --port $InstallPort --baud 921600 write-flash @segments
    Check-Result
}
