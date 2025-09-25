#pragma once

#include "Roller.h"
#include <ctre/phoenix6/TalonFX.hpp>

class RollerTalonFX : public Roller {
private:
    ctre::phoenix6::hardware::TalonFX *roller;

public:
    RollerTalonFX();

    void Periodic() override;

    void SetVoltage(units::volt_t voltage) override;

    void SetPercent(double percent) override;

    units::volt_t GetVoltage() override;

    double GetPercent() override;

    units::temperature::celsius_t GetTemperature() override;

    units::current::ampere_t GetCurrent() override;

    void Stop() override;
};