#include "commands/Autos.h"

frc2::CommandPtr autos::ExampleAuto(Drivetrain *drivetrain, Roller *roller) {
    return frc2::cmd::Sequence(
            drivetrain->ArcadeDrive(1, 0, 6),
            roller->RunRoller(1, 2));
}