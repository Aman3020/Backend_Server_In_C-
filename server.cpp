#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    bind(server_fd, (sockaddr*)&address, sizeof(address));
    listen(server_fd, 10);

    std::cout << "Server running on http://localhost:8080\n";

    while (true) {
        SOCKET client_fd = accept(server_fd, nullptr, nullptr);

        char buffer[30000] = {0};
        recv(client_fd, buffer, 30000, 0);

        std::cout << "Request:\n" << buffer << std::endl;

        std::string response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Content-Length: 13\r\n"
            "\r\n"
            "Hello, world! app kaise ho";

        send(client_fd, response.c_str(), response.size(), 0);
        closesocket(client_fd);
    }

    WSACleanup();
    return 0;
}
