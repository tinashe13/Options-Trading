# Options Trading Platform Startup Script
Write-Host "🚀 Starting Options Trading Platform..." -ForegroundColor Green

# Stop existing processes
$p = Get-Process traderd -ErrorAction SilentlyContinue
if ($p) { 
    Write-Host "Stopping existing traderd..." -ForegroundColor Yellow
    $p | Stop-Process -Force 
}

$p = Get-Process node -ErrorAction SilentlyContinue  
if ($p) {
    Write-Host "Stopping existing node..." -ForegroundColor Yellow
    $p | Stop-Process -Force
}

# Build backend
Write-Host "Building backend..." -ForegroundColor Blue
cmake --build --preset default

# Start backend with hold flag
Write-Host "Starting backend..." -ForegroundColor Blue
Start-Process -NoNewWindow -FilePath .\build\default\src\traderd.exe -ArgumentList 'data\sample_ticks.csv', '--hold'

# Wait for backend
Write-Host "Waiting for backend..." -ForegroundColor Yellow
Start-Sleep -Seconds 5

# Test backend
try {
    $response = Invoke-WebRequest -Uri 'http://127.0.0.1:8080/api/quotes' -TimeoutSec 5 -ErrorAction Stop
    Write-Host "✅ Backend is running at http://localhost:8080" -ForegroundColor Green
} catch {
    Write-Host "❌ Backend failed to start" -ForegroundColor Red
    exit 1
}

# Start React frontend  
Write-Host "Starting React frontend..." -ForegroundColor Blue
Set-Location web

if (!(Test-Path "node_modules")) {
    Write-Host "Installing React dependencies..." -ForegroundColor Yellow
    npm install --force
}

Write-Host ""
Write-Host "📊 Your trading platform:" -ForegroundColor Green
Write-Host "   Frontend: http://localhost:3000" -ForegroundColor Cyan
Write-Host "   Backend:  http://localhost:8080" -ForegroundColor Cyan
Write-Host ""

# Start React (this will keep running)
npm start