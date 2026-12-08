/// TimeManager.hpp
/// Fixed timestep time management using the accumulator pattern.
/// Based on "Fix Your Timestep" by Glenn Fiedler.

#pragma once

#include <cstdint>

namespace Qeng
{
    /// Manages game time with a fixed timestep for deterministic simulation.
    /// Uses an accumulator to decouple rendering frame rate from physics/gameplay updates.
    ///
    /// Usage pattern:
    ///   while (running) {
    ///       time_manager.begin_frame(SDL_GetTicks());
    ///       poll_events();
    ///       while (time_manager.should_tick()) {
    ///           update(time_manager.get_fixed_dt());
    ///           time_manager.consume_tick();
    ///       }
    ///       render();
    ///   }
    class TimeManager
    {
        public:
            /// Fixed timestep for physics and gameplay updates (60 Hz = ~16.67ms per tick)
            static constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

            /// Maximum allowed frame time to prevent spiral of death (250ms)
            /// If the actual frame time exceeds this, the excess is discarded.
            static constexpr float MAX_FRAME_TIME = 0.25f;

            /// Maximum number of fixed updates per frame to prevent spiral of death
            /// If more than this many ticks accumulate, the excess is discarded.
            static constexpr int MAX_TICKS_PER_FRAME = 5;

            TimeManager() = default;

            /// Begin a new frame and calculate elapsed time since the last frame.
            /// Must be called once at the start of each game loop iteration.
            /// @param current_ticks Current time in milliseconds (from SDL_GetTicks())
            void begin_frame(uint64_t current_ticks) noexcept;

            /// Check if there is enough accumulated time for a fixed update tick.
            /// @return true if at least one FIXED_TIMESTEP has accumulated
            [[nodiscard]] bool should_tick() const noexcept;

            /// Consume one fixed timestep from the accumulator.
            /// Call this after each fixed update to advance the simulation.
            void consume_tick() noexcept;

            /// Get the fixed delta time for physics/gameplay updates (always constant).
            /// @return Fixed timestep in seconds (1/60 = ~0.01667s)
            [[nodiscard]] float get_fixed_dt() const noexcept { return FIXED_TIMESTEP; }

            /// Get the variable delta time from the last rendered frame.
            /// Useful for frame-independent effects (particle trails, motion blur, etc.).
            /// @return Variable frame time in seconds (clamped to MAX_FRAME_TIME)
            [[nodiscard]] float get_variable_dt() const noexcept { return variable_dt_; }

            /// Get total elapsed game time (sum of all fixed ticks).
            /// @return Total simulation time in seconds
            [[nodiscard]] float get_total_time() const noexcept { return total_time_; }

            /// Get the number of rendered frames since game start.
            /// @return Total frame count
            [[nodiscard]] uint64_t get_frame_count() const noexcept { return frame_count_; }

            /// Get the number of fixed simulation ticks since game start.
            /// @return Total tick count
            [[nodiscard]] uint64_t get_tick_count() const noexcept { return tick_count_; }

        private:
            float accumulator_ = 0.0f;         // Accumulated time for fixed updates (seconds)
            float variable_dt_ = 0.0f;         // Last frame delta time (seconds)
            float total_time_ = 0.0f;          // Total simulation time (seconds)
            uint64_t last_ticks_ = 0;          // Last SDL_GetTicks() value (milliseconds)
            uint64_t frame_count_ = 0;         // Total rendered frames
            uint64_t tick_count_ = 0;          // Total fixed simulation ticks
    };

} // namespace Qeng
