#pragma once
#include <memory>
#include <vector>
#include <iostream>
#include <boost/date_time/gregorian/gregorian.hpp>

#include "Trainer.hxx"
#include "Trainer-odb.hxx"

#include <odb/database.hxx>
#include <odb/transaction.hxx>
#include <odb/query.hxx>

class TrainerRepository {
public:
    explicit TrainerRepository(odb::database& db) : db_(db) {}

    long addTrainer(const std::string& name, const std::string& phone, 
                    const boost::gregorian::date& birthdate, int experience) {
        Trainer t;
        t.setName(name);
        t.setPhone(phone);
        t.setBirthdate(birthdate);
        t.setExperience(experience);

        try {
            odb::transaction t(db_.begin());
            long id = db_.persist(t);
            t.commit();
            return id;
        } catch (const odb::exception& e) {
            std::cerr << "Ошибка при добавлении тренера: " << e.what() << std::endl;
            throw;
        }
    }


    std::unique_ptr<Trainer> getTrainerById(long id) {
        try {
            odb::transaction t(db_.begin());
            std::unique_ptr<Trainer> trainer(db_.load<Trainer>(id));
            t.commit();
            return trainer;
        } catch (const odb::object_not_persistent&) {
            return nullptr;
        }
    }


    std::vector<Trainer> getAllTrainers() {
        odb::transaction t(db_.begin());
        typedef odb::query<Trainer> query;
        auto result = db_.query<Trainer>(query(true));
        std::vector<Trainer> trainers;
        for (const auto& tr : result) trainers.push_back(tr);
        t.commit();
        return trainers;
    }

    bool updateTrainer(long id, const std::string& name, const std::string& phone, int experience) {
        try {
            odb::transaction t(db_.begin());
            std::unique_ptr<Trainer> tr(db_.load<Trainer>(id));
            tr->setName(name);
            tr->setPhone(phone);
            tr->setExperience(experience);
            db_.update(*tr);
            t.commit();
            return true;
        } catch (const odb::exception&) { return false; }
    }

    bool deleteTrainer(long id) {
        try {
            odb::transaction t(db_.begin());
            db_.erase<Trainer>(id);
            t.commit();
            return true;
        } catch (const odb::exception&) { return false; }
    }

private:
    odb::database& db_;
};