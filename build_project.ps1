#!/usr/bin/env pwsh
# PowerShell script to build the project in WSL

param(
    [ValidateSet("Release", "Debug")]
    [string]$BuildType = "Release",
    [switch]$Clean,
    [switch]$Help
)

if ($Help) {
    Write-Host "6G THz Network Simulation Build Script" -ForegroundColor Cyan
    Write-Host "======================================" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "Usage: .\build_project.ps1 [-BuildType <Release|Debug>] [-Clean] [-Help]" -ForegroundColor White
    Write-Host ""
    Write-Host "Parameters:" -ForegroundColor Yellow
    Write-Host "  -BuildType <type>  Build type: Release or Debug (default: Release)" -ForegroundColor Gray
    Write-Host "  -Clean             Clean build directory before building" -ForegroundColor Gray
    Write-Host "  -Help              Show this help message" -ForegroundColor Gray
    Write-Host ""
    Write-Host "Examples:" -ForegroundColor Yellow
    Write-Host "  .\build_project.ps1" -ForegroundColor Gray
    Write-Host "  .\build_project.ps1 -BuildType Debug" -ForegroundColor Gray
    Write-Host "  .\build_project.ps1 -Clean" -ForegroundColor Gray
    Write-Host ""
    exit 0
}

Write-Host "6G THz Network Simulation Build Script" -ForegroundColor Cyan
Write-Host "======================================" -ForegroundColor Cyan
Write-Host ""

# Get the current directory in Windows format
$currentDir = Get-Location
$windowsPath = $currentDir.Path

# Convert Windows path to WSL path
$drive = $windowsPath.Substring(0, 1).ToLower()
$restOfPath = $windowsPath.Substring(2).Replace('\', '/')
$wslPath = "/mnt/$drive$restOfPath"

Write-Host "Build Type: $BuildType" -ForegroundColor Yellow
Write-Host "Clean Build: $($Clean.IsPresent)" -ForegroundColor Yellow
Write-Host "WSL Path: $wslPath" -ForegroundColor Gray
Write-Host ""

# Check if WSL is available
Write-Host "Checking WSL availability..." -ForegroundColor Yellow
$wslCheck = wsl --status 2>&1
if ($LASTEXITCODE -ne 0) {
    Write-Host "ERROR: WSL is not available or not installed" -ForegroundColor Red
    Write-Host "Please install WSL: wsl --install" -ForegroundColor Yellow
    exit 1
}
Write-Host "WSL is available" -ForegroundColor Green
Write-Host ""

# Clean if requested
if ($Clean) {
    Write-Host "Cleaning build directory..." -ForegroundColor Yellow
    wsl bash -c "cd '$wslPath' && rm -rf build"
    if ($LASTEXITCODE -eq 0) {
        Write-Host "Build directory cleaned" -ForegroundColor Green
    } else {
        Write-Host "Failed to clean build directory" -ForegroundColor Red
    }
    Write-Host ""
}

# Create build directory
Write-Host "Creating build directory..." -ForegroundColor Yellow
wsl bash -c "cd '$wslPath' && mkdir -p build"
Write-Host ""

# Run CMake
Write-Host "Running CMake configuration..." -ForegroundColor Yellow
$cmakeCmd = "cd '$wslPath/build'; cmake -DCMAKE_BUILD_TYPE=$BuildType .."
wsl bash -c $cmakeCmd
$cmakeExitCode = $LASTEXITCODE

if ($cmakeExitCode -ne 0) {
    Write-Host ""
    Write-Host "CMake configuration failed!" -ForegroundColor Red
    Write-Host ""
    Write-Host "Common issues:" -ForegroundColor Yellow
    Write-Host "1. Missing dependencies - run: wsl bash -c 'sudo apt update && sudo apt install -y build-essential cmake nlohmann-json3-dev libyaml-cpp-dev libgtest-dev'" -ForegroundColor Gray
    Write-Host "2. ns-3 not installed - see docs/BUILD.md for installation instructions" -ForegroundColor Gray
    exit $cmakeExitCode
}

Write-Host ""
Write-Host "CMake configuration successful" -ForegroundColor Green
Write-Host ""

# Build the project
Write-Host "Building project..." -ForegroundColor Yellow
$buildCmd = "cd '$wslPath/build'; make -j`$(nproc)"
wsl bash -c $buildCmd
$buildExitCode = $LASTEXITCODE

Write-Host ""
if ($buildExitCode -eq 0) {
    Write-Host "Build completed successfully!" -ForegroundColor Green
    Write-Host ""
    Write-Host "Available executables:" -ForegroundColor Yellow
    wsl bash -c "cd '$wslPath/build' && ls -lh config_demo thz_sim 2>/dev/null || echo 'Some executables may not be built due to missing dependencies'"
    Write-Host ""
    Write-Host "Next steps:" -ForegroundColor Cyan
    Write-Host "1. Run config demo: .\run_config_demo.ps1" -ForegroundColor Gray
    Write-Host "2. Run simulation: .\run_simulation.ps1" -ForegroundColor Gray
    Write-Host "3. Run tests: .\run_tests.ps1" -ForegroundColor Gray
} else {
    Write-Host "Build failed with exit code: $buildExitCode" -ForegroundColor Red
    Write-Host ""
    Write-Host "Check the error messages above for details" -ForegroundColor Yellow
    exit $buildExitCode
}

Write-Host ""
