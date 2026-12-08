/// TimeManager.cpp
/// Implementation of fixed timestep time management.

#include "TimeManager.hpp"
#include <algorithm>

namespace Qeng {

    void TimeManager::begin_frame(uint64_t current_ticks) noexcept
    {
        // First frame initialization: set baseline time without advancing simulation
        if (last_ticks_ == 0)
        {
            last_ticks_ = current_ticks;
            variable_dt_ = 0.0f;  // No time has passed yet
            return;
        }

        // Calculate elapsed time since last frame (milliseconds → seconds)
        const float raw_dt = static_cast<float>(current_ticks - last_ticks_) / 1000.0f;
        last_ticks_ = current_ticks;

        // Clamp frame time to prevent spiral of death on long pauses
        // (e.g., debugger breakpoint, window drag, OS context switch)
        variable_dt_ = std::min(raw_dt, MAX_FRAME_TIME);

        // Accumulate time for fixed updates
        accumulator_ += variable_dt_;

        // Safety cap: if too many ticks accumulated, discard excess to prevent spiral of death
        // This can happen if the game is paused for a very long time or runs extremely slowly
        const float max_accumulation = FIXED_TIMESTEP * MAX_TICKS_PER_FRAME;
        if (accumulator_ > max_accumulation)
        {
            accumulator_ = max_accumulation;  // Discard excess time, game will "skip ahead"
        }

        ++frame_count_;
    }

    bool TimeManager::should_tick() const noexcept
    {
        return accumulator_ >= FIXED_TIMESTEP;
    }

    void TimeManager::consume_tick() noexcept
    {
        accumulator_ -= FIXED_TIMESTEP;
        total_time_ += FIXED_TIMESTEP;
        ++tick_count_;
    }

} // namespace Qeng
