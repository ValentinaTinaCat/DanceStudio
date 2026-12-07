#pragma db object table("booking")
class Booking {
public:
    // ... геттеры/сеттеры ...
private:
    friend class odb::access;
    
    #pragma db id column("client_id")
    long clientId_;
    
    #pragma db id column("schedule_id")
    long scheduleId_;
    
    #pragma db not_null column("status")
    std::string status_;
    
    #pragma db not_null column("payed")
    bool payed_ = false;
};