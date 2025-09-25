#include "subsystems/roller/Roller.h"

#include <functional>
#include <frc/MathUtil.h>
#include <frc2/command/Commands.h>

frc2::CommandPtr Roller::RunRoller(std::function<double()> speedSupplier) {
    return frc2::cmd::RunEnd(
        [this, speedSupplier]() {
            SetPercent(speedSupplier());
        }, [this]() {
            Stop();
        }, {this});
}

frc2::CommandPtr Roller::RunRoller(double speed) {
    return RunRoller([speed]() { return speed; });
}

frc2::CommandPtr Roller::RunRoller(double speed, double seconds) {
    return RunRoller([speed]() { return speed; })
        .RaceWith(frc2::cmd::Wait(units::time::second_t(seconds)));
}