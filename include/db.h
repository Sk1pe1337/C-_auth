#pragma once
#include <pqxx/pqxx>
#include <memory>
#include <mutex>
#include <string>
#include "config.h"

class Database {
public:
    explicit Database(const Config& cfg);

    template<typename Func>
    auto transaction(Func&& fn) -> decltype(fn(std::declval<pqxx::work&>())) {
        std::lock_guard<std::mutex> lock(mutex_);
        ensure_connected();
        pqxx::work txn(*conn_);
        auto result = fn(txn);
        txn.commit();
        return result;
    }

private:
    void ensure_connected();

    std::string conn_str_;
    std::unique_ptr<pqxx::connection> conn_;
    std::mutex mutex_;
};
