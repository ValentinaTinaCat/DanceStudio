#include "service.h"
// ------пример----
// #include "employee-odb.hxx"
// #include "asset-odb.hxx"
// #include "assignment-odb.hxx"
// #include <odb/transaction.hxx>
// #include <odb/query.hxx>
// #include <ctime>

// using QEmp = odb::query<Employee>;
// using QAst = odb::query<Asset>;
// using QAsg = odb::query<Assignment>;

// namespace {
//     void EmailUn(odb::database& db, const std::string& email) {
//         if (!db.query<Employee>(QEmp::email == email).empty())
//             throw DomainError("Фотограф с email " + email + " уже существует");
//     }
//     void AssetUn(odb::database& db, const std::string& inv) {
//         if (!db.query<Asset>(QAst::inventoryNumber == inv).empty())
//             throw DomainError("Инвентарный номер " + inv + " уже существует");
//     }
//     void EmployeeAssets(odb::database& db, long employeeId) {
//         if (!db.query<Assignment>(QAsg::employeeId == employeeId && QAsg::returnedAt.is_null()).empty())
//             throw DomainError("У фотографа на руках техника — сначала примите возврат");
//     }
// }

// std::vector<Employee> Service::employees() {
//     odb::transaction t(db_.begin());
//     std::vector<Employee> out;
//     odb::result<Employee> r = db_.query<Employee>();
//     for (auto it = r.begin(); it != r.end(); ++it)
//         out.push_back(*it);
//     t.commit();
//     return out;
// }

//  добавление фотографа с проверкой уникальности email.
// void Service::addEmployee(const std::string& name, const std::string& email) {
//     odb::transaction t(db_.begin());
//     EmailUn(db_, email);
//     Employee e;
//     e.setFullName(name);
//     e.setEmail(email);
//     e.setActive(true);
//     db_.persist(e);
//     t.commit();
// }
