#pragma once

#include <frc2/command/SubsystemBase.h>
#include <units/current.h>
#include <units/temperature.h>
#include <units/voltage.h>

class Roller : public frc2::SubsystemBase {
public:
    virtual ~Roller() = default;

    virtual void SetVoltage(units::volt_t voltage) = 0;

    virtual void SetPercent(double percent) = 0;

    virtual units::volt_t GetVoltage() = 0;

    virtual double GetPercent() = 0;

    virtual units::temperature::celsius_t GetTemperature() = 0;

    virtual units::current::ampere_t GetCurrent() = 0;

    virtual void Stop() = 0;

    frc2::CommandPtr RunRoller(std::function<double()> speedSupplier);

    frc2::CommandPtr RunRoller(double speed);

    frc2::CommandPtr RunRoller(double speed, double seconds);
};