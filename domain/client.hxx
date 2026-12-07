#pragma once
#include <string>
#include <odb/core.hxx>
#include <odb/nullable.hxx>
#include <boost/date_time/gregorian/gregorian.hpp> // Для работы с датой (DATE)

#pragma db object table("clients")
class Client {
public:
    // Конструктор по умолчанию (нужен для ODB)
    Client() {}

    // --- Геттеры ---
    long getId() const { return id_; }
    const std::string& getName() const { return name_; }
    const std::string& getPhone() const { return phone_; }
    const boost::gregorian::date& getBirthdate() const { return birthdate_; }

    // --- Сеттеры ---
    void setId(long id) { id_ = id; }
    void setName(const std::string& name) { name_ = name; }
    void setPhone(const std::string& phone) { phone_ = phone; }
    void setBirthdate(const boost::gregorian::date& birthdate) { birthdate_ = birthdate; }

private:
    friend class odb::access;

    #pragma db id auto column("client_id")
    long id_ = 0;

    #pragma db column("client_name") not_null
    std::string name_;

    #pragma db column("client_phone") type("VARCHAR(11)") unique not_null
    std::string phone_;

    #pragma db column("client_birthdate") type("DATE") not_null
    boost::gregorian::date birthdate_;
};