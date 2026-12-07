#pragma once
#include <memory>
#include <vector>
#include <iostream>
#include "dance_style.hxx"
#include "dance_style-odb.hxx"
#include <odb/database.hxx>
#include <odb/transaction.hxx>
#include <odb/query.hxx>

class DanceStyleRepository {
public:
    explicit DanceStyleRepository(odb::database& db) : db_(db) {}

    // 1. Добавление
    long addStyle(const std::string& name, const odb::nullable<std::string>& category, bool is_pair) {
        DanceStyle style;
        style.setName(name);
        style.setCategory(category);
        style.setIsPair(is_pair);

        try {
            odb::transaction t(db_.begin());
            long id = db_.persist(style);
            t.commit();
            std::cout << "Стиль добавлен. ID: " << id << std::endl;
            return id;
        } catch (const odb::exception& e) {
            std::cerr << "Ошибка добавления стиля: " << e.what() << std::endl;
            throw;
        }
    }

    // 2. Чтение по ID
    std::unique_ptr<DanceStyle> getStyleById(long id) {
        try {
            odb::transaction t(db_.begin());
            auto style = std::unique_ptr<DanceStyle>(db_.load<DanceStyle>(id));
            t.commit();
            return style;
        } catch (const odb::object_not_persistent&) {
            std::cerr << "Стиль с ID " << id << " не найден." << std::endl;
            return nullptr;
        }
    }

    // 3. Чтение всех
    std::vector<DanceStyle> getAllStyles() {
        odb::transaction t(db_.begin());
        typedef odb::query<DanceStyle> query;
        auto result = db_.query<DanceStyle>(query(true));
        std::vector<DanceStyle> styles;
        for (const auto& s : result) styles.push_back(s);
        t.commit();
        return styles;
    }

    // 4. Обновление
    bool updateStyle(long id, const std::string& newName, const odb::nullable<std::string>& newCategory, bool newIsPair) {
        try {
            odb::transaction t(db_.begin());
            auto style = std::unique_ptr<DanceStyle>(db_.load<DanceStyle>(id));
            style->setName(newName);
            style->setCategory(newCategory);
            style->setIsPair(newIsPair);
            db_.update(*style);
            t.commit();
            return true;
        } catch (const odb::exception& e) {
            std::cerr << "Ошибка обновления стиля: " << e.what() << std::endl;
            return false;
        }
    }

    // 5. Удаление
    bool deleteStyle(long id) {
        try {
            odb::transaction t(db_.begin());
            db_.erase<DanceStyle>(id);
            t.commit();
            return true;
        } catch (const odb::object_not_persistent&) {
            std::cerr << "Стиль с ID " << id << " не найден." << std::endl;
            return false;
        } catch (const odb::exception& e) {
            std::cerr << "Ошибка удаления (возможно, есть связанные записи): " << e.what() << std::endl;
            return false;
        }
    }

private:
    odb::database& db_;
};