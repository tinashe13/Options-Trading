# Start backend only
Write-Host "🚀 Starting Options Trading Backend..." -ForegroundColor Green

# Stop existing traderd
$p = Get-Process traderd -ErrorAction SilentlyContinue
if ($p) { 
    Write-Host "Stopping existing traderd..." -ForegroundColor Yellow
    $p | Stop-Process -Force 
    Start-Sleep -Seconds 1
}

# Build
Write-Host "Building..." -ForegroundColor Blue
cmake --build --preset default

# Start
Write-Host "Starting backend..." -ForegroundColor Blue
.\build\default\src\traderd.exe data\sample_ticks.csv --hold
