#pragma once

#include <units/current.h>
#include <units/temperature.h>
#include <units/voltage.h>
#include <frc/smartdashboard/SmartDashboard.h>
#include <frc2/command/SubsystemBase.h>
#include <frc2/command/Commands.h>

class Drivetrain : public frc2::SubsystemBase {
public:
    virtual ~Drivetrain() = default;

    virtual void SetLeftVoltage(units::volt_t voltage) = 0;
    virtual void SetRightVoltage(units::volt_t voltage) = 0;

    virtual void SetLeftPercent(double percent) = 0;
    virtual void SetRightPercent(double percent) = 0;

    virtual units::volt_t GetLeftVoltage() = 0;
    virtual units::volt_t GetRightVoltage() = 0;

    virtual double GetLeftPercent() = 0;
    virtual double GetRightPercent() = 0;

    virtual units::temperature::celsius_t GetLeftTemperature() = 0;
    virtual units::temperature::celsius_t GetRightTemperature() = 0;

    virtual units::current::ampere_t GetLeftCurrent() = 0;
    virtual units::current::ampere_t GetRightCurrent() = 0;

    // Defining commands
    frc2::CommandPtr ArcadeDrive(std::function<double()> driveSpeedSupplier, std::function<double()> turnSpeedSupplier);
    frc2::CommandPtr ArcadeDrive(double driveSpeed, double turnSpeed);
    frc2::CommandPtr ArcadeDrive(double driveSpeed, double turnSpeed, double seconds);
    
    frc2::CommandPtr TankDrive(std::function<double()> leftSpeedSupplier, std::function<double()> rightSpeedSupplier);
    frc2::CommandPtr TankDrive(double leftSpeed, double rightSpeed);
    frc2::CommandPtr TankDrive(double leftSpeed, double rightSpeed, double seconds);
};