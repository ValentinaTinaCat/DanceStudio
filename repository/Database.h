#pragma once
#include <odb/pgsql/database.hxx>
#include <memory>

class Database {
public:
    // Создается подключение с переменными окружения
    static std::shared_ptr<odb::pgsql::database> create();
};