#include <bits/stdc++.h>

#include "netscope/dns_resolver.h"
#include "netscope/tcp_checker.h"

using namespace std;

int main() {

    cout << "====================================\n";
    cout << "          NETSCOPE v1.0             \n";
    cout << "   NETWORK DIAGNOSTIC PLATFORM      \n";
    cout << "====================================\n";

    string hostname;
    unsigned short port;

    cout << "\nEnter a domain name: ";
    cin >> hostname;

    cout << "Enter port number: ";
    cin >> port;

    // DNS Resolution
    cout << "\n========== DNS RESOLUTION ==========\n";

    vector<string> ip_addresses =
        netscope::resolve_hostname(hostname);

    if (ip_addresses.empty()) {
        cout << "DNS resolution failed.\n";
    }
    else {
        cout << "DNS Resolution Successful!\n";

        for (const string& ip : ip_addresses) {
            cout << "IP Address: " << ip << "\n";
        }
    }

    // TCP Connectivity Test
    cout << "\n========== TCP CONNECTIVITY ==========\n";

    cout << "Testing " << hostname << ":" << port << "...\n";

    netscope::TcpResult result =
        netscope::test_tcp_connection(hostname, port);

    if (result.connected) {
        cout << "\nTCP Connection Successful!\n";
        cout << "Status: CONNECTED\n";

        cout << fixed << setprecision(2);
        cout << "Connection Time: "
             << result.connect_time_ms << " ms\n";
    }
    else {
        cout << "\nTCP Connection Failed!\n";
        cout << "Status: FAILED\n";
        cout << "Error Code: " << result.error_code << "\n";
    }

    cout << "\n====================================\n";
    cout << "       NETSCOPE TEST COMPLETED       \n";
    cout << "====================================\n";

    return 0;
}
