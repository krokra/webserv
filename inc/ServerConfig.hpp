#ifndef SERVER_CONFIG_HPP
#define SERVER_CONFIG_HPP

#include <string>
#include <vector>
#include <map>
#include "LocationConfig.hpp"

class ServerConfig {
public:
    // listen
    std::string host;                      // "127.0.0.1"
    int         port = 8080;                      // 8080

    // server_name
    std::vector<std::string> server_name;  // e.g. {"mysite.local", "www.mysite.local"}

    // overrides
    size_t client_max_body_size;           // local override
    std::map<int, std::string> error_pages;

    // nested locations
    std::vector<LocationConfig> locations;
};

#endif