# PowerShell script to run build verification in WSL

Write-Host "=== 6G THz Simulation Build Setup Verification (WSL) ===" -ForegroundColor Cyan
Write-Host ""

# Check if WSL is available
try {
    $wslVersion = wsl --version 2>&1
    Write-Host "WSL is available" -ForegroundColor Green
} catch {
    Write-Host "ERROR: WSL is not available or not installed" -ForegroundColor Red
    Write-Host "Please install WSL2 following: https://docs.microsoft.com/en-us/windows/wsl/install"
    exit 1
}

Write-Host ""
Write-Host "Running verification script in WSL..." -ForegroundColor Yellow
Write-Host ""

# Run the verification script in WSL
wsl sh scripts/verify_build_setup.sh

$exitCode = $LASTEXITCODE

if ($exitCode -eq 0) {
    Write-Host ""
    Write-Host "Build setup verification completed successfully!" -ForegroundColor Green
} else {
    Write-Host ""
    Write-Host "Build setup verification found missing dependencies." -ForegroundColor Yellow
    Write-Host "Please install the missing dependencies in WSL." -ForegroundColor Yellow
}

exit $exitCode
