// Entry point of the Vita target. For now it only starts the motion sampling and reports the
// axes, so the first VPK from this target can be checked on hardware. The runtime (aurora shim,
// GX, audio, hle) is not connected yet.

#include "vita_motion.h"

#include <psp2/ctrl.h>
#include <psp2/kernel/processmgr.h>

int main() {
    VitaMotion::Init();
    SceCtrlData pad;
    while (true) {
        sceCtrlPeekBufferPositive(0, &pad, 1);
        if (pad.buttons & SCE_CTRL_START) break;
        VitaMotion::Update(1.0f / 60.0f);
        sceKernelDelayThread(16 * 1000);
    }
    VitaMotion::Shutdown();
    return 0;
}
