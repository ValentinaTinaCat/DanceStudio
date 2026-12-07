#pragma once
#include <odb/core.hxx>

// Составной первичный ключ (trainer_id, style_id)
#pragma db object table("ds_STP_schema.trainer_styles")
class TrainerStyle {
public:
    long trainerId() const { return trainerId_; }
    long styleId() const { return styleId_; }
    int experience() const { return experience_; }

    void setTrainerId(long v) { trainerId_ = v; }
    void setStyleId(long v) { styleId_ = v; }
    void setExperience(int v) { experience_ = v; }

private:
    friend class odb::access;

    #pragma db id column("trainer_id")
    long trainerId_ = 0;
    #pragma db id column("style_id")
    long styleId_ = 0;
    #pragma db not_null column("style_experience")
    int experience_ = 0;
};