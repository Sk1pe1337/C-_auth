#include "config.h"
#include <sstream>

using namespace std;

static string require_env(const char* name) {
    const char* val = getenv(name);
    if (!val || val[0] == '\0')
        throw runtime_error(string("Missing required env var: ") + name);
    return val;
}

static string optional_env(const char* name, const char* default_val) {
    const char* val = getenv(name);
    return (val && val[0] != '\0') ? val : default_val;
}

Config Config::from_env() {
    Config cfg;
    cfg.db_host     = require_env("DB_HOST");
    cfg.db_port     = stoi(optional_env("DB_PORT", "5432"));
    cfg.db_name     = require_env("DB_NAME");
    cfg.db_user     = require_env("DB_USER");
    cfg.db_password = require_env("DB_PASSWORD");
    cfg.server_port = stoi(optional_env("SERVER_PORT", "8080"));
    return cfg;
}

string Config::pg_conn_string() const {
    ostringstream oss;
    oss << "host="      << db_host
        << " port="     << db_port
        << " dbname="   << db_name
        << " user="     << db_user
        << " password=" << db_password
        << " connect_timeout=5";
    return oss.str();
}