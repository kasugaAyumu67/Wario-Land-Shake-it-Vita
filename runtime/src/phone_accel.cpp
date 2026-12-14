// Phone-style accelerometer input for the virtual remote, without any aurora dependency so the
// PS Vita target can link it. Ported from the Android port's SetPhoneAccel (runtime/src/virtual_remote.cpp
// in the Android repo). Values are in KPAD's frame, in g.
//
// Writers: the Android bridge (GameActivity.nativeSetPhoneAccel), and vita_platform/motion on the Vita.
// Reader: VirtualRemote::Sample, once the tilt path for this input is connected (see PORTING_PLAN.md).

#include "virtual_remote.h"

#include <atomic>
#include <cmath>

namespace VirtualRemote {
namespace {
std::atomic<bool> g_phoneAccelValid{false};
std::atomic<float> g_phoneAccel0{0.0f};
std::atomic<float> g_phoneAccel1{-1.0f};
std::atomic<float> g_phoneAccel2{0.0f};
} // namespace

void SetPhoneAccel(float x, float y, float z, bool valid) {
    if (!valid || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) {
        g_phoneAccelValid.store(false, std::memory_order_relaxed);
        return;
    }
    g_phoneAccel0.store(x, std::memory_order_relaxed);
    g_phoneAccel1.store(y, std::memory_order_relaxed);
    g_phoneAccel2.store(z, std::memory_order_relaxed);
    g_phoneAccelValid.store(true, std::memory_order_relaxed);
}

bool PhoneAccelValid() { return g_phoneAccelValid.load(std::memory_order_relaxed); }

void PhoneAccel(float out[3]) {
    out[0] = g_phoneAccel0.load(std::memory_order_relaxed);
    out[1] = g_phoneAccel1.load(std::memory_order_relaxed);
    out[2] = g_phoneAccel2.load(std::memory_order_relaxed);
}

} // namespace VirtualRemote
