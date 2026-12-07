#pragma once
#include <memory>
#include <vector>
#include <iostream>

// Подключаем сгенерированные файлы ODB для Client
#include "client.hxx"
#include "client-odb.hxx" 

// Подключаем заголовочные файлы ODB для работы с БД
#include <odb/database.hxx>
#include <odb/transaction.hxx>
#include <odb/query.hxx>

class ClientRepository {
public:
    // Конструктор принимает ссылку на базу данных
    explicit ClientRepository(odb::database& db) : db_(db) {}

    // 1. ДОБАВЛЕНИЕ (CREATE)
    long addClient(const std::string& name, const std::string& phone, const boost::gregorian::date& birthdate) {
        Client client;
        client.setName(name);
        client.setPhone(phone);
        client.setBirthdate(birthdate);

        try {
            odb::transaction t(db_.begin());
            // persist() сохраняет объект в БД и автоматически заполняет поле id_
            long id = db_.persist(client);
            t.commit();
            
            std::cout << "Клиент успешно добавлен. ID: " << id << std::endl;
            return id;
        } catch (const odb::exception& e) {
            // Здесь перехватываются ошибки БД (например, нарушение UNIQUE по телефону)
            std::cerr << "Ошибка при добавлении клиента: " << e.what() << std::endl;
            throw; // Пробрасываем ошибку дальше, если нужно
        }
    }

    // 2. ЧТЕНИЕ ПО ID (READ ONE)
    std::unique_ptr<Client> getClientById(long id) {
        try {
            odb::transaction t(db_.begin());
            // load() ищет объект по первичному ключу и бросает исключение, если не найден
            std::unique_ptr<Client> client(db_.load<Client>(id));
            t.commit();
            return client;
        } catch (const odb::object_not_persistent& e) {
            std::cerr << "Клиент с ID " << id << " не найден." << std::endl;
            return nullptr;
        } catch (const odb::exception& e) {
            std::cerr << "Ошибка при поиске: " << e.what() << std::endl;
            return nullptr;
        }
    }

    // 3. ЧТЕНИЕ ВСЕХ (READ ALL)
    std::vector<Client> getAllClients() {
        odb::transaction t(db_.begin());
        // query<Client>() возвращает запрос на выборку всех записей
        typedef odb::query<Client> query;
        auto result = db_.query<Client>(query(true));

        std::vector<Client> clients;
        for (const auto& c : result) {
            clients.push_back(c);
        }
        t.commit();
        return clients;
    }

    // 4. ОБНОВЛЕНИЕ (UPDATE)
    bool updateClient(long id, const std::string& newName, const std::string& newPhone) {
        try {
            odb::transaction t(db_.begin());
            
            // Загружаем объект
            std::unique_ptr<Client> client(db_.load<Client>(id));
            
            // Изменяем поля
            client->setName(newName);
            client->setPhone(newPhone);
            
            // update() сохраняет изменения в БД
            db_.update(*client);
            
            t.commit();
            return true;
        } catch (const odb::exception& e) {
            std::cerr << "Ошибка при обновлении: " << e.what() << std::endl;
            return false;
        }
    }

    // 5. УДАЛЕНИЕ (DELETE)
    bool deleteClient(long id) {
        try {
            odb::transaction t(db_.begin());
            
            // erase() удаляет объект по ID
            db_.erase<Client>(id);
            
            t.commit();
            return true;
        } catch (const odb::object_not_persistent& e) {
            std::cerr << "Невозможно удалить: клиент с ID " << id << " не найден." << std::endl;
            return false;
        } catch (const odb::exception& e) {
            // Например, если есть связанные записи в таблице booking (нарушение Foreign Key)
            std::cerr << "Ошибка при удалении: " << e.what() << std::endl;
            return false;
        }
    }

private:
    odb::database& db_;
};