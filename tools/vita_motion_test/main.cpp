// Standalone PS Vita app to calibrate the motion axes used by vita_motion.cpp.
//
// Controls:
//   X     start recording to ux0:data/motion_log.csv
//   O     stop recording (the file is flushed)
//   START exit
//
// Hold the Vita the way you hold a sideways Wii Remote (buttons up, screen facing you).
// Record, then tilt left/right and forward/back, and rotate it quickly. Copy the CSV to your PC
// (VitaShell, FTP or USB) and check which raw axis moves when you tilt, and in which direction.

#include <psp2/ctrl.h>
#include <psp2/motion.h>
#include <psp2/kernel/processmgr.h>

#include <cstdio>
#include <cstring>

namespace {
constexpr const char* kLogPath = "ux0:data/motion_log.csv";
}

int main() {
    sceMotionStartSampling();
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE);

    FILE* log = nullptr;
    unsigned long long startUs = 0;
    SceCtrlData pad;
    std::memset(&pad, 0, sizeof(pad));

    while (true) {
        sceCtrlPeekBufferPositive(0, &pad, 1);
        if (pad.buttons & SCE_CTRL_START) break;

        if ((pad.buttons & SCE_CTRL_CROSS) && !log) {
            log = std::fopen(kLogPath, "w");
            if (log) {
                std::fprintf(log, "t_ms,ax,ay,az,gx,gy,gz\n");
                startUs = 0;
            }
        }
        if ((pad.buttons & SCE_CTRL_CIRCLE) && log) {
            std::fclose(log);
            log = nullptr;
        }

        SceMotionState state;
        std::memset(&state, 0, sizeof(state));
        if (sceMotionGetState(&state) >= 0 && log) {
            if (startUs == 0) startUs = state.timestamp;
            std::fprintf(log, "%.1f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f\n",
                         (state.timestamp - startUs) / 1000.0,
                         state.acceleration.x, state.acceleration.y, state.acceleration.z,
                         state.angularVelocity.x, state.angularVelocity.y, state.angularVelocity.z);
        }

        sceKernelDelayThread(16 * 1000); // ~60 Hz logging
    }

    if (log) std::fclose(log);
    sceMotionStopSampling();
    return 0;
}
