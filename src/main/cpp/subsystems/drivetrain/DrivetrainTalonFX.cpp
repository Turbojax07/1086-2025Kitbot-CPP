#include "subsystems/drivetrain/DrivetrainTalonFX.h"

DrivetrainTalonFX::DrivetrainTalonFX() {
    // Instantiating the motors
    flMotor = new ctre::phoenix6::hardware::TalonFX(0);
    frMotor = new ctre::phoenix6::hardware::TalonFX(0);
    blMotor = new ctre::phoenix6::hardware::TalonFX(0);
    brMotor = new ctre::phoenix6::hardware::TalonFX(0);

    // Configuring the left motors
    ctre::phoenix6::configs::TalonFXConfiguration leftConfig{};
    leftConfig.MotorOutput.NeutralMode = ctre::phoenix6::signals::NeutralModeValue::Brake;

    flMotor->GetConfigurator().Apply(leftConfig);
    blMotor->GetConfigurator().Apply(leftConfig);

    // Configuring the right motors
    ctre::phoenix6::configs::TalonFXConfiguration rightConfig{};
    rightConfig.MotorOutput.NeutralMode = ctre::phoenix6::signals::NeutralModeValue::Brake;

    frMotor->GetConfigurator().Apply(rightConfig);
    brMotor->GetConfigurator().Apply(rightConfig);

    // Forcing the back motors to follow the front motors
    blMotor->SetControl(ctre::phoenix6::controls::Follower(0, false));
    brMotor->SetControl(ctre::phoenix6::controls::Follower(0, false));
}

void DrivetrainTalonFX::Periodic() {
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

void DrivetrainTalonFX::SetLeftVoltage(units::volt_t voltage) {
    frc::SmartDashboard::PutNumber("/Drivetrain/LeftMotor/InputVoltage", voltage.value());

    flMotor->SetVoltage(voltage);
}

void DrivetrainTalonFX::SetRightVoltage(units::volt_t voltage) {
    frc::SmartDashboard::PutNumber("/Drivetrain/RightMotor/InputVoltage", voltage.value());

    frMotor->SetVoltage(voltage);
}

void DrivetrainTalonFX::SetLeftPercent(double percent) {
    frc::SmartDashboard::PutNumber("/Drivetrain/LeftMotor/InputPercent", percent);

    flMotor->Set(percent);
}

void DrivetrainTalonFX::SetRightPercent(double percent) {
    frc::SmartDashboard::PutNumber("/Drivetrain/RightMotor/InputPercent", percent);

    frMotor->Set(percent);
}

units::volt_t DrivetrainTalonFX::GetLeftVoltage() {
    return flMotor->GetMotorVoltage().GetValue();
}

units::volt_t DrivetrainTalonFX::GetRightVoltage() {
    return frMotor->GetMotorVoltage().GetValue();
}

double DrivetrainTalonFX::GetLeftPercent() {
    return flMotor->Get();
}

double DrivetrainTalonFX::GetRightPercent() {
    return frMotor->Get();
}

units::temperature::celsius_t DrivetrainTalonFX::GetLeftTemperature() {
    return flMotor->GetDeviceTemp().GetValue();
}

units::temperature::celsius_t DrivetrainTalonFX::GetRightTemperature() {
    return frMotor->GetDeviceTemp().GetValue();
}

units::current::ampere_t DrivetrainTalonFX::GetLeftCurrent() {
    return flMotor->GetStatorCurrent().GetValue();
}

units::current::ampere_t DrivetrainTalonFX::GetRightCurrent() {
    return frMotor->GetStatorCurrent().GetValue();
}