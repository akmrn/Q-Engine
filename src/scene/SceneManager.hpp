/// SceneManager.hpp
/// Manages the active scene and handles safe scene transitions.

#pragma once

#include "Scene.hpp"
#include <memory>

namespace Qeng
{
    // Forward declaration
    class Scene;
    class Renderer;
    struct InputState;

    /// Manages the currently active scene and coordinates scene transitions.
    /// Scene transitions are deferred to a safe point (after all fixed ticks,
    /// before rendering) to prevent mid-frame state corruption.
    class SceneManager
    {
        public:
            SceneManager()  = default;
            ~SceneManager() = default;

            // Non-copyable and non-movable (owns unique scene state)
            SceneManager(const SceneManager&) = delete;
            SceneManager& operator = (const SceneManager&) = delete;
            SceneManager(SceneManager&&) = delete;
            SceneManager& operator = (SceneManager&&) = delete;

            /// Request a scene transition.
            /// The transition will be applied at the next safe point (after all fixed
            /// ticks complete and before the next render).
            /// Safe to call from within scene callbacks (handle_input, update, render).
            /// @param scene The new scene to transition to (takes ownership)
            void set_scene(std::unique_ptr<Scene> scene);

            /// Apply any pending scene transition at a safe boundary.
            /// Must be called between fixed update ticks and rendering.
            /// Calls on_exit() on the old scene and on_enter() on the new scene.
            void apply_pending_transition();

            /// Delegate input handling to the active scene.
            /// @param input Platform-independent input state captured at frame start
            void handle_input(const InputState& input);

            /// Delegate fixed timestep update to the active scene.
            /// @param deltaTime Fixed timestep in seconds (always 1/60)
            void update(float deltaTime);

            /// Delegate rendering to the active scene.
            /// @param renderer The renderer to draw with
            void render(Renderer& renderer);

            /// Check if there is an active scene.
            /// @return true if a scene is currently active, false otherwise
            [[nodiscard]] bool has_active_scene() const noexcept;

        private:
            std::unique_ptr<Scene> current_scene_;   ///< Currently active scene
            std::unique_ptr<Scene> pending_scene_;   ///< Scene waiting to be activated
    };
} // namespace Qeng
