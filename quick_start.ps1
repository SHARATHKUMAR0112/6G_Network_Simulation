#!/usr/bin/env pwsh
# Quick start script for 6G THz Network Simulation

Write-Host ""
Write-Host "6G THz Network Simulation - Quick Start" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Check WSL
Write-Host "[1/3] Checking WSL availability..." -ForegroundColor Yellow
$wslCheck = wsl --status 2>&1
if ($LASTEXITCODE -ne 0) {
    Write-Host "      ERROR: WSL is not available" -ForegroundColor Red
    Write-Host ""
    Write-Host "      Please install WSL first:" -ForegroundColor Yellow
    Write-Host "      1. Open PowerShell as Administrator" -ForegroundColor Gray
    Write-Host "      2. Run: wsl --install" -ForegroundColor Gray
    Write-Host "      3. Restart your computer" -ForegroundColor Gray
    exit 1
}
Write-Host "      OK: WSL is available" -ForegroundColor Green
Write-Host ""

# Get WSL path
$currentDir = Get-Location
$windowsPath = $currentDir.Path
$drive = $windowsPath.Substring(0, 1).ToLower()
$restOfPath = $windowsPath.Substring(2).Replace('\', '/')
$wslPath = "/mnt/$drive$restOfPath"

# Check if build exists
Write-Host "[2/3] Checking build status..." -ForegroundColor Yellow
if (Test-Path "build/config_demo") {
    Write-Host "      OK: Project is already built" -ForegroundColor Green
    $needsBuild = $false
} else {
    Write-Host "      INFO: Project needs to be built" -ForegroundColor Yellow
    $needsBuild = $true
}
Write-Host ""

# Build if needed
if ($needsBuild) {
    Write-Host "Building project (this may take a few minutes)..." -ForegroundColor Yellow
    Write-Host ""
    & .\build_project.ps1
    if ($LASTEXITCODE -ne 0) {
        Write-Host ""
        Write-Host "Build failed. See docs/BUILD.md for help." -ForegroundColor Red
        exit 1
    }
}

# Run config demo
Write-Host "[3/3] Running configuration demo..." -ForegroundColor Yellow
Write-Host ""
Write-Host "-----------------------------------------------------------" -ForegroundColor Gray

$cmd = "cd '$wslPath/build'; ./config_demo"
wsl bash -c $cmd

Write-Host "-----------------------------------------------------------" -ForegroundColor Gray
Write-Host ""

if ($LASTEXITCODE -eq 0) {
    Write-Host "SUCCESS: Configuration demo completed!" -ForegroundColor Green
} else {
    Write-Host "ERROR: Configuration demo failed" -ForegroundColor Red
}

Write-Host ""
Write-Host "Next Steps:" -ForegroundColor Cyan
Write-Host "  .\run_config_demo.ps1    - Run configuration demo" -ForegroundColor White
Write-Host "  .\run_simulation.ps1     - Run a simulation" -ForegroundColor White
Write-Host "  .\run_tests.ps1          - Run test suite" -ForegroundColor White
Write-Host ""
