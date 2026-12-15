#include <bits/stdc++.h>

#include <winsock2.h>

#include "netscope/diagnosis.h"

using namespace std;

namespace netscope {

    Diagnosis diagnose_network(
        bool dns_success,
        bool tcp_success,
        int error_code
    ) {

        Diagnosis diagnosis;

        // Case 1: DNS resolution failed
        if (!dns_success) {

            diagnosis.status = "DNS FAILURE";

            diagnosis.problem =
                "The hostname could not be resolved.";

            diagnosis.recommendation =
                "Check the domain name, DNS configuration, "
                "and internet connection.";
        }

        // Case 2: TCP connection successful
        else if (tcp_success) {

            diagnosis.status = "HEALTHY";

            diagnosis.problem =
                "The destination server is reachable.";

            diagnosis.recommendation =
                "No action required. The TCP connection succeeded.";
        }

        // Case 3: Connection refused
        else if (error_code == WSAECONNREFUSED) {

            diagnosis.status = "CONNECTION REFUSED";

            diagnosis.problem =
                "The destination actively refused the connection.";

            diagnosis.recommendation =
                "Check whether the service is running "
                "and whether the correct port is being used.";
        }

        // Case 4: Connection timeout
        else if (error_code == WSAETIMEDOUT) {

            diagnosis.status = "CONNECTION TIMEOUT";

            diagnosis.problem =
                "The connection attempt timed out.";

            diagnosis.recommendation =
                "Check network connectivity, firewall rules, "
                "and whether the destination is reachable.";
        }

        // Case 5: Other connection errors
        else {

            diagnosis.status = "NETWORK ERROR";

            diagnosis.problem =
                "An unexpected network error occurred.";

            diagnosis.recommendation =
                "Check the network configuration and "
                "verify the destination server.";
        }

        return diagnosis;
    }

}
