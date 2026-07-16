#include <iostream>
#include <stdexcept>
#include <crow.h>
#include "config.h"
#include "db.h"
#include "auth_handler.h"

using namespace std;

int main() {
    // 1. Читаем конфиг из env vars
    Config cfg;
    try {
        cfg = Config::from_env();
    } catch (const exception& e) {
        cerr << "[FATAL] Ошибка конфига: " << e.what() << "\n";
        return 1;
    }

    cout << "[INFO] Запускаем сервер на порту " << cfg.server_port << "\n";

    // 2. Подключаемся к PostgreSQL
    Database db(cfg);

    // 3. Создаём Crow приложение
    crow::SimpleApp app;

    // Проверка что сервер живой
    CROW_ROUTE(app, "/health")([]() {
        return crow::response{200, R"({"status":"ok"})"};
    });

    // Регистрируем маршруты
    register_auth_routes(app, db);

    // 4. Запускаем
    app.port(cfg.server_port)
       .multithreaded()
       .run();

    return 0;
}