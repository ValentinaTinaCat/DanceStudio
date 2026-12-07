#include <gtest/gtest.h>
#include <memory>
#include <iostream>

#include <odb/database.hxx>
#include <odb/transaction.hxx>
#include <odb/pgsql/database.hxx>
#include <boost/date_time/gregorian/gregorian.hpp>

#include "../service/client_repository.cpp"
#include "../service/dance_style_repository.cpp"
#include "../service/booking_repository.cpp"

class DatabaseIntegrationTest : public ::testing::Test {
protected:
    std::shared_ptr<odb::database> db;
    std::unique_ptr<ClientRepository> clientRepo;
    std::unique_ptr<DanceStyleRepository> styleRepo;
    std::unique_ptr<BookingRepository> bookingRepo;

    void SetUp() override {
        try {
            // ⚠️ ВПИШИТЕ ВАШИ ДАННЫЕ ДЛЯ ПОДКЛЮЧЕНИЯ К БД
            db = std::make_shared<odb::pgsql::database>(
                "dbname=ds_STP_schema user=postgres password=ВАШ_ПАРОЛЬ host=localhost port=5432"
            );
            clientRepo = std::make_unique<ClientRepository>(*db);
            styleRepo = std::make_unique<DanceStyleRepository>(*db);
            bookingRepo = std::make_unique<BookingRepository>(*db);
        } catch (const std::exception& e) {
            FAIL() << "Ошибка подключения к БД: " << e.what();
        }
    }

    void TearDown() override {
        try {
            odb::transaction t(db->begin());
            db->execute("TRUNCATE TABLE booking, schedule, trainer_styles, dance_style, clients, trainers RESTART IDENTITY CASCADE");
            t.commit();
        } catch (...) {}
    }
};

// ============================================================================
// ТЕСТ 1: КЛИЕНТЫ (Добавили -> Проверили -> Обновили -> Проверили -> Удалили)
// ============================================================================
TEST_F(DatabaseIntegrationTest, Client_FullLifecycle) {
    boost::gregorian::date bday(2000, 1, 1);
    
    std::cout << "[Client] Добавляем клиента..." << std::endl;
    long clientId = clientRepo->addClient("Иван Оригинальный", "89001112233", bday);
    ASSERT_GT(clientId, 0);

    auto addedClient = clientRepo->getClientById(clientId);
    ASSERT_NE(addedClient, nullptr);
    EXPECT_EQ(addedClient->getName(), "Иван Оригинальный");
    
    {
        odb::transaction t(db->begin());
        auto r = db->query<int>("SELECT COUNT(*) FROM clients WHERE client_id = " + std::to_string(clientId));
        EXPECT_EQ(*r.begin(), 1);
        t.commit();
    }

    std::cout << "[Client] Обновляем клиента..." << std::endl;
    bool updated = clientRepo->updateClient(clientId, "Петр Обновленный", "89009998877");
    EXPECT_TRUE(updated);

    auto updatedClient = clientRepo->getClientById(clientId);
    ASSERT_NE(updatedClient, nullptr);
    EXPECT_EQ(updatedClient->getName(), "Петр Обновленный");
    EXPECT_EQ(updatedClient->getPhone(), "89009998877");

    std::cout << "[Client] Удаляем клиента..." << std::endl;
    bool deleted = clientRepo->deleteClient(clientId);
    EXPECT_TRUE(deleted);

    auto deletedClient = clientRepo->getClientById(clientId);
    EXPECT_EQ(deletedClient, nullptr);
    
    {
        odb::transaction t(db->begin());
        auto r = db->query<int>("SELECT COUNT(*) FROM clients WHERE client_id = " + std::to_string(clientId));
        EXPECT_EQ(*r.begin(), 0);
        t.commit();
    }
}

// ============================================================================
// ТЕСТ 2: СТИЛИ ТАНЦЕВ (Добавили -> Проверили -> Обновили -> Проверили -> Удалили)
// ============================================================================
TEST_F(DatabaseIntegrationTest, DanceStyle_FullLifecycle) {
    std::cout << "[Style] Добавляем стиль..." << std::endl;
    long styleId = styleRepo->addStyle("Хип-хоп", odb::nullable<std::string>(), false);
    ASSERT_GT(styleId, 0);

    auto addedStyle = styleRepo->getStyleById(styleId);
    ASSERT_NE(addedStyle, nullptr);
    EXPECT_EQ(addedStyle->getName(), "Хип-хоп");

    std::cout << "[Style] Обновляем стиль..." << std::endl;
    bool updated = styleRepo->updateStyle(styleId, "Хип-хоп (Уличный)", odb::nullable<std::string>("Уличные"), true);
    EXPECT_TRUE(updated);

    auto updatedStyle = styleRepo->getStyleById(styleId);
    ASSERT_NE(updatedStyle, nullptr);
    EXPECT_EQ(updatedStyle->getName(), "Хип-хоп (Уличный)");
    EXPECT_EQ(updatedStyle->getCategory().get(), "Уличные");
    EXPECT_TRUE(updatedStyle->getIsPair());

    std::cout << "[Style] Удаляем стиль..." << std::endl;
    bool deleted = styleRepo->deleteStyle(styleId);
    EXPECT_TRUE(deleted);
    EXPECT_EQ(styleRepo->getStyleById(styleId), nullptr);
}

// ============================================================================
// ТЕСТ 3: БРОНИРОВАНИЕ (Добавили -> Проверили -> Обновили статус -> Проверили -> Удалили)
// ============================================================================
TEST_F(DatabaseIntegrationTest, Booking_FullLifecycle) {
    boost::gregorian::date bday(1990, 1, 1);
    long clientId = clientRepo->addClient("Бронировщик", "89111111111", bday);
    long styleId = styleRepo->addStyle("Сальса", odb::nullable<std::string>("Латина"), false);

    long scheduleId = 0;
    {
        odb::transaction t(db->begin());
        db->execute("INSERT INTO trainers (trainer_name, trainer_birthdate, trainer_phone, work_experience) "
                    "VALUES ('Тренер Тестовый', '1990-01-01', '89990000000', 5) ON CONFLICT DO NOTHING");
        
        db->execute("INSERT INTO schedule (trainer_id, style_id, duration, start_time) "
                    "VALUES (1, " + std::to_string(styleId) + ", 60, NOW()) RETURNING schedule_id");
        
        auto r = db->query<long>("SELECT currval(pg_get_serial_sequence('schedule', 'schedule_id'))");
        scheduleId = *r.begin();
        t.commit();
    }

    std::cout << "[Booking] Создаем бронь..." << std::endl;
    bool created = bookingRepo->addBooking(clientId, scheduleId, false);
    EXPECT_TRUE(created);

    auto addedBooking = bookingRepo->getBooking(clientId, scheduleId);
    ASSERT_NE(addedBooking, nullptr);
    EXPECT_EQ(addedBooking->getStatus(), "Запись");
    EXPECT_FALSE(addedBooking->getPayed());

    std::cout << "[Booking] Меняем статус на 'Отмена'..." << std::endl;
    bool updated = bookingRepo->updateBookingStatus(clientId, scheduleId, "Отмена", true);
    EXPECT_TRUE(updated);

    auto updatedBooking = bookingRepo->getBooking(clientId, scheduleId);
    ASSERT_NE(updatedBooking, nullptr);
    EXPECT_EQ(updatedBooking->getStatus(), "Отмена");
    EXPECT_TRUE(updatedBooking->getPayed());

    std::cout << "[Booking] Удаляем бронь..." << std::endl;
    bool deleted = bookingRepo->deleteBooking(clientId, scheduleId);
    EXPECT_TRUE(deleted);

    EXPECT_EQ(bookingRepo->getBooking(clientId, scheduleId), nullptr);
}