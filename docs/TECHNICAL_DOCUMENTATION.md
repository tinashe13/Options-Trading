## Overview

This repository is a production-grade starter for a low-latency options trading platform. It includes:
- Ultra-low-latency market data ingestion (CSV replay for demo) and normalization.
- Options pricing engines: Black–Scholes, Binomial (CRR/JR with American exercise), Monte Carlo (with antithetic variates).
- Risk and trade analytics (Greeks, basic P&L metrics, targets, stop-loss, breakeven, probability of profit).
- Strategy layer that emits simplified trade recommendations.
- Execution simulator stub and FIX link placeholder.
- HTTP JSON API implemented in C++.
- React (TypeScript) web UI with an Apple-inspired design.
- Integration with Finnhub for live equity quotes and symbol search.


## Architecture

- Backend (C++20, CMake, Ninja)
  - `src/apps/traderd/` orchestrates modules and runs the embedded HTTP server.
  - `src/md/` market data messages and `BookBuilder` for L2 aggregation.
  - `src/pricing/` pricing engines (Black–Scholes, Binomial, Monte Carlo).
  - `src/core/` low-latency primitives (SPSC ring buffer, fixed storage, RNGs, allocators).
  - `src/strategy/` interfaces and a simple ranking/rec producer.
  - `src/util/` utilities including Windows HTTP client for Finnhub and system snapshot state.
  - IPC inside the process is based on a single-producer single-consumer (SPSC) queue.

- Frontend (React + TypeScript)
  - `web/src/App.tsx` manages watchlist, live quotes, and opens trade detail modals.
  - `web/src/components/` includes `StockCard` and `TradeDetailsModal`.
  - `web/src/config.ts` centralizes API base URL and fetch configuration.

- External Services
  - Finnhub REST API for quotes and search. API key provided via env var `FINNHUB_API_KEY` (with a fallback in dev for convenience).


## Real-time and Low-latency Principles

- Hot path design goals:
  - Lock-free SPSC queue for message passing.
  - Avoid dynamic allocations in hot loops (use fixed-size buffers or arenas).
  - No exceptions, no RTTI, no iostreams in latency-critical code.
  - Use `std::snprintf` and POD data for logging/serialization.
  - Deterministic RNGs for simulation repeatability.

- Implemented primitives:
  - SPSC ring buffer: single producer and single consumer with wait-free push/pop.
  - Fixed-size containers for predictable memory layout.
  - RNGs: `xoshiro256**` and support for antithetic variates in MC.


## Market Data Flow

1. `replayer` (or `traderd` boot) reads `data/sample_ticks.csv` with timestamped best bid/ask.
2. Messages are published to the internal SPSC bus (`bus::SpscBus<md::BookUpdate>`).
3. `BookBuilder` updates L2 state and provides mid-price and simple stats.
4. The snapshot is exported to a global state (`util::set_snapshot`) to back the `/api/state` endpoint.


## Pricing Engines

### Black–Scholes (European)

- Inputs: spot \(S\), strike \(K\), risk-free rate \(r\), time to expiry \(T\), volatility \(\sigma\), call/put flag.
- Formulas:
  - \( d_1 = \frac{\ln(S/K) + (r + \sigma^2/2)T}{\sigma\sqrt{T}} \), \( d_2 = d_1 - \sigma\sqrt{T} \)
  - Call price: \( C = S\Phi(d_1) - K e^{-rT}\Phi(d_2) \)
  - Put price: \( P = K e^{-rT}\Phi(-d_2) - S\Phi(-d_1) \)
- Greeks provided (selection): Delta, Gamma, Vega, Theta, Rho.
- Implied volatility solver: root-finds \(\sigma\) such that BS price matches target.

### Binomial (CRR/JR) with American Exercise

- Constructs a recombining tree with up/down factors and risk-neutral probabilities.
- Supports early exercise by taking the maximum of continuation value and intrinsic value at each node.
- Configurable steps; tuned for correctness and clarity rather than microsecond speed.

### Monte Carlo (European)

- Geometric Brownian Motion simulation with deterministic RNG.
- Antithetic variates for variance reduction.
- Convergence tests included; control variates are a roadmap item.


## Strategy and Trade Analytics

- Strategy layer uses momentum (daily change) and volatility estimates to recommend simple structures:
  - Long Call / Long Put based on directional signal strength.
  - Iron Condor in low-volatility regimes.

- Trade Analytics returned by `/api/trade/details`:
  - Strategy, action, current price, selected strike.
  - Entry price, target profit, stop loss.
  - Max risk, max reward, breakeven.
  - Probability of profit (heuristic from volatility and moneyness).


## Execution (Simulator + FIX Stub)

- An execution simulator stub exists as a placeholder for order acknowledgements/fills.
- A future `IExecutionLink` will abstract routing to real/broker simulators or a FIX stub.


## HTTP Server (C++)

- Minimal HTTP server in `src/apps/traderd/http_server.hpp`:
  - Windows socket implementation, spawns a listener thread and a Finnhub refresher thread.
  - CORS: Adds `Access-Control-Allow-Origin: *` to responses and handles `OPTIONS` preflight with
    `Access-Control-Allow-Methods`, `Access-Control-Allow-Headers`, and `Access-Control-Max-Age`.
  - JSON is assembled with `std::snprintf` into buffers for predictability.

- Endpoints (all GET unless noted):
  - `/api/state` → System snapshot derived from the order book and pricing model.
  - `/api/search?q=TSLA` → Finnhub symbol search (Windows-only client in this repo).
  - `/api/quote?symbol=AAPL` → Finnhub single-quote passthrough.
  - `/api/config/symbols?list=AAPL,MSFT,TSLA,NVDA` → Set watchlist used by refresher (returns `{ "ok": true }`).
  - `/api/quotes` → Returns current watchlist quotes: `[{ "symbol": "AAPL", "c": 224.90, "dp": -0.49 }, ...]`.
  - `/api/bestrecs` → Simple ranked recommendations.
  - `/api/trade/details?symbol=AAPL` → Detailed trade analytics as JSON.

- Example response for `/api/trade/details?symbol=TSLA`:
```json
{
  "symbol": "TSLA",
  "strategy": "Iron Condor",
  "action": "SELL TO OPEN",
  "current_price": 320.11,
  "strike": 326.51,
  "entry_price": 0.45,
  "target_profit": 0.23,
  "stop_loss": 0.90,
  "iv_est": 0.27,
  "days_to_exp": 30,
  "instructions": "Sell iron condor in low volatility",
  "max_risk": 45,
  "max_reward": 23,
  "breakeven": 326.96,
  "prob_profit": 45.9
}
```


## Finnhub Integration

- Windows implementation uses WinHTTP (`util/http_client_win.hpp`).
- API Key: `FINNHUB_API_KEY` environment variable. The server has a development fallback for convenience; set the env var for production.
- Background refresher thread pulls quotes for symbols in the configurable watchlist every 5 seconds.


## Frontend (React + TypeScript)

- `web/src/config.ts` configures a direct connection to `http://localhost:8080` with `fetch` options (`mode: 'cors'`, `credentials: 'omit'`).
- `web/src/App.tsx`:
  - Initializes watchlist, calls `/api/config/symbols` on mount and when updated.
  - Polls `/api/quotes` every 3 seconds.
  - Opens `TradeDetailsModal` by calling `/api/trade/details?symbol=...`.
  - Displays a connection status banner based on API health.
- `web/src/components/StockCard.tsx` renders each symbol’s live card with animated red/green deltas.
- `web/src/components/TradeDetailsModal.tsx` shows analytics with entry/exit targets, breakeven, risk/reward, and probability of profit.
- Styling is in `web/src/index.css` (Apple/glassmorphism-inspired).


## Build and Run

Windows (PowerShell):
- Backend only:
```powershell
cmake --build --preset default
.\build\default\src\traderd.exe data\sample_ticks.csv --hold
```
- Frontend only:
```powershell
cd web
npm start
```
- Convenience scripts:
```powershell
.\start-backend.ps1
.\start-frontend.ps1
```

Access:
- React UI: `http://localhost:3000`
- Backend API: `http://localhost:8080`


## Testing

- `tests/tests_bs.cpp` includes Black–Scholes goldens (adjusted `r` to match reference value in example).
- Convergence checks for Monte Carlo; RNG determinism tests.


## Performance Notes

- Favor fixed-size allocations and static buffers.
- Avoid exceptions/RTTI/iostreams; use `-O3` and platform-specific sockets for the HTTP server.
- Deterministic RNG (`xoshiro256**`) and stable conversions (avoid UB by safe bit manipulation).
- Use of antithetic variates in MC for variance reduction.


## Troubleshooting

- React shows proxy/CORS errors:
  - The UI is configured to call the backend directly at `http://localhost:8080` with CORS enabled.
  - Ensure the backend is running (see next section) and that `/api/quotes` responds in `curl` or PowerShell.

- Backend fails to rebuild with "Permission denied":
  - Kill any running `traderd.exe` before linking: `Get-Process traderd | Stop-Process -Force`.

- `npm start` errors at repo root:
  - Run from the `web/` directory or use `start-frontend.ps1`.

- No data in `/api/quotes`:
  - Ensure watchlist is set via `/api/config/symbols?list=...` and Finnhub key is valid.

- Windows socket not listening / connection refused:
  - The server now logs binding/listening failures; ensure port 8080 is free or change with `--port N`.


## Security Notes

- Set `FINNHUB_API_KEY` in your environment for production use. The hardcoded dev fallback is for ease of setup and should be removed/overridden in real deployments.
- CORS is open (`*`) for local development. For production, restrict origins.


## Roadmap / Open Items

- Bus pub/sub API (multi-subscriber fan-out) on SPSC foundations.
- Monte Carlo control variate; quasi-random sampling (Sobol) integration.
- Strategy framework generalization and portfolio-level risk controls.
- Execution simulator and concrete `IExecutionLink` with FIX stub.
- Expanded configs, scripts, CI, and richer datasets.


## File Index (selected)

- `src/apps/traderd/main.cpp` – Orchestrator; argument parsing (`--hold`, `--port`); boot HTTP.
- `src/apps/traderd/http_server.hpp` – Embedded HTTP server, CORS, Finnhub refresher.
- `src/pricing/` – Pricing engines.
- `src/md/BookBuilder.hpp` – Order book aggregation and stats.
- `src/core/` – Primitives (SPSC, RNG, etc.).
- `web/` – React app.


