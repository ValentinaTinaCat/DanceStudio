#pragma once
#include <string>
#include <memory>
#include <odb/core.hxx>
#include <odb/nullable.hxx>

// Для внешних ключей (предполагается, что они у вас уже есть)
#include "client.hxx"
#include "schedule.hxx" 

#pragma db object table("booking")
class Booking {
public:
    Booking() {}

    // --- СЕТТЕРЫ ---
    
    void setClient(const std::shared_ptr<Client>& client) { 
        client_ = client; 
    }
    
    void setSchedule(const std::shared_ptr<Schedule>& schedule) { 
        schedule_ = schedule; 
    }
    
    void setStatus(const std::string& status) { 
        status_ = status; 
    }
    
    void setPayed(bool payed) { 
        payed_ = payed; 
    }

    void setPayed(const odb::nullable<bool>& payed) {
        payed_ = payed;
    }

    // --- ГЕТТЕРЫ ---

    std::shared_ptr<Client> getClient() const { 
        return client_; 
    }
    
    std::shared_ptr<Schedule> getSchedule() const { 
        return schedule_; 
    }
    
    const std::string& getStatus() const { 
        return status_; 
    }
    
    bool getPayed() const { 
        return payed_.get(false); 
    }

    bool isPayedNull() const {
        return payed_.null();
    }

private:
    friend class odb::access;

    #pragma db id column("client_id")
    std::shared_ptr<Client> client_;

    #pragma db id column("schedule_id")
    std::shared_ptr<Schedule> schedule_;

    #pragma db column("status") type("VARCHAR(50)") not_null default("Запись")
    std::string status_ = "Запись";

    // payed может быть NULL
    #pragma db column("payed") null
    odb::nullable<bool> payed_;
};