#pragma once
#include <string>
#include <odb/core.hxx>
#include <odb/nullable.hxx>

#pragma db object table("dance_style")
class DanceStyle {
public:
    DanceStyle() {}

    // Геттеры
    long getId() const { return id_; }
    const std::string& getName() const { return name_; }
    const odb::nullable<std::string>& getCategory() const { return category_; }
    bool getIsPair() const { return is_pair_; }

    // Сеттеры
    void setId(long id) { id_ = id; }
    void setName(const std::string& name) { name_ = name; }
    void setCategory(const std::string& category) { category_ = category; }
    void setIsPair(bool is_pair) { is_pair_ = is_pair; }

private:
    friend class odb::access;

    #pragma db id auto column("style_id")
    long id_ = 0;

    #pragma db column("style_name") type("VARCHAR(100)") unique not_null
    std::string name_;

    // category может быть NULL в БД, поэтому используем odb::nullable
    #pragma db column("category") type("VARCHAR(100)") null
    odb::nullable<std::string> category_;

    #pragma db column("is_pair") not_null default(false)
    bool is_pair_ = false;
};