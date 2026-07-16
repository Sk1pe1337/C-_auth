#pragma once
#include <string>
#include <stdexcept>
#include <cstdlib>

struct Config {
    std::string db_host;
    int         db_port;
    std::string db_name;
    std::string db_user;
    std::string db_password;
    int         server_port;

    static Config from_env();
    std::string pg_conn_string() const;
};