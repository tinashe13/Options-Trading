import React, { useState, useEffect } from 'react';
import StockCard from './components/StockCard';
import TradeDetailsModal from './components/TradeDetailsModal';
import { Quote, TradeDetails } from './types';
import { apiCall } from './config';

const App: React.FC = () => {
  const [quotes, setQuotes] = useState<Quote[]>([]);
  const [selectedSymbol, setSelectedSymbol] = useState<string | null>(null);
  const [tradeDetails, setTradeDetails] = useState<TradeDetails | null>(null);
  const [watchlist, setWatchlist] = useState('AAPL,MSFT,TSLA,NVDA');
  const [connectionStatus, setConnectionStatus] = useState('Connecting...');

  useEffect(() => {
    // Set initial watchlist
    apiCall(`/api/config/symbols?list=${encodeURIComponent(watchlist)}`).catch(console.error);

    // Fetch quotes periodically
    const fetchQuotes = async () => {
      try {
        const response = await apiCall('/api/quotes');
        const data = await response.json();
        setQuotes(data);
        setConnectionStatus('Connected ✅');
      } catch (error) {
        console.error('Failed to fetch quotes:', error);
        setConnectionStatus('Connection Failed ❌');
      }
    };

    fetchQuotes();
    const interval = setInterval(fetchQuotes, 3000);

    return () => clearInterval(interval);
  }, [watchlist]);

  const handleStockClick = async (symbol: string) => {
    try {
      const response = await apiCall(`/api/trade/details?symbol=${symbol}`);
      const details = await response.json();
      setTradeDetails(details);
      setSelectedSymbol(symbol);
    } catch (error) {
      console.error('Failed to fetch trade details:', error);
    }
  };

  const handleCloseModal = () => {
    setSelectedSymbol(null);
    setTradeDetails(null);
  };

  const updateWatchlist = async () => {
    try {
      await apiCall(`/api/config/symbols?list=${encodeURIComponent(watchlist)}`);
    } catch (error) {
      console.error('Failed to update watchlist:', error);
    }
  };

  return (
    <div className="container">
      <h1 style={{ 
        color: '#fff', 
        textAlign: 'center', 
        marginBottom: '32px',
        fontSize: '36px',
        fontWeight: '700',
        textShadow: '0 4px 8px rgba(0,0,0,0.3)'
      }}>
        <span className="live-indicator"></span>
        Options Trading Platform
        <div style={{ fontSize: '14px', marginTop: '8px', opacity: 0.8 }}>
          {connectionStatus}
        </div>
      </h1>

      <div style={{ 
        background: 'rgba(255,255,255,0.95)', 
        padding: '20px', 
        borderRadius: '16px', 
        marginBottom: '32px',
        backdropFilter: 'blur(15px)'
      }}>
        <h3>Watchlist</h3>
        <div style={{ display: 'flex', gap: '12px', alignItems: 'center', marginTop: '12px' }}>
          <input
            type="text"
            value={watchlist}
            onChange={(e) => setWatchlist(e.target.value)}
            placeholder="Enter symbols (e.g., AAPL,MSFT,TSLA)"
            style={{
              flex: 1,
              padding: '12px 16px',
              borderRadius: '12px',
              border: '2px solid #e0e0e0',
              fontSize: '16px',
              outline: 'none'
            }}
          />
          <button
            onClick={updateWatchlist}
            style={{
              background: 'linear-gradient(135deg, #007aff, #5856d6)',
              color: 'white',
              border: 'none',
              padding: '12px 24px',
              borderRadius: '12px',
              fontWeight: '600',
              cursor: 'pointer'
            }}
          >
            Update
          </button>
        </div>
      </div>

      <div className="grid">
        {quotes.map((quote) => (
          <StockCard
            key={quote.symbol}
            quote={quote}
            onClick={() => handleStockClick(quote.symbol)}
          />
        ))}
      </div>

      {selectedSymbol && tradeDetails && (
        <TradeDetailsModal
          symbol={selectedSymbol}
          details={tradeDetails}
          onClose={handleCloseModal}
        />
      )}
    </div>
  );
};

export default App;
