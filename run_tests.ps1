#!/usr/bin/env pwsh
# PowerShell script to run tests in WSL

param(
    [string]$TestName = "",
    [switch]$Verbose,
    [switch]$Help
)

if ($Help) {
    Write-Host "6G THz Network Simulation Test Runner" -ForegroundColor Cyan
    Write-Host "=====================================" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "Usage: .\run_tests.ps1 [-TestName <name>] [-Verbose] [-Help]" -ForegroundColor White
    Write-Host ""
    Write-Host "Parameters:" -ForegroundColor Yellow
    Write-Host "  -TestName <name>  Run specific test (default: run all tests)" -ForegroundColor Gray
    Write-Host "  -Verbose          Show detailed test output" -ForegroundColor Gray
    Write-Host "  -Help             Show this help message" -ForegroundColor Gray
    Write-Host ""
    Write-Host "Examples:" -ForegroundColor Yellow
    Write-Host "  .\run_tests.ps1                    # Run all tests" -ForegroundColor Gray
    Write-Host "  .\run_tests.ps1 -Verbose           # Run all tests with verbose output" -ForegroundColor Gray
    Write-Host "  .\run_tests.ps1 -TestName config_test  # Run specific test" -ForegroundColor Gray
    Write-Host ""
    exit 0
}

Write-Host "6G THz Network Simulation Test Runner" -ForegroundColor Cyan
Write-Host "=====================================" -ForegroundColor Cyan
Write-Host ""

# Get the current directory in Windows format
$currentDir = Get-Location
$windowsPath = $currentDir.Path

# Convert Windows path to WSL path
$drive = $windowsPath.Substring(0, 1).ToLower()
$restOfPath = $windowsPath.Substring(2).Replace('\', '/')
$wslPath = "/mnt/$drive$restOfPath"

if ($TestName) {
    Write-Host "Running test: $TestName" -ForegroundColor Yellow
} else {
    Write-Host "Running all tests" -ForegroundColor Yellow
}
Write-Host "WSL Path: $wslPath" -ForegroundColor Gray
Write-Host ""

# Build the command
if ($TestName) {
    $command = "cd '$wslPath/build'; ctest -R $TestName --output-on-failure"
} elseif ($Verbose) {
    $command = "cd '$wslPath/build'; ctest --output-on-failure --verbose"
} else {
    $command = "cd '$wslPath/build'; ctest --output-on-failure"
}

Write-Host "Running tests in WSL..." -ForegroundColor Yellow
Write-Host ""

# Run the tests in WSL
wsl bash -c $command

$exitCode = $LASTEXITCODE

Write-Host ""
if ($exitCode -eq 0) {
    Write-Host "All tests passed!" -ForegroundColor Green
} else {
    Write-Host "Some tests failed (exit code: $exitCode)" -ForegroundColor Red
    Write-Host ""
    Write-Host "Troubleshooting:" -ForegroundColor Yellow
    Write-Host "1. Make sure the project is built: .\build_project.ps1" -ForegroundColor Gray
    Write-Host "2. Check test output above for specific failures" -ForegroundColor Gray
    Write-Host "3. Run with -Verbose for more details" -ForegroundColor Gray
}

Write-Host ""
