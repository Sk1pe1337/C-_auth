#include "auth_handler.h"
#include "validator.h"
#include "password.h"
#include <crow.h>
#include <nlohmann/json.hpp>
#include <pqxx/pqxx>
#include <iostream>
#include <set>

using namespace std;
using json = nlohmann::json;

static const set<string> FORBIDDEN_ROLES = {
    "admin", "superuser", "root", "moderator"
};

static crow::response make_error(int status, const string& code, const string& message) {
    json body = {
        {"success", false},
        {"error",   code},
        {"message", message}
    };
    crow::response res{status, body.dump()};
    res.set_header("Content-Type", "application/json");
    return res;
}

static crow::response make_success(const string& id, const string& username,
                                   const string& email, const string& role) {
    json body = {
        {"success", true},
        {"message", "User registered successfully."},
        {"user", {
            {"id",       id},
            {"username", username},
            {"email",    email},
            {"role",     role}
        }}
    };
    crow::response res{200, body.dump()};
    res.set_header("Content-Type", "application/json");
    return res;
}

void register_auth_routes(crow::SimpleApp& app, Database& db) {

    CROW_ROUTE(app, "/auth/register").methods(crow::HTTPMethod::Post)(
    [&db](const crow::request& req) -> crow::response {

        cout << "[INFO] POST /auth/register\n";

        json body;
        try {
            body = json::parse(req.body);
        } catch (const json::parse_error& e) {
            return make_error(400, "validation_error", "Тело запроса не является валидным JSON");
        }

        if (body.contains("role") && body["role"].is_string()) {
            string role = body["role"].get<string>();
            if (FORBIDDEN_ROLES.count(role)) {
                return make_error(403, "registration_forbidden",
                                  "Роль '" + role + "' запрещена для регистрации");
            }
        }

        ValidationResult vr = validate_register(body);
        if (!vr.valid) {
            json resp = {
                {"success", false},
                {"error",   "validation_error"},
                {"message", "Ошибка валидации"},
                {"details", vr.errors}
            };
            crow::response res{400, resp.dump()};
            res.set_header("Content-Type", "application/json");
            return res;
        }

        string username     = body["username"].get<string>();
        string email        = body["email"].get<string>();
        string phone        = body["phone"].get<string>();
        string password     = body["password"].get<string>();
        string role         = body.value("role", "individual");
        string company_name = body.value("company_name", "");
        string inn          = body.value("inn", "");
        string metadata_str = "null";

        if (body.contains("metadata") && body["metadata"].is_object())
            metadata_str = body["metadata"].dump();

        string pw_hash;
        try {
            pw_hash = hash_password(password);
        } catch (const exception& e) {
            cerr << "[ERROR] Хеширование пароля: " << e.what() << "\n";
            return make_error(500, "internal_error", "Внутренняя ошибка сервера");
        }

        try {
            return db.transaction([&](pqxx::work& txn) -> crow::response {

                pqxx::result rows = txn.exec_params(
                    "INSERT INTO users "
                    "(username, email, phone, password_hash, role, company_name, inn, metadata) "
                    "VALUES ($1, $2, $3, $4, $5, NULLIF($6, ''), NULLIF($7, ''), $8::jsonb) "
                    "RETURNING id, username, email, role",
                    username, email, phone, pw_hash,
                    role, company_name, inn, metadata_str
                );

                string new_id       = rows[0]["id"].as<string>();
                string new_username = rows[0]["username"].as<string>();
                string new_email    = rows[0]["email"].as<string>();
                string new_role     = rows[0]["role"].as<string>();

                cout << "[INFO] Зарегистрирован: " << new_username << " (" << new_id << ")\n";

                return make_success(new_id, new_username, new_email, new_role);
            });

        } catch (const pqxx::unique_violation&) {
            return make_error(400, "registration_failed",
                              "Пользователь с таким username или email уже существует");

        } catch (const pqxx::broken_connection& e) {
            cerr << "[ERROR] Нет связи с БД: " << e.what() << "\n";
            return make_error(500, "internal_error", "Ошибка подключения к базе данных");

        } catch (const pqxx::sql_error& e) {
            cerr << "[ERROR] SQL ошибка: " << e.what() << "\n";
            return make_error(500, "internal_error", "Ошибка базы данных");

        } catch (const exception& e) {
            cerr << "[ERROR] Неожиданная ошибка: " << e.what() << "\n";
            return make_error(500, "internal_error", "Внутренняя ошибка сервера");
        }
    });
}
