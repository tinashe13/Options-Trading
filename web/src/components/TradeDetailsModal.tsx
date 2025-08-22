import React from 'react';
import { TradeDetails } from '../types';

interface TradeDetailsModalProps {
  symbol: string;
  details: TradeDetails;
  onClose: () => void;
}

const TradeDetailsModal: React.FC<TradeDetailsModalProps> = ({ symbol, details, onClose }) => {
  const getStrategyColor = (strategy: string) => {
    if (strategy.includes('Call')) return '#34c759';
    if (strategy.includes('Put')) return '#ff3b30';
    return '#007aff';
  };

  const formatCurrency = (value: number) => `$${value.toFixed(2)}`;
  const formatPercent = (value: number) => `${value.toFixed(1)}%`;

  return (
    <div className="modal-overlay" onClick={onClose}>
      <div className="modal" onClick={(e) => e.stopPropagation()}>
        <button className="close-btn" onClick={onClose}>&times;</button>
        
        <div className="trade-details">
          <div style={{ textAlign: 'center', marginBottom: '24px' }}>
            <h2 style={{ 
              fontSize: '28px', 
              fontWeight: '700', 
              margin: '0 0 8px 0',
              color: getStrategyColor(details.strategy)
            }}>
              {symbol}
            </h2>
            <p style={{ color: '#666', fontSize: '16px' }}>{details.instructions}</p>
          </div>

          <div className="trade-action" style={{ backgroundColor: getStrategyColor(details.strategy) }}>
            {details.action}: {details.strategy}
          </div>

          <div style={{ 
            background: 'rgba(0, 122, 255, 0.1)', 
            padding: '20px', 
            borderRadius: '16px',
            margin: '20px 0'
          }}>
            <h3 style={{ margin: '0 0 16px 0', color: '#333' }}>Trade Setup</h3>
            <div style={{ display: 'grid', gap: '12px' }}>
              <div style={{ display: 'flex', justifyContent: 'space-between' }}>
                <span style={{ fontWeight: '600' }}>Current Stock Price:</span>
                <span style={{ color: '#007aff', fontWeight: '700' }}>{formatCurrency(details.current_price)}</span>
              </div>
              <div style={{ display: 'flex', justifyContent: 'space-between' }}>
                <span style={{ fontWeight: '600' }}>Strike Price:</span>
                <span style={{ color: '#007aff', fontWeight: '700' }}>{formatCurrency(details.strike)}</span>
              </div>
              <div style={{ display: 'flex', justifyContent: 'space-between' }}>
                <span style={{ fontWeight: '600' }}>Option Premium:</span>
                <span style={{ color: '#007aff', fontWeight: '700' }}>{formatCurrency(details.entry_price)}</span>
              </div>
              <div style={{ display: 'flex', justifyContent: 'space-between' }}>
                <span style={{ fontWeight: '600' }}>Days to Expiration:</span>
                <span style={{ color: '#007aff', fontWeight: '700' }}>{details.days_to_exp} days</span>
              </div>
            </div>
          </div>

          <div className="metrics-grid">
            <div className="metric" style={{ background: 'rgba(52, 199, 89, 0.1)' }}>
              <div className="metric-label">Target Profit</div>
              <div className="metric-value" style={{ color: '#34c759' }}>
                {formatCurrency(details.target_profit)}
              </div>
            </div>
            <div className="metric" style={{ background: 'rgba(255, 59, 48, 0.1)' }}>
              <div className="metric-label">Stop Loss</div>
              <div className="metric-value" style={{ color: '#ff3b30' }}>
                {formatCurrency(details.stop_loss)}
              </div>
            </div>
            <div className="metric">
              <div className="metric-label">Max Risk</div>
              <div className="metric-value">{formatCurrency(details.max_risk)}</div>
            </div>
            <div className="metric">
              <div className="metric-label">Max Reward</div>
              <div className="metric-value">{formatCurrency(details.max_reward)}</div>
            </div>
            <div className="metric">
              <div className="metric-label">Breakeven</div>
              <div className="metric-value">{formatCurrency(details.breakeven)}</div>
            </div>
            <div className="metric">
              <div className="metric-label">Prob. of Profit</div>
              <div className="metric-value">{formatPercent(details.prob_profit)}</div>
            </div>
          </div>

          <div style={{ 
            background: 'rgba(255, 193, 7, 0.1)', 
            padding: '16px', 
            borderRadius: '12px',
            border: '2px solid rgba(255, 193, 7, 0.3)'
          }}>
            <h4 style={{ margin: '0 0 8px 0', color: '#ff8f00' }}>⚠️ Risk Disclosure</h4>
            <p style={{ fontSize: '14px', color: '#666', margin: 0 }}>
              Options trading involves significant risk and is not suitable for all investors. 
              Past performance does not guarantee future results. This is for educational purposes only.
            </p>
          </div>

          <div style={{ 
            background: 'rgba(0, 122, 255, 0.05)', 
            padding: '16px', 
            borderRadius: '12px',
            marginTop: '16px'
          }}>
            <h4 style={{ margin: '0 0 8px 0', color: '#007aff' }}>📊 Market Data</h4>
            <p style={{ fontSize: '14px', color: '#666', margin: 0 }}>
              Estimated IV: {formatPercent(details.iv_est * 100)} | 
              Strategy: {details.strategy} | 
              Live pricing from Finnhub API
            </p>
          </div>
        </div>
      </div>
    </div>
  );
};

export default TradeDetailsModal;
