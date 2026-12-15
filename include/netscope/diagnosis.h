#ifndef NETSCOPE_DIAGNOSIS_H
#define NETSCOPE_DIAGNOSIS_H

#include <bits/stdc++.h>

using namespace std;

namespace netscope {

    struct Diagnosis {
        string status;
        string problem;
        string recommendation;
    };

    Diagnosis diagnose_network(
        bool dns_success,
        bool tcp_success,
        int error_code
    );

}

#endif
