#pragma once

#ifdef _WIN32
#include <windows.h>
#include <winhttp.h>
#if defined(_MSC_VER)
#pragma comment(lib, "winhttp.lib")
#endif
#include <string>
#include <vector>

namespace util {

inline bool http_get_https_winhttp(const std::wstring& host,
                                   const std::wstring& path_query,
                                   std::string& out_body) noexcept {
  bool ok = false;
  HINTERNET hSession = WinHttpOpen(L"OptionsTrading/1.0",
                                   WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                   WINHTTP_NO_PROXY_NAME,
                                   WINHTTP_NO_PROXY_BYPASS, 0);
  if (!hSession) return false;
  HINTERNET hConnect = WinHttpConnect(hSession, host.c_str(), INTERNET_DEFAULT_HTTPS_PORT, 0);
  if (!hConnect) { WinHttpCloseHandle(hSession); return false; }
  HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", path_query.c_str(), NULL,
                                          WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                          WINHTTP_FLAG_SECURE);
  if (!hRequest) { WinHttpCloseHandle(hConnect); WinHttpCloseHandle(hSession); return false; }
  BOOL bResults = WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                                     WINHTTP_NO_REQUEST_DATA, 0, 0, 0);
  if (bResults) bResults = WinHttpReceiveResponse(hRequest, NULL);
  if (bResults) {
    DWORD dwSize = 0;
    do {
      if (!WinHttpQueryDataAvailable(hRequest, &dwSize)) break;
      if (dwSize == 0) { ok = true; break; }
      std::vector<char> buf(dwSize);
      DWORD downloaded = 0;
      if (!WinHttpReadData(hRequest, buf.data(), dwSize, &downloaded)) break;
      out_body.append(buf.data(), buf.data() + downloaded);
    } while (dwSize > 0);
  }
  WinHttpCloseHandle(hRequest);
  WinHttpCloseHandle(hConnect);
  WinHttpCloseHandle(hSession);
  return ok;
}

} // namespace util

#endif


