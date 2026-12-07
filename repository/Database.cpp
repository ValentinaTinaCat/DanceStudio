#include "Database.h"
#include <cstdlib>
#include <stdexcept>

std::shared_ptr<odb::pgsql::database> Database::create() {
    // Читаем переменные окружения 
    const char* user = std::getenv("EQDB_USER");
    const char* pass = std::getenv("EQDB_PASS");
    const char* name = std::getenv("EQDB_NAME");
    const char* host = std::getenv("EQDB_HOST");

    if (!user || !pass || !name || !host) {
        throw std::runtime_error("Не заданы переменные окружения для подключения к БД");
    }

    return std::make_shared<odb::pgsql::database>(user, pass, name, host, 5432);
}