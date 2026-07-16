#pragma once
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

struct ValidationResult {
    bool valid = true;
    std::vector<std::string> errors;

    void fail(const std::string& msg) {
        valid = false;
        errors.push_back(msg);
    }
};

ValidationResult validate_register(const nlohmann::json& body);
bool is_valid_email(const std::string& email);