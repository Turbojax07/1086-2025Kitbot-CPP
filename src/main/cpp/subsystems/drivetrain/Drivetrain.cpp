#include "subsystems/drivetrain/Drivetrain.h"

#include <functional>
#include <frc/MathUtil.h>
#include <frc2/command/Commands.h>
#include <frc2/command/WaitCommand.h>
#include <units/time.h>
#include <iostream>

frc2::CommandPtr Drivetrain::ArcadeDrive(std::function<double()> driveSpeedSupplier, std::function<double()> turnSpeedSupplier) {
    return frc2::cmd::RunEnd(
        [this, driveSpeedSupplier, turnSpeedSupplier] {
            double driveSpeed = driveSpeedSupplier();
            double turnSpeed = turnSpeedSupplier();

            frc::ApplyDeadband(driveSpeed, 0.2);
            frc::ApplyDeadband(turnSpeed, 0.2);

            double leftSpeed = driveSpeed + turnSpeed;
            double rightSpeed = driveSpeed - turnSpeed;

            SetLeftPercent(leftSpeed);
            SetRightPercent(rightSpeed);
        }, [this] {
            SetLeftPercent(0);
            SetRightPercent(0);
        }, {this});
}

frc2::CommandPtr Drivetrain::ArcadeDrive(double driveSpeed, double turnSpeed) {
    return ArcadeDrive([driveSpeed] {return driveSpeed;}, [turnSpeed] {return turnSpeed;});
}

frc2::CommandPtr Drivetrain::ArcadeDrive(double driveSpeed, double turnSpeed, double seconds) {
    return frc2::cmd::Deadline(frc2::cmd::Wait(5_s), ArcadeDrive(driveSpeed, turnSpeed));
}

frc2::CommandPtr Drivetrain::TankDrive(std::function<double()> leftSpeedSupplier, std::function<double()> rightSpeedSupplier) {
    return frc2::cmd::RunEnd(
        [this, leftSpeedSupplier, rightSpeedSupplier] {
            SetLeftPercent(leftSpeedSupplier());
            SetRightPercent(rightSpeedSupplier());
        }, [this] {
            SetLeftPercent(0);
            SetRightPercent(0);
        }, {this});
}

frc2::CommandPtr Drivetrain::TankDrive(double leftSpeed, double rightSpeed) {
    return TankDrive([leftSpeed] {return leftSpeed;}, [rightSpeed] {return rightSpeed;});
}

frc2::CommandPtr Drivetrain::TankDrive(double leftSpeed, double rightSpeed, double seconds) {
    return frc2::cmd::Deadline(frc2::cmd::Wait(5_s), TankDrive(leftSpeed, rightSpeed));
}