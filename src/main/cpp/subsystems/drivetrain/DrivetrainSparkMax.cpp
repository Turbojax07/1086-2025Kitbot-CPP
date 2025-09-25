#include "subsystems/drivetrain/DrivetrainSparkMax.h"

DrivetrainSparkMax::DrivetrainSparkMax() {
    // Instantiating the motors
    flMotor = new rev::spark::SparkMax(0, rev::spark::SparkLowLevel::MotorType::kBrushless);
    frMotor = new rev::spark::SparkMax(0, rev::spark::SparkLowLevel::MotorType::kBrushless);
    blMotor = new rev::spark::SparkMax(0, rev::spark::SparkLowLevel::MotorType::kBrushless);
    brMotor = new rev::spark::SparkMax(0, rev::spark::SparkLowLevel::MotorType::kBrushless);

    // Configuring the left motors
    rev::spark::SparkBaseConfig leftConfig{};
    leftConfig.SetIdleMode(rev::spark::SparkBaseConfig::IdleMode::kBrake);

    flMotor->Configure(leftConfig, rev::spark::SparkBase::ResetMode::kResetSafeParameters, rev::spark::SparkBase::PersistMode::kPersistParameters);

    leftConfig.Follow(*flMotor);

    blMotor->Configure(leftConfig, rev::spark::SparkBase::ResetMode::kResetSafeParameters, rev::spark::SparkBase::PersistMode::kPersistParameters);

    // Configuring the right motors
    rev::spark::SparkBaseConfig rightConfig{};
    rightConfig.SetIdleMode(rev::spark::SparkBaseConfig::IdleMode::kBrake);

    frMotor->Configure(rightConfig, rev::spark::SparkBase::ResetMode::kResetSafeParameters, rev::spark::SparkBase::PersistMode::kPersistParameters);

    rightConfig.Follow(*frMotor);

    brMotor->Configure(rightConfig, rev::spark::SparkBase::ResetMode::kResetSafeParameters, rev::spark::SparkBase::PersistMode::kPersistParameters);
}

void DrivetrainSparkMax::Periodic() {
    // Logging stuff
    frc::SmartDashboard::PutNumber("/Drivetrain/LeftMotor/Voltage", GetLeftVoltage().value());
    frc::SmartDashboard::PutNumber("/Drivetrain/LeftMotor/Percent", GetLeftPercent());
    frc::SmartDashboard::PutNumber("/Drivetrain/LeftMotor/Temperature", GetLeftTemperature().value());
    frc::SmartDashboard::PutNumber("/Drivetrain/LeftMotor/Current", GetLeftCurrent().value());

    frc::SmartDashboard::PutNumber("/Drivetrain/RightMotor/Voltage", GetRightVoltage().value());
    frc::SmartDashboard::PutNumber("/Drivetrain/RightMotor/Percent", GetRightPercent());
    frc::SmartDashboard::PutNumber("/Drivetrain/RightMotor/Temperature", GetRightTemperature().value());
    frc::SmartDashboard::PutNumber("/Drivetrain/RightMotor/Current", GetRightCurrent().value());
}

void DrivetrainSparkMax::SetLeftVoltage(units::volt_t voltage) {
    frc::SmartDashboard::PutNumber("/Drivetrain/LeftMotor/InputVoltage", voltage.value());

    flMotor->SetVoltage(voltage);
}

void DrivetrainSparkMax::SetRightVoltage(units::volt_t voltage) {
    frc::SmartDashboard::PutNumber("/Drivetrain/RightMotor/InputVoltage", voltage.value());

    frMotor->SetVoltage(voltage);
}

void DrivetrainSparkMax::SetLeftPercent(double percent) {
    frc::SmartDashboard::PutNumber("/Drivetrain/LeftMotor/InputPercent", percent);

    flMotor->Set(percent);
}

void DrivetrainSparkMax::SetRightPercent(double percent) {
    frc::SmartDashboard::PutNumber("/Drivetrain/RightMotor/InputPercent", percent);

    frMotor->Set(percent);
}

units::volt_t DrivetrainSparkMax::GetLeftVoltage() {
    return units::volt_t(flMotor->GetBusVoltage() * flMotor->GetAppliedOutput());
}

units::volt_t DrivetrainSparkMax::GetRightVoltage() {
    return units::volt_t(frMotor->GetBusVoltage() * frMotor->GetAppliedOutput());
}

double DrivetrainSparkMax::GetLeftPercent() {
    return flMotor->GetAppliedOutput();
}

double DrivetrainSparkMax::GetRightPercent() {
    return frMotor->GetAppliedOutput();
}

units::temperature::celsius_t DrivetrainSparkMax::GetLeftTemperature() {
    return units::temperature::celsius_t(flMotor->GetMotorTemperature());
}

units::temperature::celsius_t DrivetrainSparkMax::GetRightTemperature() {
    return units::temperature::celsius_t(frMotor->GetMotorTemperature());
}

units::current::ampere_t DrivetrainSparkMax::GetLeftCurrent() {
    return units::current::ampere_t(flMotor->GetOutputCurrent());
}

units::current::ampere_t DrivetrainSparkMax::GetRightCurrent() {
    return units::current::ampere_t(frMotor->GetOutputCurrent());
}