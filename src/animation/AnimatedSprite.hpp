#pragma once

#include "Animation.hpp"

#include <memory>
#include <string>
#include <unordered_map>

namespace Qeng {

class Renderer; // Forward declaration

/// An animated sprite that can hold and play multiple named animations.
/// Supports smooth state switching between animations (e.g., "idle" -> "walk" -> "attack").
class AnimatedSprite {
    public:
        /// Construct an empty animated sprite with no animations.
        AnimatedSprite() = default;

        ~AnimatedSprite() = default;

        AnimatedSprite(const AnimatedSprite&) = default;
        AnimatedSprite& operator=(const AnimatedSprite&) = default;
        AnimatedSprite(AnimatedSprite&&) noexcept = default;
        AnimatedSprite& operator=(AnimatedSprite&&) noexcept = default;

        /// Register a new animation by name.
        /// If an animation with this name already exists, it will be replaced.
        /// @param name Unique identifier for this animation (e.g., "idle", "walk", "attack")
        /// @param animation Shared pointer to the animation resource
        void add_animation(std::string name, std::shared_ptr<const Animation> animation);

        /// Switch to and play a named animation.
        /// @param name The animation to play
        /// @param restart If true, always restart the animation from frame 0.
        ///                If false and the animation is already playing, continue from current frame.
        /// @return true if the animation was found and activated, false otherwise
        bool play(const std::string& name, bool restart = false);

        /// Resume playback of the current animation (if paused).
        bool play() noexcept;

        /// Pause the current animation (keeps current frame).
        bool pause() noexcept;

        /// Stop the current animation (pauses and resets to frame 0).
        bool stop() noexcept;

        /// Reset the current animation to frame 0 (without pausing).
        bool reset() noexcept;

        /// Set the playback speed multiplier.
        /// @param speed Playback speed (1.0 = normal, 2.0 = double speed, 0.5 = half speed)
        void set_speed(float speed) noexcept;

        /// Update the animation state based on elapsed time.
        /// @param dt Delta time in seconds since last update
        void update(float dt);

        /// Render the current animation frame.
        /// @param renderer The renderer to draw with
        /// @param dest_rect The destination rectangle on screen
        void render(Renderer& renderer, const SDL_FRect& dest_rect) const;

        void set_flip(SDL_FlipMode flip) { m_flipMode = flip; }
        SDL_FlipMode get_flip() const { return m_flipMode; }

        /// Get the current frame index within the active animation.
        [[nodiscard]] size_t get_current_frame_index() const noexcept;

        /// Check if the animation is currently playing (not paused).
        [[nodiscard]] bool is_playing() const noexcept;

        /// Get the name of the currently active animation.
        /// @return The current animation name, or empty string if no animation is active
        [[nodiscard]] const std::string& get_current_animation_name() const noexcept;

        /// Check if an animation with the given name exists.
        [[nodiscard]] bool has_animation(const std::string& name) const noexcept;

        /// Get the number of registered animations.
        [[nodiscard]] size_t get_animation_count() const noexcept;

    private:
        /// Storage for all registered animations, indexed by name.
        std::unordered_map<std::string, std::shared_ptr<const Animation>> m_animations;

        /// Name of the currently active animation.
        std::string m_current_animation_name;

        /// Cached pointer to the current animation for fast access during update/render.
        std::shared_ptr<const Animation> m_current_animation;

        /// Current playback position within the animation (in seconds).
        double m_phase = 0.0;

        /// Current frame index being displayed.
        size_t m_frame_index = 0;

        /// Playback speed multiplier (1.0 = normal speed).
        float m_speed = 1.0f;

        /// Whether the animation is currently playing (false = paused).
        bool m_playing = false;

        // Horizontal flip mode for rendering
        SDL_FlipMode m_flipMode{SDL_FLIP_NONE};
};

} // namespace Qeng
