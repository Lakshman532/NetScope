#ifndef NETSCOPE_MONITOR_H
#define NETSCOPE_MONITOR_H

#include <bits/stdc++.h>

using namespace std;

namespace netscope {

    struct MonitorStats {
        int total_attempts;
        int successful_attempts;
        int failed_attempts;

        double success_rate;
        double failure_rate;

        double min_time_ms;
        double max_time_ms;
        double average_time_ms;
    };

    MonitorStats monitor_tcp_connection(
        const string& hostname,
        unsigned short port,
        int attempts,
        int timeout_ms = 3000
    );

}

#endif
