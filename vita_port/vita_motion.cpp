#include "vita_motion.h"
#include "virtual_remote.h"

#include <psp2/motion.h>

#include <cmath>
#include <cstring>

// ---------------------------------------------------------------------------------------------
// Calibration. The Vita's sensor axes do not necessarily match the phone's, so the mapping from
// the Vita's accelerometer frame to the KPAD frame (rest: y = -1, clockwise roll: z = +sin) is a
// table, not a guess baked into the maths. Check it on hardware: hold the Vita the way you hold a
// sideways Wii Remote (buttons up, screen facing you) and tilt it. The game must tilt the same way
// the console does. If a direction is inverted, flip its sign here. If an axis is swapped, change
// the index.
// ---------------------------------------------------------------------------------------------
namespace {

constexpr int kSrcX = 0, kSrcY = 1, kSrcZ = 2;   // indices into the Vita's acceleration vector
constexpr float kSignX = 1.0f, kSignY = 1.0f, kSignZ = 1.0f;

// Gravity estimate: a low-pass on the raw accelerometer, so hand movement mostly drops out and
// only the direction of gravity remains (same idea as the Android port's phone-gravity fallback).
constexpr float kGravityLowPassHz = 4.0f;


bool g_inited = false;
bool g_enabled = true;
float g_gravity[3] = {0.0f, 0.0f, 0.0f};
bool g_gravitySeeded = false;

void ToKpadFrame(const float raw[3], float out[3]) {
    out[0] = kSignX * raw[kSrcX];
    out[1] = kSignY * raw[kSrcY];
    out[2] = kSignZ * raw[kSrcZ];
}

} // namespace

namespace VitaMotion {

bool Init() {
    if (g_inited) return true;
    int ret = sceMotionStartSampling();
    if (ret < 0) {
        g_enabled = false;
        return false;
    }
    g_inited = true;
    return true;
}

void Update(float dtSeconds) {
    if (!g_inited || !g_enabled) {
        VirtualRemote::SetPhoneAccel(0.0f, 0.0f, 0.0f, false);
        return;
    }

    SceMotionState state;
    std::memset(&state, 0, sizeof(state));
    if (sceMotionGetState(&state) < 0) {
        VirtualRemote::SetPhoneAccel(0.0f, 0.0f, 0.0f, false);
        return;
    }

    const float raw[3] = {state.acceleration.x, state.acceleration.y, state.acceleration.z};
    if (!std::isfinite(raw[0]) || !std::isfinite(raw[1]) || !std::isfinite(raw[2])) {
        VirtualRemote::SetPhoneAccel(0.0f, 0.0f, 0.0f, false);
        return;
    }

    // Low-pass towards the raw reading: alpha = 1 - exp(-dt * 2*pi*f).
    const float dt = dtSeconds > 0.0f ? dtSeconds : (1.0f / 60.0f);
    const float alpha = 1.0f - std::exp(-dt * 2.0f * 3.14159265f * kGravityLowPassHz);
    if (!g_gravitySeeded) {
        for (int i = 0; i < 3; ++i) g_gravity[i] = raw[i];
        g_gravitySeeded = true;
    } else {
        for (int i = 0; i < 3; ++i) g_gravity[i] += alpha * (raw[i] - g_gravity[i]);
    }

    float kpad[3];
    ToKpadFrame(g_gravity, kpad);
    VirtualRemote::SetPhoneAccel(kpad[0], kpad[1], kpad[2], true);
}

void Shutdown() {
    if (!g_inited) return;
    sceMotionStopSampling();
    g_inited = false;
    g_gravitySeeded = false;
    VirtualRemote::SetPhoneAccel(0.0f, 0.0f, 0.0f, false);
}

void SetEnabled(bool enabled) { g_enabled = enabled; }
bool IsEnabled() { return g_enabled; }

} // namespace VitaMotion
