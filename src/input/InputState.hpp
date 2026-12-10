/// InputState.hpp
/// Platform-independent input state representation.
/// This struct is completely SDL-free and can be constructed by tests or replays.

#pragma once

#include <SDL3/SDL_gpu.h>
namespace Qeng
{
    /// Represents the current state of player movement input.
    /// This abstraction decouples gameplay logic from SDL keyboard scancodes,
    /// making the Player class testable and platform-independent.
    ///
    /// Design notes:
    /// - Only tracks "held" state (sufficient for continuous movement)
    /// - Pressed/released events will be added in future phases if needed
    /// - Opposite key behavior: last key pressed takes precedence (handled by InputManager)
    struct InputState
    {
        // Movement directions (true = key/button is currently held down)
        bool move_left  = false;
        bool move_right = false;
        bool move_up    = false;
        bool move_down  = false;

        // Future: action buttons, menu navigation, etc.
        // bool action_primary = false;
        // bool action_secondary = false;
        // bool menu_pause = false;
    };
} // namespace Qeng
