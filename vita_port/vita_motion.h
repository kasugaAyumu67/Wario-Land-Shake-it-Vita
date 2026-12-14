#pragma once
// PS Vita motion input for the Wario runtime.
//
// The Vita has no Wii Remote, so the console itself is the remote. This module samples the Vita's
// motion sensors (libSceMotion) and feeds them into VirtualRemote::SetPhoneAccel, the same entry
// point the Android port uses for the phone's accelerometer. Tilt, the stick-free aim and the
// shake logic already in virtual_remote.cpp then work unchanged.
//
// Units: acceleration in g, angular velocity in rad/s (SceMotionState).

namespace VitaMotion {

// Call once at startup. Starts the sensor sampling.
bool Init();
// Call once per frame, before the game reads KPAD.
void Update(float dtSeconds);
// Stops sampling (on exit or when the game is suspended).
void Shutdown();

// Enabled by default; the settings overlay can turn it off so the Vita keeps its normal controls.
void SetEnabled(bool enabled);
bool IsEnabled();

} // namespace VitaMotion
