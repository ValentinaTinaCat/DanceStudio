#pragma once
#include <vector>
#include <iostream>

#include "trainerstyles.hxx"
#include "trainerstyles-odb.hxx"

#include <odb/database.hxx>
#include <odb/transaction.hxx>
#include <odb/query.hxx>

class TrainerStyleRepository {
public:
    explicit TrainerStyleRepository(odb::database& db) : db_(db) {}

    void addTrainerStyle(long trainerId, long styleId, int experience) {
        TrainerStyle ts;
        ts.setTrainerId(trainerId);
        ts.setStyleId(styleId);
        ts.setExperience(experience);

        odb::transaction t(db_.begin());
        db_.persist(ts);
        t.commit();
    }

    // 2. все стили всех тренеров
    std::vector<TrainerStyle> getAllTrainerStyles() {
        odb::transaction t(db_.begin());
        typedef odb::query<TrainerStyle> query;
        auto result = db_.query<TrainerStyle>(query(true));
        std::vector<TrainerStyle> list;
        for (const auto& ts : result) list.push_back(ts);
        t.commit();
        return list;
    }


    bool deleteTrainerStyle(long trainerId, long styleId) {
        try {
            odb::transaction t(db_.begin());
            // Используем query, так как load требует один ID
            typedef odb::query<TrainerStyle> query;
            db_.erase_query<TrainerStyle>(query::trainerId == trainerId && query::styleId == styleId);
            t.commit();
            return true;
        } catch (const odb::exception&) { return false; }
    }

private:
    odb::database& db_;
};