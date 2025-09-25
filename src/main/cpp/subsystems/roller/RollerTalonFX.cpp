#include "subsystems/roller/RollerTalonFX.h"

#include <frc/smartdashboard/SmartDashboard.h>

RollerTalonFX::RollerTalonFX() {
    roller = new ctre::phoenix6::hardware::TalonFX(0);

    auto config = ctre::phoenix6::configs::TalonFXConfiguration();
    config.MotorOutput.NeutralMode = ctre::phoenix6::signals::NeutralModeValue::Brake;
}

void RollerTalonFX::Periodic() {
    // Logging stuff
    frc::SmartDashboard::PutNumber("/Roller/Voltage", GetVoltage().value());
    frc::SmartDashboard::PutNumber("/Roller/Percent", GetPercent());
    frc::SmartDashboard::PutNumber("/Roller/Temperature", GetTemperature().value());
    frc::SmartDashboard::PutNumber("/Roller/Current", GetCurrent().value());
}

void RollerTalonFX::SetVoltage(units::volt_t voltage) {
    frc::SmartDashboard::PutNumber("/Roller/InputVoltage", voltage.value());

    roller->SetVoltage(voltage);
}

void RollerTalonFX::SetPercent(double percent) {
    frc::SmartDashboard::PutNumber("/Roller/InputPercent", percent);

    roller->Set(percent);
}

units::volt_t RollerTalonFX::GetVoltage() {
    return roller->GetMotorVoltage().GetValue();
}

double RollerTalonFX::GetPercent() {
    return roller->Get();
}

units::temperature::celsius_t RollerTalonFX::GetTemperature() {
    return roller->GetDeviceTemp().GetValue();
}

units::current::ampere_t RollerTalonFX::GetCurrent() {
    return roller->GetStatorCurrent().GetValue();
}

void RollerTalonFX::Stop() {
    SetPercent(0);
}