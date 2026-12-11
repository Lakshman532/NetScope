#ifndef NETSCOPE_DNS_RESOLVER_H
#define NETSCOPE_DNS_RESOLVER_H

#include <string>
#include <vector>

using namespace std;

namespace netscope {

    vector<string> resolve_hostname(const string& hostname);

}

#endif
