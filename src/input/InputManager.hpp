/// InputManager.hpp
/// SDL input abstraction layer for keyboard state sampling.
/// Decouples SDL3 input API from game logic.

#pragma once

#include "InputState.hpp"

namespace Qeng
{
    /// Manages input sampling and mapping from SDL keyboard state to game actions.
    /// Responsibility: Poll SDL keyboard once per frame and produce platform-independent InputState.
    ///
    /// Usage in game loop:
    ///   input_manager.sample_input();              // Once per frame
    ///   const InputState& state = input_manager.get_state();
    ///   player.handle_input(state);                // Can be called multiple times per frame
    class InputManager
    {
        public:
            InputManager()  = default;
            ~InputManager() = default;

            //Non-copyable but moveable
            InputManager(const InputManager&) = delete;
            InputManager& operator = (const InputManager&) = default;
            InputManager(InputManager&&) noexcept = default;
            InputManager& operator = (InputManager&&) noexcept = default;

            /// Sample current SDL keyboard state and update internal InputState.
            /// Call this once per frame, after SDL event processing.
            /// The captured state will be used for all fixed timestep ticks in that frame.
            void sample_input() noexcept;

            /// Get the current input state captured by the last sample_input() call.
            /// This state remains constant until the next sample_input() call.
            /// @return Reference to the current input state (valid until next sample)
            [[nodiscard]] const InputState& get_state() const noexcept { return current_state_; }

        private:
            InputState current_state_;  // Current frame's input state (constant across multiple ticks)
    };

} // namespace Qeng
