// API Configuration - Use direct connection to backend
export const API_BASE_URL = 'http://localhost:8080';

// Helper function to make API calls
export const apiCall = async (endpoint: string, options?: RequestInit): Promise<Response> => {
  const url = `${API_BASE_URL}${endpoint}`;
  
  const response = await fetch(url, {
    mode: 'cors',
    credentials: 'omit',
    ...options,
    headers: {
      'Accept': 'application/json',
      ...options?.headers,
    },
  });
  
  if (!response.ok) {
    throw new Error(`HTTP ${response.status}: ${response.statusText}`);
  }
  
  return response;
};
