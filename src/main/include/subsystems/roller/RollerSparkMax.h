#pragma once

#include "Roller.h"
#include <rev/SparkMax.h>

class RollerSparkMax : public Roller {
private:
    rev::spark::SparkMax *roller;

public:
    RollerSparkMax();

    void Periodic() override;

    void SetVoltage(units::volt_t voltage) override;

    void SetPercent(double percent) override;

    units::volt_t GetVoltage() override;

    double GetPercent() override;

    units::temperature::celsius_t GetTemperature() override;

    units::current::ampere_t GetCurrent() override;

    void Stop() override;
};