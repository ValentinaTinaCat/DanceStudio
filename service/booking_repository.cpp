#pragma once
#include <memory>
#include <vector>
#include <iostream>
#include <string>

#include "booking.hxx"
#include "booking-odb.hxx"
#include "client.hxx"
#include "schedule.hxx"

#include <odb/database.hxx>
#include <odb/transaction.hxx>
#include <odb/query.hxx>

class BookingRepository {
public:
    explicit BookingRepository(odb::database& db) : db_(db) {}

    // 1. Создание бронирования (CREATE)
    bool addBooking(long client_id, long schedule_id, bool payed = false) {
        try {
            odb::transaction t(db_.begin());
            
            // Загружаем связанные объекты, чтобы привязать их к брони
            auto client = db_.load<Client>(client_id);
            auto schedule = db_.load<Schedule>(schedule_id);

            Booking booking;
            booking.setClient(client);
            booking.setSchedule(schedule);
            booking.setStatus("Запись"); // по умолчанию
            booking.setPayed(payed);

            db_.persist(booking);
            t.commit();
            std::cout << "Бронирование успешно создано." << std::endl;
            return true;
        } catch (const odb::exception& e) {
            std::cerr << "Ошибка при создании брони: " << e.what() << std::endl;
            return false;
        }
    }

    // 2. Получение всех броней (READ ALL)
    std::vector<Booking> getAllBookings() {
        odb::transaction t(db_.begin());
        typedef odb::query<Booking> query;
        auto result = db_.query<Booking>(query(true));
        
        std::vector<Booking> bookings;
        for (const auto& b : result) {
            bookings.push_back(b);
        }
        t.commit();
        return bookings;
    }

    // 3. Получение конкретной брони по ключам (READ ONE)
    std::unique_ptr<Booking> getBooking(long client_id, long schedule_id) {
        try {
            odb::transaction t(db_.begin());
            typedef odb::query<Booking> query;
            
            // Ищем по составному ключу через связи
            auto result = db_.query<Booking>(
                query::client_->id == client_id && 
                query::schedule_->id == schedule_id
            );
            
            std::unique_ptr<Booking> booking;
            for (const auto& b : result) {
                booking = std::make_unique<Booking>(b);
                break;
            }
            t.commit();
            return booking;
        } catch (const odb::exception& e) {
            std::cerr << "Ошибка при поиске брони: " << e.what() << std::endl;
            return nullptr;
        }
    }

    // 4. ИЗМЕНЕНИЕ СТАТУСА И ОПЛАТЫ (UPDATE)
    bool updateBookingStatus(long client_id, long schedule_id, const std::string& newStatus, bool newPayed) {
        // Проверка на допустимые значения (как в вашем SQL CHECK)
        if (newStatus != "Запись" && newStatus != "Отмена") {
            std::cerr << "Ошибка: Недопустимый статус. Разрешено только 'Запись' или 'Отмена'." << std::endl;
            return false;
        }

        try {
            odb::transaction t(db_.begin());
            typedef odb::query<Booking> query;

            // Находим бронь
            auto result = db_.query<Booking>(
                query::client_->id == client_id && 
                query::schedule_->id == schedule_id
            );

            auto it = result.begin();
            if (it == result.end()) {
                std::cerr << "Бронь не найдена." << std::endl;
                return false;
            }

            // Копируем объект, меняем данные и сохраняем
            Booking booking = *it;
            booking.setStatus(newStatus);
            booking.setPayed(newPayed);

            // Обновляем в БД
            db_.update(booking);
            
            t.commit();
            std::cout << "Статус брони успешно обновлен на: " << newStatus << std::endl;
            return true;
        } catch (const odb::exception& e) {
            std::cerr << "Ошибка при обновлении статуса: " << e.what() << std::endl;
            return false;
        }
    }

    // 5. Удаление брони (DELETE)
    bool deleteBooking(long client_id, long schedule_id) {
        try {
            odb::transaction t(db_.begin());
            typedef odb::query<Booking> query;

            auto result = db_.query<Booking>(
                query::client_->id == client_id && 
                query::schedule_->id == schedule_id
            );

            auto it = result.begin();
            if (it == result.end()) {
                std::cerr << "Бронь не найдена для удаления." << std::endl;
                return false;
            }

            db_.erase(*it);
            t.commit();
            std::cout << "Бронь успешно удалена." << std::endl;
            return true;
        } catch (const odb::exception& e) {
            std::cerr << "Ошибка при удалении брони: " << e.what() << std::endl;
            return false;
        }
    }

private:
    odb::database& db_;
};