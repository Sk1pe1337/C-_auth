#pragma once
#include <crow.h>
#include "db.h"

void register_auth_routes(crow::SimpleApp& app, Database& db);