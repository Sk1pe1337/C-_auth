#pragma once
#include <string>
std::string hash_password(const std::string& plaintext);
bool verify_password(const std::string& plaintext, const std::string& hash);