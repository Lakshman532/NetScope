#include <bits/stdc++.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#include "netscope/tcp_checker.h"

using namespace std;

namespace netscope {

    TcpResult test_tcp_connection(
        const string& hostname,
        unsigned short port,
        int timeout_ms
    ) {

        TcpResult result = {false, 0, 0.0};

        WSADATA wsaData;

        int startup_result = WSAStartup(
            MAKEWORD(2, 2),
            &wsaData
        );

        if (startup_result != 0) {
            result.error_code = startup_result;
            return result;
        }

        addrinfo hints = {};
        addrinfo* addresses = nullptr;

        hints.ai_family = AF_UNSPEC;
        hints.ai_socktype = SOCK_STREAM;
        hints.ai_protocol = IPPROTO_TCP;

        string service = to_string(port);

        int lookup_result = getaddrinfo(
            hostname.c_str(),
            service.c_str(),
            &hints,
            &addresses
        );

        if (lookup_result != 0) {
            result.error_code = lookup_result;
            WSACleanup();
            return result;
        }

        for (addrinfo* current = addresses;
             current != nullptr;
             current = current->ai_next) {

            SOCKET sock = socket(
                current->ai_family,
                current->ai_socktype,
                current->ai_protocol
            );

            if (sock == INVALID_SOCKET) {
                result.error_code = WSAGetLastError();
                continue;
            }

            u_long mode = 1;

            if (ioctlsocket(sock, FIONBIO, &mode) == SOCKET_ERROR) {
                result.error_code = WSAGetLastError();
                closesocket(sock);
                continue;
            }

            auto start_time = chrono::steady_clock::now();

            int connect_result = connect(
                sock,
                current->ai_addr,
                static_cast<int>(current->ai_addrlen)
            );

            bool connected = false;

            if (connect_result == 0) {
                connected = true;
                result.error_code = 0;
            }
            else {
                int error = WSAGetLastError();

                if (error == WSAEWOULDBLOCK ||
                    error == WSAEINPROGRESS )
                     {

                    
                    fd_set write_set;
		    fd_set except_set;

		    FD_ZERO(&write_set);
		    FD_ZERO(&except_set);

	            FD_SET(sock, &write_set);
		    FD_SET(sock, &except_set);

                    timeval timeout;
                    timeout.tv_sec = timeout_ms / 1000;
                    timeout.tv_usec = (timeout_ms % 1000) * 1000;

                    int select_result = select(
                        0,
                        nullptr,
                        &write_set,
                        &except_set,
                        &timeout
                    );

                    if (select_result > 0) {

                        int socket_error = 0;
                        int option_length = sizeof(socket_error);

                        if (getsockopt(
                            sock,
                            SOL_SOCKET,
                            SO_ERROR,
                            reinterpret_cast<char*>(&socket_error),
                            &option_length
                        ) == SOCKET_ERROR) {

                            result.error_code = WSAGetLastError();
                        }
                        else if (socket_error == 0) {
                            connected = true;
                            result.error_code = 0;
                        }
                        else {
                            result.error_code = socket_error;
                        }
                    }
                    else if (select_result == 0) {
                        result.error_code = WSAETIMEDOUT;
                    }
                    else {
                        result.error_code = WSAGetLastError();
                    }
                }
                else {
                    result.error_code = error;
                }
            }

            auto end_time = chrono::steady_clock::now();

            result.connect_time_ms =
                chrono::duration<double, milli>(
                    end_time - start_time
                ).count();

            closesocket(sock);

            if (connected) {
                result.connected = true;
                break;
            }
        }

        freeaddrinfo(addresses);
        WSACleanup();

        return result;
    }

}
