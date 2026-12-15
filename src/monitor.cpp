#include <bits/stdc++.h>

#include "netscope/monitor.h"
#include "netscope/tcp_checker.h"

using namespace std;

namespace netscope {

    MonitorStats monitor_tcp_connection(
        const string& hostname,
        unsigned short port,
        int attempts,
        int timeout_ms
    ) {

        MonitorStats stats = {};

        stats.total_attempts = attempts;

        vector<double> connection_times;

        cout << "\n========== PERFORMANCE MONITOR ==========\n";

        for (int i = 1; i <= attempts; i++) {

            cout << "\nAttempt " << i << " of " << attempts << "...\n";

            TcpResult result = test_tcp_connection(
                hostname,
                port,
                timeout_ms
            );

            if (result.connected) {

                stats.successful_attempts++;

                connection_times.push_back(
                    result.connect_time_ms
                );

                cout << "Status: SUCCESS\n";

                cout << fixed << setprecision(2);
                cout << "Connection Time: "
                     << result.connect_time_ms << " ms\n";

            }
            else {

                stats.failed_attempts++;

                cout << "Status: FAILED\n";
                cout << "Error Code: "
                     << result.error_code << "\n";
            }
        }

        // Calculate success and failure percentages
        if (attempts > 0) {

            stats.success_rate =
                (stats.successful_attempts * 100.0) / attempts;

            stats.failure_rate =
                (stats.failed_attempts * 100.0) / attempts;
        }

        // Calculate connection time statistics
        if (!connection_times.empty()) {

            stats.min_time_ms = *min_element(
                connection_times.begin(),
                connection_times.end()
            );

            stats.max_time_ms = *max_element(
                connection_times.begin(),
                connection_times.end()
            );

            double total_time = accumulate(
                connection_times.begin(),
                connection_times.end(),
                0.0
            );

            stats.average_time_ms =
                total_time / connection_times.size();
        }

        return stats;
    }

}
