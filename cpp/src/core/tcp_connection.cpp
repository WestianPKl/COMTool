#include "core/tcp_connection.hpp"

int TcpConnection::wait_socket(WaitMode mode)
{
    timeval tv{};
    tv.tv_sec = timeout_ / 1000;
    tv.tv_usec = (timeout_ % 1000) * 1000;

    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(socket_, &fds);

    if (mode == WaitMode::Read) {
        return select(0, &fds, nullptr, nullptr, &tv);
    } else {
        return select(0, nullptr, &fds, nullptr, &tv);
    }
}

bool TcpConnection::connect()
{
    if (is_connected()) {
        throw std::runtime_error("Already connected");
    }

    if (ip_.empty()) {
        throw std::runtime_error("IP address is empty");
    }

    if (port_ <= 0 || port_ > 65535) {
        throw std::runtime_error("Invalid port number");
    }
    
    WSADATA wsa_data{};

    last_error_ = WSAStartup(MAKEWORD(2, 2), &wsa_data);
    if (last_error_ != 0) {
        return false;
    }

    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        last_error_ = WSAGetLastError();
        WSACleanup();
        return false;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port_);

    int result = inet_pton(AF_INET, ip_.c_str(), &server_addr.sin_addr);
    if (result <= 0) {
        if (result == 0) {
            last_error_ = WSAEINVAL;
        }
        if (result == -1)
        {
            last_error_ = WSAGetLastError();
        }
        closesocket(sock);
        WSACleanup();
        return false;
    }

    if (::connect(sock, reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) == SOCKET_ERROR) {
        last_error_ = WSAGetLastError();
        int result_close = closesocket(sock);
        if (result_close == SOCKET_ERROR) {
            last_error_ = WSAGetLastError();
        }
        WSACleanup();
        return false;
    }

    u_long mode = 1;
    if (ioctlsocket(sock, FIONBIO, &mode) == SOCKET_ERROR) {
        last_error_ = WSAGetLastError();
        closesocket(sock);
        WSACleanup();
        return false;
    }

    socket_ = sock;
    return true;
}

bool TcpConnection::disconnect()
{
    if (socket_ != INVALID_SOCKET) {
        if(closesocket(socket_) == SOCKET_ERROR) {
            last_error_ = WSAGetLastError();
            return false;
        }
        WSACleanup();
        socket_ = INVALID_SOCKET;
        return true;
    }
    return false;
}

bool TcpConnection::send(std::span<const uint8_t> data)
{
    if (data.empty() || data.size() > INT_MAX) {
        return false;
    }

    if (socket_ == INVALID_SOCKET) {
        return false;
    }
    
    
    size_t total_sent = 0;
    while (total_sent < data.size()) {
        auto remaining = data.subspan(total_sent);

        int result = wait_socket(WaitMode::Write);
        if (result == SOCKET_ERROR) {
            last_error_ = WSAGetLastError();
            return false;
        }
        if (result == 0) {
            last_error_ = WSAETIMEDOUT;
            return false;
        }

        int sent = ::send(socket_, reinterpret_cast<const char*>(remaining.data()), static_cast<int>(remaining.size()), 0);
        if (sent == SOCKET_ERROR) {
            int error = WSAGetLastError();
            if (error == WSAEWOULDBLOCK) {
                continue;
            }
            last_error_ = error;

            return false;
        }
        if (sent == 0) {
            last_error_ = WSAECONNRESET;
            return false;
        }
        total_sent += static_cast<size_t>(sent);
    }

    return true;
}

bool TcpConnection::receive(std::span<uint8_t> data, size_t& bytes_read)
{
    bytes_read = 0;

    if (socket_ == INVALID_SOCKET) {
        return false;
    }

    if (data.empty() || data.size() > INT_MAX) {
        return false;
    }

    int select_result = wait_socket(WaitMode::Read);

    if (select_result == SOCKET_ERROR) {
        last_error_ = WSAGetLastError();
        return false;
    }

    if (select_result == 0) {
        return true;
    }

    int result = ::recv(socket_, reinterpret_cast<char*>(data.data()), static_cast<int>(data.size()), 0);
    if (result == SOCKET_ERROR) {
        int error = WSAGetLastError();

        if (error == WSAEWOULDBLOCK) {
            return true;
        }

        last_error_ = error;
        return false;
    }
    if (result == 0) {
        disconnect();
        return false;
    }
    
    bytes_read = static_cast<size_t>(result);
    return true;
}
