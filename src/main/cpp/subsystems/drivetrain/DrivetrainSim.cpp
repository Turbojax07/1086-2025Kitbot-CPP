#include "subsystems/drivetrain/DrivetrainSim.h"

#include <frc/RobotController.h>
#include <frc/system/plant/LinearSystemId.h>
#include <units/angular_velocity.h>
#include <units/moment_of_inertia.h>

DrivetrainSim::DrivetrainSim() {
    frc::LinearSystem system = frc::LinearSystemId::DCMotorSystem(frc::DCMotor::NEO(2), 0.01_kg_sq_m, 1);
    leftSimMotor = new frc::sim::DCMotorSim(system, frc::DCMotor::NEO(2));
    rightSimMotor = new frc::sim::DCMotorSim(system, frc::DCMotor::NEO(2));
}

void DrivetrainSim::Periodic() {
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

void DrivetrainSim::SetLeftVoltage(units::volt_t voltage) {
    frc::SmartDashboard::PutNumber("/Drivetrain/LeftMotor/InputVoltage", voltage.value());

    if (voltage == 0_V) {
        leftSimMotor->SetAngularVelocity(0_rad_per_s);
    }

    leftSimMotor->SetInputVoltage(voltage);
}

void DrivetrainSim::SetRightVoltage(units::volt_t voltage) {
    frc::SmartDashboard::PutNumber("/Drivetrain/RightMotor/InputVoltage", voltage.value());

    if (voltage == 0_V) {
        rightSimMotor->SetAngularVelocity(0_rad_per_s);
    }

    rightSimMotor->SetInputVoltage(voltage);
}

void DrivetrainSim::SetLeftPercent(double percent) {
    frc::SmartDashboard::PutNumber("/Drivetrain/LeftMotor/InputPercent", percent);

    if (percent == 0) {
        leftSimMotor->SetAngularVelocity(0_rad_per_s);
    }

    leftSimMotor->SetInputVoltage(units::volt_t(percent) * frc::RobotController::GetInputVoltage());
}

void DrivetrainSim::SetRightPercent(double percent) {
    frc::SmartDashboard::PutNumber("/Drivetrain/RightMotor/InputPercent", percent);

    if (percent == 0) {
        rightSimMotor->SetAngularVelocity(0_rad_per_s);
    }

    rightSimMotor->SetInputVoltage(units::volt_t(percent) * frc::RobotController::GetInputVoltage());
}

units::volt_t DrivetrainSim::GetLeftVoltage() {
    return leftSimMotor->GetInputVoltage();
}

units::volt_t DrivetrainSim::GetRightVoltage() {
    return rightSimMotor->GetInputVoltage();
}

double DrivetrainSim::GetLeftPercent() {
    return leftSimMotor->GetInputVoltage().value() / frc::RobotController::GetInputVoltage();
}

double DrivetrainSim::GetRightPercent() {
    return rightSimMotor->GetInputVoltage().value() / frc::RobotController::GetInputVoltage();
}

units::temperature::celsius_t DrivetrainSim::GetLeftTemperature() {
    return 0_degC;
}

units::temperature::celsius_t DrivetrainSim::GetRightTemperature() {
    return 0_degC;
}

units::current::ampere_t DrivetrainSim::GetLeftCurrent() {
    return leftSimMotor->GetCurrentDraw();
}

units::current::ampere_t DrivetrainSim::GetRightCurrent() {
    return rightSimMotor->GetCurrentDraw();
}