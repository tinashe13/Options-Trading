# Start frontend only
Write-Host "🚀 Starting React Frontend..." -ForegroundColor Green

Set-Location web

if (!(Test-Path "node_modules")) {
    Write-Host "Installing dependencies..." -ForegroundColor Yellow
    npm install --force
}

Write-Host "Starting React at http://localhost:3000..." -ForegroundColor Blue
npm start
