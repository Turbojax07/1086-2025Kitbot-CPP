#pragma once

#include "Drivetrain.h"
#include <ctre/phoenix6/TalonFX.hpp>

class DrivetrainTalonFX : public Drivetrain {
private:
    ctre::phoenix6::hardware::TalonFX *flMotor;
    ctre::phoenix6::hardware::TalonFX *frMotor;
    ctre::phoenix6::hardware::TalonFX *blMotor;
    ctre::phoenix6::hardware::TalonFX *brMotor;

public:
    DrivetrainTalonFX();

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