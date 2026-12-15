#include "pre_inc.h"
#include "kfx/renderer/RendererFrameCounter.h"
#include "post_inc.h"

#include <atomic>

#if defined(KFX_PLATFORM_WII)
static std::atomic<uint32_t> s_frame{0};
#else
static std::atomic<uint64_t> s_frame{0};
#endif

uint64_t RendererFrameCounter_Advance()
{
    return ++s_frame;
}

uint64_t RendererFrameCounter_Current()
{
    return s_frame.load(std::memory_order_relaxed);
}
