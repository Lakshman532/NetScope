
#ifndef NETSCOPE_TCP_CHECKER_H
#define NETSCOPE_TCP_CHECKER_H

#include <bits/stdc++.h>

using namespace std;

namespace netscope {

    struct TcpResult {
        bool connected;
        int error_code;
        double connect_time_ms;
    };

    TcpResult test_tcp_connection(
        const string& hostname,
        unsigned short port,
        int timeout_ms = 3000
    );

}

#endif
