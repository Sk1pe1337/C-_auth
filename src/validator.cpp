#include "validator.h"
#include <regex>
#include <cctype>
#include <set>

using namespace std;

bool is_valid_email(const string& email) {
    static const regex email_re(
        R"(^[^@\s]+@[^@\s]+\.[^@\s]+$)",
        regex::icase
    );
    return regex_match(email, email_re);
}

static bool is_valid_password(const string& pw) {
    if (pw.size() < 8 || pw.size() > 20) return false;
    bool has_upper = false, has_lower = false, has_digit = false;
    for (char c : pw) {
        if (isupper((unsigned char)c)) has_upper = true;
        if (islower((unsigned char)c)) has_lower = true;
        if (isdigit((unsigned char)c)) has_digit = true;
    }
    return has_upper && has_lower && has_digit;
}

static bool is_valid_inn(const string& inn) {
    if (inn.size() != 10 && inn.size() != 12) return false;
    for (char c : inn)
        if (!isdigit((unsigned char)c)) return false;
    return true;
}

static const set<string> ALLOWED_ROLES = {
    "individual", "logistics_partner", "business_account"
};

static const set<string> FORBIDDEN_ROLES = {
    "admin", "superuser", "root", "moderator"
};

ValidationResult validate_register(const nlohmann::json& body) {
    ValidationResult res;

    
    if (!body.contains("username") || !body["username"].is_string())
        res.fail("username обязателен");
    else {
        string u = body["username"].get<string>();
        if (u.empty() || u.size() > 64)
            res.fail("username должен быть 1-64 символа");
    }

    
    if (!body.contains("email") || !body["email"].is_string())
        res.fail("email обязателен");
    else {
        string e = body["email"].get<string>();
        if (e.size() > 255 || !is_valid_email(e))
            res.fail("email невалидный или превышает 255 символов");
    }

    
    if (!body.contains("phone") || !body["phone"].is_string())
        res.fail("phone обязателен");
    else if (body["phone"].get<string>().size() > 32)
        res.fail("phone не должен превышать 32 символа");

    // password
    if (!body.contains("password") || !body["password"].is_string())
        res.fail("password обязателен");
    else if (!is_valid_password(body["password"].get<string>()))
        res.fail("password: 8-20 символов, минимум 1 заглавная, 1 строчная, 1 цифра");

    
    string role = "individual";
    if (body.contains("role") && body["role"].is_string()) {
        role = body["role"].get<string>();
        if (FORBIDDEN_ROLES.count(role))
            res.fail("role '" + role + "' запрещена");
        else if (!ALLOWED_ROLES.count(role))
            res.fail("role должна быть: individual, logistics_partner, business_account");
    }

    
    if (role == "business_account") {
        if (!body.contains("company_name") || !body["company_name"].is_string() ||
            body["company_name"].get<string>().empty())
            res.fail("company_name обязателен для business_account");
        else if (body["company_name"].get<string>().size() > 256)
            res.fail("company_name не должен превышать 256 символов");
    }

    
    if (body.contains("inn") && !body["inn"].is_null()) {
        if (!body["inn"].is_string() || !is_valid_inn(body["inn"].get<string>()))
            res.fail("inn должен быть строкой из 10 или 12 цифр");
    }

    
    if (body.contains("metadata") && !body["metadata"].is_null()) {
        if (!body["metadata"].is_object())
            res.fail("metadata должен быть JSON объектом");
        else if (body["metadata"].dump().size() > 4 * 1024)
            res.fail("metadata не должен превышать 4KB");
    }

    return res;
}