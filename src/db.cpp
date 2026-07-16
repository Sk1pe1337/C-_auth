#include "db.h"
#include <iostream>

using namespace std;

Database::Database(const Config& cfg)
    : conn_str_(cfg.pg_conn_string())
{
    ensure_connected();
}

void Database::ensure_connected() {
    if (!conn_ || !conn_->is_open()) {
        cout << "[DB] Подключаемся к PostgreSQL...\n";
        conn_ = make_unique<pqxx::connection>(conn_str_);
        cout << "[DB] Подключились! Backend PID: " << conn_->backendpid() << "\n";
    }
}
