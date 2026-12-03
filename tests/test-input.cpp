// Host tests for live calibration and fallback input when motion samples are unavailable.
#include <cmath>
#include <cstdio>

#include "squid-physics.hpp"
#include "squid-systems-play.hpp"

using namespace squid;

static int failures = 0;

static rv_istate pitch_pose(float degrees)
{
    const float half_angle = degrees * SQUID_DEG_TO_RAD / 2.0f;
    rv_istate state{};
    state.motion.quat_x = std::sin(half_angle);
    state.motion.quat_w = std::cos(half_angle);
    return state;
}

static void calibrate(squid_input &input, const rv_istate &neutral)
{
    const int result = squid_input_calibrate(input, neutral);
    if (result != RV_OK) {
        std::printf("FAIL calibrating a valid pose returned %d\n", result);
        ++failures;
    }
}

static squid_flat gravity_after_step(squid_input &input, const rv_istate &held)
{
    // At azimuth 180, positive world X points to the right of the screen.
    const int result = squid_input_step(input, held, RV_ISOURCE_GYRO_MOVE, 2.0f, 180.0f);
    if (result != RV_OK) {
        std::printf("FAIL stepping with valid input returned %d\n", result);
        ++failures;
    }
    return squid_gravity(input.smoothed);
}

static void test_advertised_gyro_without_samples()
{
    rv_istate held = pitch_pose(0.0f);
    held.buttons = RV_ISOURCE_DPAD_EAST;
    squid_input fallback_input;
    const squid_flat fallback = gravity_after_step(fallback_input, held);
    if (!(fallback.x > 0.0f && std::fabs(fallback.z) < 0.01f)) {
        std::printf("FAIL D-pad right with advertised gyro and no samples: gravity X %+.3f, Z %+.3f\n", fallback.x, fallback.z);
        ++failures;
    }

    held.motion.accel_y = 9.8f;
    squid_input sensor_input;
    calibrate(sensor_input, held);
    const squid_flat stationary = gravity_after_step(sensor_input, held);
    if (!(std::fabs(stationary.x) < 0.01f && std::fabs(stationary.z) < 0.01f)) {
        std::printf("FAIL stationary sensor with D-pad right: gravity X %+.3f, Z %+.3f\n", stationary.x, stationary.z);
        ++failures;
    }
}

static void test_y_calibrates_during_play()
{
    constexpr float elapsed = 3.25f;
    constexpr uint64_t abilities = RV_ISOURCE_GYRO_MOVE;
    squid_round round;
    round.abilities = abilities;
    round.sensor = true;
    round.game.phase = squid_phase::play;
    round.game.phase_s = elapsed;
    calibrate(round.game.input, pitch_pose(45.0f));

    rv_istate held = pitch_pose(65.0f);
    held.motion.accel_y = 9.8f * std::cos(65.0f * SQUID_DEG_TO_RAD);
    held.motion.accel_z = -9.8f * std::sin(65.0f * SQUID_DEG_TO_RAD);
    held.buttons = RV_ISOURCE_FRONT_BTTN_NORTH;
    const squid_tilt before = squid_target_tilt(round, held);
    const int pressed = squid_input_press(round, held.buttons, held, abilities);
    const squid_tilt after = squid_target_tilt(round, held);
    if (!(std::hypot(before.x_deg, before.z_deg) > 1.0f && std::hypot(after.x_deg, after.z_deg) < 0.01f)) {
        std::printf("FAIL Y during play: tilt target before (%+.3f, %+.3f), after (%+.3f, %+.3f)\n",
            before.x_deg,
            before.z_deg,
            after.x_deg,
            after.z_deg);
        ++failures;
    }
    if (pressed != RV_OK || round.game.phase != squid_phase::play || round.game.phase_s != elapsed) {
        std::printf("FAIL Y during play: result %d, phase %s, elapsed %.3f\n",
            pressed,
            SQUID_PHASE_NAMES[static_cast<std::size_t>(round.game.phase)],
            round.game.phase_s);
        ++failures;
    }
}

int main()
{
    test_advertised_gyro_without_samples();
    test_y_calibrates_during_play();
    if (failures != 0) {
        return 1;
    }
    std::puts("test-input: ok");
    return 0;
}
