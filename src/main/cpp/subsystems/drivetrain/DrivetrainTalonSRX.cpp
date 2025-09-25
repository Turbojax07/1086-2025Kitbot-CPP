#include "subsystems/drivetrain/DrivetrainTalonSRX.h"

#include <frc/RobotController.h>

DrivetrainTalonSRX::DrivetrainTalonSRX() {
    // Instantiating the motors
    flMotor = new TalonSRX(0);
    frMotor = new TalonSRX(0);
    blMotor = new TalonSRX(0);
    brMotor = new TalonSRX(0);

    // Configuring the motors
    flMotor->SetNeutralMode(ctre::phoenix::motorcontrol::Brake);
    frMotor->SetNeutralMode(ctre::phoenix::motorcontrol::Brake);
    blMotor->SetNeutralMode(ctre::phoenix::motorcontrol::Brake);
    brMotor->SetNeutralMode(ctre::phoenix::motorcontrol::Brake);

    blMotor->Follow(*flMotor);
    brMotor->Follow(*frMotor);
}

void DrivetrainTalonSRX::Periodic() {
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

void DrivetrainTalonSRX::SetLeftVoltage(units::volt_t voltage) {
    frc::SmartDashboard::PutNumber("/Drivetrain/LeftMotor/InputVoltage", voltage.value());

    flMotor->Set(ControlMode::PercentOutput, voltage.value() / frc::RobotController::GetInputVoltage());
}

void DrivetrainTalonSRX::SetRightVoltage(units::volt_t voltage) {
    frc::SmartDashboard::PutNumber("/Drivetrain/RightMotor/InputVoltage", voltage.value());

    frMotor->Set(ControlMode::PercentOutput, voltage.value() / frc::RobotController::GetInputVoltage());
}

void DrivetrainTalonSRX::SetLeftPercent(double percent) {
    frc::SmartDashboard::PutNumber("/Drivetrain/LeftMotor/InputPercent", percent);

    flMotor->Set(ControlMode::PercentOutput, percent);
}

void DrivetrainTalonSRX::SetRightPercent(double percent) {
    frc::SmartDashboard::PutNumber("/Drivetrain/RightMotor/InputPercent", percent);

    frMotor->Set(ControlMode::PercentOutput, percent);
}

units::volt_t DrivetrainTalonSRX::GetLeftVoltage() {
    return units::volt_t(flMotor->GetMotorOutputVoltage());
}

units::volt_t DrivetrainTalonSRX::GetRightVoltage() {
    return units::volt_t(frMotor->GetMotorOutputVoltage());
}

double DrivetrainTalonSRX::GetLeftPercent() {
    return flMotor->GetMotorOutputPercent();
}

double DrivetrainTalonSRX::GetRightPercent() {
    return frMotor->GetMotorOutputPercent();
}

units::temperature::celsius_t DrivetrainTalonSRX::GetLeftTemperature() {
    return units::temperature::celsius_t(flMotor->GetTemperature());
}

units::temperature::celsius_t DrivetrainTalonSRX::GetRightTemperature() {
    return units::temperature::celsius_t(frMotor->GetTemperature());
}

units::current::ampere_t DrivetrainTalonSRX::GetLeftCurrent() {
    return units::current::ampere_t(flMotor->GetStatorCurrent());
}

units::current::ampere_t DrivetrainTalonSRX::GetRightCurrent() {
    return units::current::ampere_t(frMotor->GetStatorCurrent());
}