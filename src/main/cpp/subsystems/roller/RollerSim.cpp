#include "subsystems/roller/RollerSim.h"

#include <frc/RobotController.h>
#include <frc/smartdashboard/SmartDashboard.h>
#include <frc/system/plant/LinearSystemId.h>
#include <units/angular_velocity.h>
#include <units/moment_of_inertia.h>

RollerSim::RollerSim() {
    roller = new frc::sim::DCMotorSim(frc::LinearSystemId::DCMotorSystem(frc::DCMotor::NEO(1), 0.01_kg_sq_m, 1), frc::DCMotor::NEO(1));
}

void RollerSim::Periodic() {
    // Logging stuff
    frc::SmartDashboard::PutNumber("/Roller/Voltage", GetVoltage().value());
    frc::SmartDashboard::PutNumber("/Roller/Percent", GetPercent());
    frc::SmartDashboard::PutNumber("/Roller/Temperature", GetTemperature().value());
    frc::SmartDashboard::PutNumber("/Roller/Current", GetCurrent().value());
}

void RollerSim::SetVoltage(units::volt_t voltage) {
    frc::SmartDashboard::PutNumber("/Roller/InputVoltage", voltage.value());

    if (voltage == 0_V) {
        roller->SetAngularVelocity(0_rad_per_s);
    }

    roller->SetInputVoltage(voltage);
}

void RollerSim::SetPercent(double percent) {
    frc::SmartDashboard::PutNumber("/Roller/InputPercent", percent);

    if (percent == 0) {
        roller->SetAngularVelocity(0_rad_per_s);
    }

    roller->SetInputVoltage(units::volt_t(percent) * frc::RobotController::GetInputVoltage());
}

units::volt_t RollerSim::GetVoltage() {
    return roller->GetInputVoltage();
}

double RollerSim::GetPercent() {
    return roller->GetInputVoltage().value() / frc::RobotController::GetInputVoltage();
}

units::temperature::celsius_t RollerSim::GetTemperature() {
    return 0_degC;
}

units::current::ampere_t RollerSim::GetCurrent() {
    return roller->GetCurrentDraw();
}

void RollerSim::Stop() {
    SetPercent(0);
}