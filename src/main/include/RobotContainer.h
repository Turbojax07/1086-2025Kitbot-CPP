#pragma once

#include <frc2/command/CommandPtr.h>
#include <frc2/command/button/CommandXboxController.h>

#include "Constants.h"
#include "subsystems/drivetrain/Drivetrain.h"
#include "subsystems/roller/Roller.h"

class RobotContainer {
public:
    RobotContainer();

    frc2::CommandPtr GetAutonomousCommand();

private:
    frc2::CommandXboxController driverController{OperatorConstants::kDriverControllerPort};

    // The robot's subsystems are defined here
    Drivetrain *drivetrain;
    Roller *roller;

    // Honestly might stop using this.  There is no point of having it.
    void ConfigureBindings();
};