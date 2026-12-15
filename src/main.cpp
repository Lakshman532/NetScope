#include <bits/stdc++.h>

#include "netscope/dns_resolver.h"
#include "netscope/tcp_checker.h"
#include "netscope/monitor.h"
#include "netscope/diagnosis.h"

using namespace std;

int main() {

    cout << "====================================\n";
    cout << "          NETSCOPE v1.0             \n";
    cout << "   NETWORK DIAGNOSTIC PLATFORM      \n";
    cout << "====================================\n";

    string hostname;
    unsigned short port;
    int attempts;

    cout << "\nEnter a domain name: ";
    cin >> hostname;

    cout << "Enter port number: ";
    cin >> port;

    cout << "Enter number of test attempts: ";
    cin >> attempts;

    if (attempts <= 0) {
        cout << "Number of attempts must be greater than zero.\n";
        return 1;
    }

    // DNS Resolution
    cout << "\n========== DNS RESOLUTION ==========\n";

    vector<string> ip_addresses =
        netscope::resolve_hostname(hostname);

    bool dns_success = !ip_addresses.empty();

    if (!dns_success) {
        cout << "DNS resolution failed.\n";
    }
    else {
        cout << "DNS Resolution Successful!\n";

        for (const string& ip : ip_addresses) {
            cout << "IP Address: " << ip << "\n";
        }
    }

    // TCP Performance Monitoring
    netscope::MonitorStats stats =
        netscope::monitor_tcp_connection(
            hostname,
            port,
            attempts
        );

    // Performance Summary
    cout << "\n========== PERFORMANCE SUMMARY ==========\n";

    cout << "Total Attempts: " << stats.total_attempts << "\n";
    cout << "Successful Attempts: " << stats.successful_attempts << "\n";
    cout << "Failed Attempts: " << stats.failed_attempts << "\n";

    cout << fixed << setprecision(2);

    cout << "Success Rate: " << stats.success_rate << "%\n";
    cout << "Failure Rate: " << stats.failure_rate << "%\n";

    if (stats.successful_attempts > 0) {

        cout << "Minimum Connection Time: "
             << stats.min_time_ms << " ms\n";

        cout << "Maximum Connection Time: "
             << stats.max_time_ms << " ms\n";

        cout << "Average Connection Time: "
             << stats.average_time_ms << " ms\n";
    }
    else {
        cout << "No successful connections. "
             << "Timing statistics unavailable.\n";
    }

    // Network Diagnosis
    int error_code = 0;

    if (stats.failed_attempts > 0) {
            netscope::TcpResult last_test =
            netscope::test_tcp_connection(hostname, port);

        if (!last_test.connected) {
            error_code = last_test.error_code;
        }
    }

    netscope::Diagnosis diagnosis =
        netscope::diagnose_network(
            dns_success,
            stats.successful_attempts > 0,
            error_code
        );

    cout << "\n========== NETWORK DIAGNOSIS ==========\n";

    cout << "Status: " << diagnosis.status << "\n";
    cout << "Problem: " << diagnosis.problem << "\n";
    cout << "Recommendation: "
         << diagnosis.recommendation << "\n";

    cout << "\n====================================\n";
    cout << "       NETSCOPE TEST COMPLETED       \n";
    cout << "====================================\n";

    return 0;
}
