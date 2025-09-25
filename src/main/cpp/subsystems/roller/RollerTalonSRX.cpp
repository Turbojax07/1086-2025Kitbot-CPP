#include "subsystems/roller/RollerTalonSRX.h"

#include <frc/RobotController.h>
#include <frc/smartdashboard/SmartDashboard.h>

RollerTalonSRX::RollerTalonSRX() {
    roller = new TalonSRX(0);
    roller->SetNeutralMode(ctre::phoenix::motorcontrol::NeutralMode::Brake);
}

void RollerTalonSRX::Periodic() {
    // Logging stuff
    frc::SmartDashboard::PutNumber("/Roller/Voltage", GetVoltage().value());
    frc::SmartDashboard::PutNumber("/Roller/Percent", GetPercent());
    frc::SmartDashboard::PutNumber("/Roller/Temperature", GetTemperature().value());
    frc::SmartDashboard::PutNumber("/Roller/Current", GetCurrent().value());
}

void RollerTalonSRX::SetVoltage(units::volt_t voltage) {
    frc::SmartDashboard::PutNumber("/Roller/InputVoltage", voltage.value());

    roller->Set(ctre::phoenix::motorcontrol::ControlMode::PercentOutput, voltage.value() / frc::RobotController::GetInputVoltage());
}

void RollerTalonSRX::SetPercent(double percent) {
    frc::SmartDashboard::PutNumber("/Roller/InputPercent", percent);

    roller->Set(ctre::phoenix::motorcontrol::ControlMode::PercentOutput, percent);
}

units::volt_t RollerTalonSRX::GetVoltage() {
    return units::volt_t(roller->GetMotorOutputVoltage());
}

double RollerTalonSRX::GetPercent() {
    return roller->GetMotorOutputPercent();
}

units::temperature::celsius_t RollerTalonSRX::GetTemperature() {
    return units::temperature::celsius_t(roller->GetTemperature());
}

units::current::ampere_t RollerTalonSRX::GetCurrent() {
    return units::current::ampere_t(roller->GetStatorCurrent());
}

void RollerTalonSRX::Stop() {
    SetPercent(0);
}