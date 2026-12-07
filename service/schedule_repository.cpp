#pragma once
#include <vector>
#include <memory>
#include <iostream>
#include <ctime>

#include "schedule.hxx"
#include "schedule-odb.hxx"

#include <odb/database.hxx>
#include <odb/transaction.hxx>
#include <odb/query.hxx>

class ScheduleRepository {
public:
    explicit ScheduleRepository(odb::database& db) : db_(db) {}

    long addSchedule(long trainerId, long styleId, int duration, std::time_t startTime) {
        Schedule s;
        s.setTrainerId(trainerId);
        s.setStyleId(styleId);
        s.setDuration(duration);
        s.setStartTime(startTime);

        odb::transaction t(db_.begin());
        long id = db_.persist(s);
        t.commit();
        return id;
    }

    std::unique_ptr<Schedule> getScheduleById(long id) {
        try {
            odb::transaction t(db_.begin());
            std::unique_ptr<Schedule> s(db_.load<Schedule>(id));
            t.commit();
            return s;
        } catch (const odb::object_not_persistent&) { return nullptr; }
    }

    std::vector<Schedule> getAllSchedules() {
        odb::transaction t(db_.begin());
        typedef odb::query<Schedule> query;
        auto result = db_.query<Schedule>(query(true));
        std::vector<Schedule> list;
        for (const auto& s : result) list.push_back(s);
        t.commit();
        return list;
    }

    bool updateSchedule(long id, int newDuration, std::time_t newStartTime) {
        try {
            odb::transaction t(db_.begin());
            std::unique_ptr<Schedule> s(db_.load<Schedule>(id));
            s->setDuration(newDuration);
            s->setStartTime(newStartTime);
            db_.update(*s);
            t.commit();
            return true;
        } catch (const odb::exception&) { return false; }
    }

    // 5. УДАЛЕНИЕ
    bool deleteSchedule(long id) {
        try {
            odb::transaction t(db_.begin());
            db_.erase<Schedule>(id);
            t.commit();
            return true;
        } catch (const odb::exception&) { return false; }
    }

private:
    odb::database& db_;
};