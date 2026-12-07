#pragma once
#include <string>
#include <ctime>
#include <odb/core.hxx>

#pragma db object table("ds_STP_schema.schedule")
class Schedule {
public:
    long id() const { return id_; }
    long trainerId() const { return trainerId_; }
    long styleId() const { return styleId_; }
    int duration() const { return duration_; }
    std::time_t startTime() const { return startTime_; }

    void setTrainerId(long v) { trainerId_ = v; }
    void setStyleId(long v) { styleId_ = v; }
    void setDuration(int v) { duration_ = v; }
    void setStartTime(std::time_t v) { startTime_ = v; }

private:
    friend class odb::access;

    #pragma db id auto column("schedule_id")
    long id_ = 0;
    #pragma db not_null column("trainer_id")
    long trainerId_ = 0;
    #pragma db not_null column("style_id")
    long styleId_ = 0;
    #pragma db not_null column("duration")
    int duration_ = 0;
    #pragma db not_null column("start_time")
    std::time_t startTime_ = 0;
};