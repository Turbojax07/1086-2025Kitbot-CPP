#pragma once

#include <frc2/command/CommandPtr.h>

#include "subsystems/drivetrain/Drivetrain.h"
#include "subsystems/roller/Roller.h"

namespace autos {
    frc2::CommandPtr ExampleAuto(Drivetrain *drivetrain, Roller *roller);
}