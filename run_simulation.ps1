#!/usr/bin/env pwsh
# PowerShell script to run a simulation in WSL

param(
    [string]$Config = "configs/nanoscale.json",
    [switch]$Verbose,
    [switch]$Help
)

if ($Help) {
    Write-Host "6G THz Network Simulation Runner" -ForegroundColor Cyan
    Write-Host "================================" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "Usage: .\run_simulation.ps1 [-Config <path>] [-Verbose] [-Help]" -ForegroundColor White
    Write-Host ""
    Write-Host "Parameters:" -ForegroundColor Yellow
    Write-Host "  -Config <path>   Path to configuration file (default: configs/nanoscale.json)" -ForegroundColor Gray
    Write-Host "  -Verbose         Enable verbose output" -ForegroundColor Gray
    Write-Host "  -Help            Show this help message" -ForegroundColor Gray
    Write-Host ""
    Write-Host "Examples:" -ForegroundColor Yellow
    Write-Host "  .\run_simulation.ps1" -ForegroundColor Gray
    Write-Host "  .\run_simulation.ps1 -Config configs/macroscale.yaml" -ForegroundColor Gray
    Write-Host "  .\run_simulation.ps1 -Config configs/high_density.json -Verbose" -ForegroundColor Gray
    Write-Host ""
    exit 0
}

Write-Host "6G THz Network Simulation Runner" -ForegroundColor Cyan
Write-Host "================================" -ForegroundColor Cyan
Write-Host ""

# Get the current directory in Windows format
$currentDir = Get-Location
$windowsPath = $currentDir.Path

# Convert Windows path to WSL path
$drive = $windowsPath.Substring(0, 1).ToLower()
$restOfPath = $windowsPath.Substring(2).Replace('\', '/')
$wslPath = "/mnt/$drive$restOfPath"

Write-Host "Configuration: $Config" -ForegroundColor Yellow
Write-Host "Verbose mode: $($Verbose.IsPresent)" -ForegroundColor Yellow
Write-Host "WSL Path: $wslPath" -ForegroundColor Gray
Write-Host ""

# Build the command
$verboseFlag = if ($Verbose) { "--verbose" } else { "" }
$command = "cd '$wslPath/build'; ./thz_sim run --config ../$Config $verboseFlag"

Write-Host "Running simulation in WSL..." -ForegroundColor Yellow
Write-Host "Command: $command" -ForegroundColor Gray
Write-Host ""

# Run the simulation in WSL
wsl bash -c $command

$exitCode = $LASTEXITCODE

Write-Host ""
if ($exitCode -eq 0) {
    Write-Host "Simulation completed successfully!" -ForegroundColor Green
} else {
    Write-Host "Simulation failed with exit code: $exitCode" -ForegroundColor Red
    Write-Host ""
    Write-Host "Troubleshooting:" -ForegroundColor Yellow
    Write-Host "1. Make sure WSL is installed: wsl --status" -ForegroundColor Gray
    Write-Host "2. Make sure the project is built: wsl bash -c 'cd $wslPath && ./scripts/build.sh'" -ForegroundColor Gray
    Write-Host "3. Check if thz_sim exists: wsl bash -c 'ls -la $wslPath/build/thz_sim'" -ForegroundColor Gray
    Write-Host "4. Verify ns-3 is installed in WSL" -ForegroundColor Gray
}

Write-Host ""
