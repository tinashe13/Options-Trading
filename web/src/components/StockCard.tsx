import React from 'react';
import { Quote } from '../types';

interface StockCardProps {
  quote: Quote;
  onClick: () => void;
}

const StockCard: React.FC<StockCardProps> = ({ quote, onClick }) => {
  const isUp = quote.dp >= 0;
  const arrow = isUp ? '↗' : '↘';
  
  return (
    <div className="card" onClick={onClick}>
      <div style={{ display: 'flex', justifyContent: 'space-between', alignItems: 'flex-start' }}>
        <div>
          <h3 style={{ margin: '0 0 8px 0', fontSize: '24px', fontWeight: '700' }}>
            {quote.symbol}
          </h3>
          <div className="price">
            ${quote.c.toFixed(2)}
          </div>
        </div>
        <div className={`badge ${isUp ? 'up' : 'down'}`}>
          {arrow} {quote.dp.toFixed(2)}%
        </div>
      </div>
      
      <div style={{ 
        marginTop: '16px', 
        padding: '12px', 
        background: 'rgba(0, 122, 255, 0.05)', 
        borderRadius: '12px',
        borderLeft: `4px solid ${isUp ? '#34c759' : '#ff3b30'}`
      }}>
        <div style={{ fontSize: '13px', color: '#666', fontWeight: '600' }}>
          Click for detailed trade analysis →
        </div>
      </div>
    </div>
  );
};

export default StockCard;
