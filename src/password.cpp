#include "password.h"
#include <crypt.h>
#include <cstring>
#include <stdexcept>
#include <random>
#include <array>

using namespace std;

static string random_bytes(size_t n) {
    array<unsigned char, 16> buf{};
    random_device rd;
    uniform_int_distribution<unsigned char> dist(0, 255);
    for (auto& b : buf) b = dist(rd);
    return string(reinterpret_cast<char*>(buf.data()), buf.size());
}

string hash_password(const string& plaintext) {
    char salt_buf[32]{};
    string rnd = random_bytes(16);

    const char* salt = crypt_gensalt_rn(
        "$2b$", 12,
        rnd.data(),
        (int)rnd.size(),
        salt_buf,
        sizeof(salt_buf)
    );

    if (!salt)
        throw runtime_error("crypt_gensalt_rn завершился с ошибкой");

    struct crypt_data cd{};
    cd.initialized = 0;
    const char* hashed = crypt_r(plaintext.c_str(), salt, &cd);

    if (!hashed)
        throw runtime_error("crypt_r завершился с ошибкой");

    return string(hashed);
}

bool verify_password(const string& plaintext, const string& stored_hash) {
    struct crypt_data cd{};
    cd.initialized = 0;
    const char* result = crypt_r(plaintext.c_str(), stored_hash.c_str(), &cd);
    if (!result) return false;
    return string(result) == stored_hash;
}