/// InputManager.cpp
/// Implementation of SDL keyboard state sampling and key mapping.

#include "InputManager.hpp"
#include "InputState.hpp"

#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_scancode.h>

namespace Qeng
{
    void InputManager::sample_input() noexcept
    {
        // Query SDL for the current keyboard state (all keys)
        // This is a pointer to SDL's internal state array; no allocation needed
        const bool* keys = SDL_GetKeyboardState(nullptr);

        if (!keys)
        {
            // Safety: if SDL_GetKeyboardState fails, reset to neutral state
            current_state_ = InputState{};
            return;
        }

        // Map SDL scancodes to game actions
        // Supporting both WASD and Arrow keys for accessibility
        // Note: If both opposite keys are held (e.g., Left + Right), both bools will be true.
        // The Player class handles cancellation logic (most recent key wins via sprite flip).

        current_state_.move_left    = keys[SDL_SCANCODE_LEFT]  || keys[SDL_SCANCODE_A];
        current_state_.move_right   = keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D];
        current_state_.move_up      = keys[SDL_SCANCODE_UP]    || keys[SDL_SCANCODE_W];
        current_state_.move_down    = keys[SDL_SCANCODE_DOWN]  || keys[SDL_SCANCODE_S];

        // Future: Map action buttons, menu keys, etc.
        // current_state_.action_primary = keys[SDL_SCANCODE_SPACE] || keys[SDL_SCANCODE_RETURN];
        // current_state_.action_secondary = keys[SDL_SCANCODE_LSHIFT] || keys[SDL_SCANCODE_RSHIFT];
    }
} //namespace Qeng
