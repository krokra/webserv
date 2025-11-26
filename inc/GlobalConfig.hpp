#ifndef GLOBAL_CONFIG_HPP
#define GLOBAL_CONFIG_HPP

#include <string>
#include <vector>
#include <map>

class ServerConfig;

class GlobalConfig {
public:
    size_t client_max_body_size;                          // global default
    std::map<int, std::string> default_error_pages;       // e.g. 404 → "/errors/404.html"

    std::vector<ServerConfig> servers;                    // all server {} blocks
};

#endif