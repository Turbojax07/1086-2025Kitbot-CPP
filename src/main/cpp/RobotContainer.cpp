#include "RobotContainer.h"

#include <frc2/command/button/Trigger.h>
#include <frc/RobotBase.h>

#include "commands/Autos.h"
#include "subsystems/drivetrain/DrivetrainSparkMax.h"
#include "subsystems/drivetrain/DrivetrainSim.h"
#include "subsystems/roller/RollerSparkMax.h"
#include "subsystems/roller/RollerSim.h"

RobotContainer::RobotContainer() {
    // Initializing the subsystems
    if (frc::RobotBase::IsReal()) {
        drivetrain = new DrivetrainSparkMax();
        roller = new RollerSparkMax();
    } else {
        drivetrain = new DrivetrainSim();
        roller = new RollerSim();
    }

    // Setting the default command
    drivetrain->SetDefaultCommand(drivetrain->ArcadeDrive([this] {return driverController.GetLeftY();}, [this] {return driverController.GetLeftX();}));

    // Configure the button bindings
    ConfigureBindings();
}

void RobotContainer::ConfigureBindings() {
    driverController.A().WhileTrue(roller->RunRoller(1));
    driverController.B().WhileTrue(roller->RunRoller(-1));
}

frc2::CommandPtr RobotContainer::GetAutonomousCommand() {
    return autos::ExampleAuto(drivetrain, roller);
}