#ifndef LOCATION_CONFIG_HPP
#define LOCATION_CONFIG_HPP

#include <string>
#include <vector>

class LocationConfig {
public:
    // syntax: location /path { ... }
    std::string route_path;

    // directives
    std::string root;

    std::vector<std::string> allowed_methods;  // GET, POST, DELETE, ...

    std::vector<std::string> index;            // e.g. {"index.html", "index.php"}

    bool autoindex;

    // redirect (return)
    bool        has_redirect;
    int         redirect_code;                 // e.g. 301
    std::string redirect_url;                  // e.g. "/new-page"

    // upload
    bool        upload_enabled;
    std::string upload_path;

    // CGI
    std::vector<std::string> cgi_extension;    // { ".php", ".py" }
    std::string              cgi_path;         // "/usr/bin/php-cgi"
};

#endif