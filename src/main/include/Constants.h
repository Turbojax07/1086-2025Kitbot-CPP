#pragma once

/**
 * The Constants header provides a convenient place for teams to hold robot-wide
 * numerical or boolean constants.  This should not be used for any other
 * purpose.
 *
 * It is generally a good idea to place constants into subsystem- or
 * command-specific namespaces within this header, which can then be used where
 * they are needed.
 */

namespace OperatorConstants {

    inline constexpr int kDriverControllerPort = 0;

    inline constexpr int flMotorId = 0;
    inline constexpr int frMotorId = 1;
    inline constexpr int blMotorId = 2;
    inline constexpr int brMotorId = 3;

    inline constexpr int rollerId = 4;

} // namespace OperatorConstants
