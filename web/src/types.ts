export interface Quote {
  symbol: string;
  c: number;  // current price
  dp: number; // daily percentage change
}

export interface TradeDetails {
  symbol: string;
  strategy: string;
  action: string;
  current_price: number;
  strike: number;
  entry_price: number;
  target_profit: number;
  stop_loss: number;
  iv_est: number;
  days_to_exp: number;
  instructions: string;
  max_risk: number;
  max_reward: number;
  breakeven: number;
  prob_profit: number;
}
