/// Player entity class encapsulating all player-specific logic, state, and rendering.

#pragma once

#include <memory>
#include <SDL3/SDL_rect.h>

#include "PlayerState.hpp"
#include "../animation/AnimatedSprite.hpp"
#include "../renderer/Renderer.hpp"
#include "../renderer/ResourceManager.hpp"
#include "../input/InputState.hpp"

namespace Qeng
{
    class Animation;
    /// Player entity that manages position, movement, animations, and state transitions.
    /// Fully self-contained to follow the Single Responsibility Principle.
    class Player
    {
        public:
            // enumeration for player facing direction
            enum class Direction {
                Left,
                Right
            };

            /// Construct a new player at the specified initial position.
            /// Loads player animations from separate texture files.
            /// @param resources Resource manager for loading textures
            /// @param initialX Starting X coordinate in world/screen space
            /// @param initialY Starting Y coordinate in world/screen space
            explicit Player(ResourceManager& resources, float initialX, float initialY);

            ~Player() = default;

            // Non-copyable but moveable (owns unique sprite resource)
            Player(const Player&) = delete;
            Player& operator=(const Player&) = delete;
            Player(Player&&) noexcept = default;
            Player& operator=(Player&&) noexcept = default;

            /// Process keyboard input and calculate velocity.
            /// Checks WASD and Arrow keys to determine movement direction.
            void handle_input(const InputState& input);

            /// Update player position, animation, and state based on velocity.
            /// @param deltaTime Time elapsed since last frame in seconds
            /// @param windowWidth Width of the game window for boundary clamping
            /// @param windowHeight Height of the game window for boundary clamping
            void update(float daltaTime, float windowWidth, float windowHeight);

            /// Render the player sprite at its current position.
            /// @param renderer The renderer to draw with
            void render(Renderer& renderer);

            // Accessors for position (useful for camera tracking, collision, etc.)
            [[nodiscard]] float get_x() const noexcept { return m_x; }
            [[nodiscard]] float get_y() const noexcept { return m_y; }
            [[nodiscard]] float get_width() const noexcept { return m_width; }
            [[nodiscard]] float get_height() const noexcept { return m_height; }
            [[nodiscard]] PlayerState get_state() const noexcept { return m_state; }

        private:
            /// Transition to a new player state and update animation accordingly.
            /// Only triggers animation change if state actually differs from current.
            /// @param newState The state to transition to
            void set_state(PlayerState newState);

            // Sprite and animation system
            std::unique_ptr<AnimatedSprite> m_sprite;
            std::shared_ptr<const Animation> m_idleAnimation;
            std::shared_ptr<const Animation> m_walkAnimation;
            PlayerState m_state = PlayerState::Idle;

            // Position and dimensions
            float m_x;
            float m_y;
            float m_width = 200.0f;
            float m_height = 200.0f;

            // Movement properties
            float m_velocityX = 0.0f;
            float m_velocityY = 0.0f;
            float m_speed = 300.0f; // pixels per second

            Direction m_facingDirection = Direction::Right;

    };

} // namespace Qeng
