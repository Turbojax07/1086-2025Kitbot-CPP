#pragma once

#include "Roller.h"
#include <ctre/Phoenix.h>

class RollerTalonSRX : public Roller {
private:
    TalonSRX *roller;

public:
    RollerTalonSRX();

    void Periodic() override;

    void SetVoltage(units::volt_t voltage) override;

    void SetPercent(double percent) override;

    units::volt_t GetVoltage() override;

    double GetPercent() override;

    units::temperature::celsius_t GetTemperature() override;

    units::current::ampere_t GetCurrent() override;

    void Stop() override;
};