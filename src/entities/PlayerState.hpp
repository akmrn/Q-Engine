/// Strongly-typed player state enumeration with animation mapping utilites.

#pragma once

#include <string_view>

namespace Qeng
{
    /// Enumeration of all possible player states.
    /// Each state corresponds to a specific animation and behavioral context.
    enum class PlayerState
    {
      Idle,             // Player is stationary
      Walking,          // Player is moving in any direction
      // Attacking,
      // Jumping,
      // Dashing
    };

    /// Convert a player state to its corresponding animation name.
    /// This provides a single source of truth for state-to-animation mapping.
    /// eliminating magic strings throughout the codebase.
    /// @param state The player state to convert
    /// @return string view of the animation name (e.g., "idle", "walk")
    [[nodiscard]] constexpr std::string_view to_animation_name(PlayerState state) noexcept
    {
        switch (state)
        {
            case PlayerState::Idle: return "idle";
            case PlayerState::Walking: return "walk";
            // case PlayerState::Idle: return "idle";
            default: return "idle"; // safe fallback
        }
    }

    /// Convert a player state to a human-readable debug string.
    /// Useful for logging and debugging state transitions.
    /// @param state The player state to convert
    /// @return string view of state name
    [[nodiscard]] constexpr std::string_view to_string(PlayerState state) noexcept
    {
        switch (state)
        {
            case PlayerState::Idle:    return "Idle";
            case PlayerState::Walking: return "Walking";
            default: return "Unknown";
        }
    }

} //namespace Qeng
