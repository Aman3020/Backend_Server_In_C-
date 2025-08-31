# Backend Server (C++) — Windows Winsock2

What this server does
- Very small single-threaded TCP HTTP-like server using Winsock2.
- Listens on port 8080, accepts one connection at a time, prints the incoming request to stdout, then replies with a fixed HTTP 200 response body:
  "Hello, world! app kaise ho"

Requirements
- Windows (code uses Winsock2).
- C++17 compatible compiler (MSVC / MinGW).
- Link against Ws2_32 (Ws2_32.lib / -lws2_32).

Build examples
- MSVC (Developer Command Prompt):
  cl /EHsc server.cpp ws2_32.lib
- MinGW:
  g++ -std=c++17 -O2 server.cpp -lws2_32 -o server.exe

Run
- From the folder containing server.exe:
  ./server.exe
- Server listens on http://localhost:8080 by default.

Behavior and testing
- The server blocks on accept and handles one client at a time.
- After starting, test with:
  curl http://localhost:8080/
  or
  nc localhost 8080
  then paste an HTTP request like `GET / HTTP/1.1\r\nHost: localhost\r\n\r\n`

Important note — Content-Length bug
- Current implementation sets `Content-Length: 13` but the response body is longer ("Hello, world! app kaise ho" — 26 bytes). This mismatch can cause clients to hang or misinterpret the response.
- Quick fixes:
  - Update the header to the correct length (13 -> 26) in server.cpp.
  - Better: compute the response string first and set Content-Length dynamically. Example change idea (conceptual):
    - std::string body = "Hello, world! app kaise ho";
    - std::string response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: " + std::to_string(body.size()) + "\r\n\r\n" + body;

Notes & caveats
- No HTTP parsing — the server just prints incoming bytes and responds with a fixed payload.
- Not production-ready: no concurrency, no input validation, no timeouts, no graceful shutdown.
- If you want help patching server.cpp to compute Content-Length dynamically (or to add /health), tell me and I will provide the exact code diff.

License
- Add your project license here.
  curl http://localhost:8080/health
- Or telnet/netcat for raw TCP:
  nc localhost 8080
