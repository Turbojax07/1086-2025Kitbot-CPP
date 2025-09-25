#include "subsystems/roller/RollerSparkMax.h"

#include <frc/smartdashboard/SmartDashboard.h>

RollerSparkMax::RollerSparkMax() {
    roller = new rev::spark::SparkMax(0, rev::spark::SparkLowLevel::MotorType::kBrushless);

    auto rollerConfig = new rev::spark::SparkBaseConfig();
    rollerConfig->SetIdleMode(rev::spark::SparkBaseConfig::IdleMode::kBrake);

    roller->Configure(*rollerConfig, rev::spark::SparkBase::ResetMode::kResetSafeParameters, rev::spark::SparkBase::PersistMode::kPersistParameters);
}

void RollerSparkMax::Periodic() {
    // Logging stuff
    frc::SmartDashboard::PutNumber("/Roller/Voltage", GetVoltage().value());
    frc::SmartDashboard::PutNumber("/Roller/Percent", GetPercent());
    frc::SmartDashboard::PutNumber("/Roller/Temperature", GetTemperature().value());
    frc::SmartDashboard::PutNumber("/Roller/Current", GetCurrent().value());
}

void RollerSparkMax::SetVoltage(units::volt_t voltage) {
    frc::SmartDashboard::PutNumber("/Roller/InputVoltage", voltage.value());

    roller->SetVoltage(voltage);
}

void RollerSparkMax::SetPercent(double percent) {
    frc::SmartDashboard::PutNumber("/Roller/InputPercent", percent);

    roller->Set(percent);
}

units::volt_t RollerSparkMax::GetVoltage() {
    return units::volt_t(roller->GetAppliedOutput() * roller->GetBusVoltage());
}

double RollerSparkMax::GetPercent() {
    return roller->GetAppliedOutput();
}

units::temperature::celsius_t RollerSparkMax::GetTemperature() {
    return units::temperature::celsius_t(roller->GetMotorTemperature());
}

units::current::ampere_t RollerSparkMax::GetCurrent() {
    return units::current::ampere_t(roller->GetOutputCurrent());
}

void RollerSparkMax::Stop() {
    SetPercent(0);
}