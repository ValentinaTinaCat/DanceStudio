#pragma once
#include <string>
#include <odb/core.hxx>

#pragma db object table("ds_STP_schema.trainers")
class Trainer {
public:
    long id() const { return id_; }
    const std::string& name() const { return name_; }
    const std::string& birthdate() const { return birthdate_; }
    const std::string& phone() const { return phone_; }
    int experience() const { return experience_; }

    void setName(const std::string& v) { name_ = v; }
    void setBirthdate(const std::string& v) { birthdate_ = v; }
    void setPhone(const std::string& v) { phone_ = v; }
    void setExperience(int v) { experience_ = v; }

private:
    friend class odb::access;
    #pragma db id auto column("trainer_id")
    long id_ = 0;
    #pragma db not_null column("trainer_name")
    std::string name_;
    #pragma db not_null column("trainer_birthdate") type("DATE")
    std::string birthdate_;
    #pragma db not_null unique column("trainer_phone")
    std::string phone_;
    #pragma db not_null column("work_experience")
    int experience_ = 0;
};