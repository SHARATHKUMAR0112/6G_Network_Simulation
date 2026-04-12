#!/usr/bin/env pwsh
# PowerShell script to run the config demo in WSL

Write-Host "6G THz Network Simulation - Config Demo Runner" -ForegroundColor Cyan
Write-Host "=============================================" -ForegroundColor Cyan
Write-Host ""

# Get the current directory in Windows format
$currentDir = Get-Location
$windowsPath = $currentDir.Path

# Convert Windows path to WSL path
# F:\Agent_Projects\6G_Network_Sim -> /mnt/f/Agent_Projects/6G_Network_Sim
$drive = $windowsPath.Substring(0, 1).ToLower()
$restOfPath = $windowsPath.Substring(2).Replace('\', '/')
$wslPath = "/mnt/$drive$restOfPath"

Write-Host "Running config demo in WSL..." -ForegroundColor Yellow
Write-Host "WSL Path: $wslPath" -ForegroundColor Gray
Write-Host ""

# Run the config demo in WSL
$cmd = "cd '$wslPath/build'; ./config_demo"
wsl bash -c $cmd

$exitCode = $LASTEXITCODE

Write-Host ""
if ($exitCode -eq 0) {
    Write-Host "Config demo completed successfully!" -ForegroundColor Green
} else {
    Write-Host "Config demo failed with exit code: $exitCode" -ForegroundColor Red
    Write-Host ""
    Write-Host "Troubleshooting:" -ForegroundColor Yellow
    Write-Host "1. Make sure WSL is installed: wsl --status" -ForegroundColor Gray
    Write-Host "2. Make sure the project is built: wsl bash -c 'cd $wslPath && ./scripts/build.sh'" -ForegroundColor Gray
    Write-Host "3. Check if config_demo exists: wsl bash -c 'ls -la $wslPath/build/config_demo'" -ForegroundColor Gray
}

Write-Host ""
Write-Host "Press any key to exit..."
$null = $Host.UI.RawUI.ReadKey("NoEcho,IncludeKeyDown")
