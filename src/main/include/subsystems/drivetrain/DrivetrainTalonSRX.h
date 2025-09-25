#pragma once

#include "Drivetrain.h"
#include <ctre/Phoenix.h>

class DrivetrainTalonSRX : public Drivetrain {
private:
    TalonSRX *flMotor;
    TalonSRX *frMotor;
    TalonSRX *blMotor;
    TalonSRX *brMotor;

public:
    DrivetrainTalonSRX();

    void Periodic() override;

    void SetLeftVoltage(units::volt_t voltage) override;
    void SetRightVoltage(units::volt_t voltage) override;

    void SetLeftPercent(double percent) override;
    void SetRightPercent(double percent) override;

    units::volt_t GetLeftVoltage() override;
    units::volt_t GetRightVoltage() override;

    double GetLeftPercent() override;
    double GetRightPercent() override;

    units::temperature::celsius_t GetLeftTemperature() override;
    units::temperature::celsius_t GetRightTemperature() override;

    units::current::ampere_t GetLeftCurrent() override;
    units::current::ampere_t GetRightCurrent() override;
};