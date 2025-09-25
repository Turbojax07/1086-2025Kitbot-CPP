#pragma once

#include "Roller.h"
#include <frc/simulation/DCMotorSim.h>

class RollerSim : public Roller {
private:
    frc::sim::DCMotorSim *roller;

public:
    RollerSim();

    void Periodic() override;

    void SetVoltage(units::volt_t voltage) override;

    void SetPercent(double percent) override;

    units::volt_t GetVoltage() override;

    double GetPercent() override;

    units::temperature::celsius_t GetTemperature() override;

    units::current::ampere_t GetCurrent() override;

    void Stop() override;
};