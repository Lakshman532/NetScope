
#include <bits/stdc++.h>

#include <winsock2.h>
#include <ws2tcpip.h>

#include "netscope/dns_resolver.h"

using namespace std;

namespace netscope {

    vector<string> resolve_hostname(const string& hostname) {

        vector<string> ip_addresses;

        // Initialize Windows networking
        WSADATA wsaData;

        int result = WSAStartup(MAKEWORD(2, 2), &wsaData);

        if (result != 0) {
            cerr << "Winsock initialization failed.\n";
            return ip_addresses;
        }

        // Prepare DNS lookup information
        addrinfo hints = {};
        addrinfo* results = nullptr;

        hints.ai_family = AF_UNSPEC;
        hints.ai_socktype = SOCK_STREAM;

        // Perform DNS lookup
        result = getaddrinfo(
            hostname.c_str(),
            nullptr,
            &hints,
            &results
        );

        if (result != 0) {
            cerr << "DNS resolution failed: "
                 << hostname << "\n";
            cerr <<"Reason: "
                 << gai_strerrorA(result) << "\n";

            WSACleanup();
            return ip_addresses;
        }

        // Convert IP addresses into readable strings
        char ip_string[INET6_ADDRSTRLEN];

        for (addrinfo* current = results;
             current != nullptr;
             current = current->ai_next) {

            void* address = nullptr;

            if (current->ai_family == AF_INET) {
                sockaddr_in* ipv4 =
                    reinterpret_cast<sockaddr_in*>(current->ai_addr);

                address = &(ipv4->sin_addr);
            }
            else if (current->ai_family == AF_INET6) {
                sockaddr_in6* ipv6 =
                    reinterpret_cast<sockaddr_in6*>(current->ai_addr);

                address = &(ipv6->sin6_addr);
            }

            if (address != nullptr) {

                inet_ntop(
                    current->ai_family,
                    address,
                    ip_string,
                    sizeof(ip_string)
                );

                string ip = ip_string;

                // Avoid duplicate IP addresses
                if (find(ip_addresses.begin(),
                         ip_addresses.end(), ip) == ip_addresses.end()) {

                    ip_addresses.push_back(ip);
                }
            }
        }

        // Release DNS result memory
        freeaddrinfo(results);

        // Clean up Winsock
        WSACleanup();

        return ip_addresses;
    }

}
