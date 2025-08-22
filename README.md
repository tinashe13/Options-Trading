# Options Trading Platform

A professional-grade options trading platform with real-time market data, advanced pricing models, and intelligent strategy recommendations.

## 🚀 Quick Start

### Method 1: Two Terminals (Recommended)

**Terminal 1 - Backend:**
```powershell
.\start-backend.ps1
```

**Terminal 2 - Frontend:**
```powershell
.\start-frontend.ps1
```

### Method 2: Manual Startup

**Backend (C++ Trading Engine):**
```powershell
cmake --build --preset default
.\build\default\src\traderd.exe data\sample_ticks.csv --hold
```

**Frontend (React UI):**
```powershell
cd web
npm install --force
npm start
```

### Access Points
- **React UI**: http://localhost:3000  
- **Backend API**: http://localhost:8080

## 📚 Documentation

Full technical documentation is available here:

- docs/TECHNICAL_DOCUMENTATION.md

It covers architecture, market data flow, pricing models (Black–Scholes, Binomial, Monte Carlo), strategy logic, HTTP API, Finnhub integration, performance/latency design, troubleshooting, and roadmap.

## 📊 Features

### Real-Time Market Data
- Live quotes from Finnhub API
- Customizable watchlists
- Real-time price updates every 3 seconds

### Advanced Pricing Models
- **Black-Scholes**: Closed-form solutions with Greeks
- **Binomial Trees**: CRR/JR models with American exercise
- **Monte Carlo**: With antithetic variates and control variates

### Smart Strategy Recommendations
- **Long Calls**: For oversold bounce opportunities (>2% down)
- **Long Puts**: For momentum continuation (>2% up)  
- **Iron Condors**: For low volatility environments
- **Bull/Bear Spreads**: For mean reversion plays

### Interactive UI
- **Click any stock** to see detailed trade analysis
- **Exact entry/exit prices** with profit targets
- **Risk management** with stop-loss levels
- **Probability calculations** and breakeven analysis

## 🔧 API Endpoints

### Core Data
- `GET /api/quotes` - Live stock quotes
- `GET /api/state` - System status
- `GET /api/bestrecs` - Top strategy recommendations

### Search & Analysis  
- `GET /api/search?q=SYMBOL` - Symbol search
- `GET /api/quote?symbol=SYMBOL` - Individual quote
- `GET /api/trade/details?symbol=SYMBOL` - **Detailed trade analysis**

### Configuration
- `GET /api/config/symbols?list=AAPL,MSFT,TSLA` - Set watchlist

## 💡 Usage

1. **Start both backend and frontend** (see Quick Start above)
2. **Set your watchlist** by entering symbols like "AAPL,MSFT,TSLA,NVDA" 
3. **Click any stock card** to see detailed trade recommendations
4. **View exact parameters**:
   - Entry price and strike selection
   - Target profit and stop-loss levels
   - Maximum risk and reward calculations
   - Probability of profit estimates
   - Breakeven analysis

## 🎯 Trade Analysis Example

When you click on a stock, you'll see:

```json
{
  "symbol": "AAPL",
  "strategy": "Long Call",
  "action": "BUY TO OPEN",
  "current_price": 224.90,
  "strike": 229.40,
  "entry_price": 1.85,
  "target_profit": 3.70,
  "stop_loss": 0.93,
  "max_risk": 185,
  "max_reward": 370,
  "breakeven": 231.25,
  "prob_profit": 65.0
}
```

## 🔒 Risk Disclosure

This platform is for **educational and research purposes only**. Options trading involves significant risk and is not suitable for all investors. Past performance does not guarantee future results.

## 🛠 Architecture

- **Backend**: C++20 with ultra-low latency design
- **Frontend**: React 18 with TypeScript
- **Data**: Live market data from Finnhub API
- **Pricing**: Multiple models (BS, Binomial, Monte Carlo)
- **Communication**: REST API with real-time updates

## 📈 Performance

- **Latency**: Sub-microsecond pricing calculations
- **Throughput**: 500k+ messages/second on replay
- **Memory**: Lock-free data structures with arena allocation
- **Real-time**: Live market data with 3-second refresh intervals



Get-Process traderd -ErrorAction SilentlyContinue


.\build\default\src\traderd.exe data\sample_ticks.csv --hold