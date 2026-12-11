
#include <bits/stdc++.h>
#include "netscope/dns_resolver.h"

using namespace std;

int main() {

    cout << "====================================\n";
    cout << "          NETSCOPE v1.0             \n";
    cout << "   NETWORK DIAGNOSTIC PLATFORM      \n";
    cout << "====================================\n";

    string hostname;

    cout << "\nEnter a domain name: ";
    cin >> hostname;

    cout << "\nResolving hostname: " << hostname << "\n";

    vector<string> ip_addresses =
        netscope::resolve_hostname(hostname);

    if (ip_addresses.empty()) {
        cout << "\nNo IP addresses found.\n";
    }
    else {
        cout << "\nDNS Resolution Successful!\n";
        cout << "-----------------------------\n";

        for (const string& ip : ip_addresses) {
            cout << "IP Address: " << ip << "\n";
        }
    }

    cout << "\nDNS lookup completed.\n";

    return 0;
}
