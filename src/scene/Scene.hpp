/// Scene.hpp
/// Base interface for all game scenes/states.
/// Defines the lifecycle and core methods every scene must implement.
#pragma once

namespace Qeng
{
    // Forward declarations
    class Renderer;
    class InputState;

    /// Abstract base class for all scenes in the game.
    /// Each scene represents a distinct state (menu, gameplay, pause, etc.)
    /// and receives lifecycle callbacks, input, fixed updates, and render calls.
    class Scene
    {
        public:
            virtual ~Scene() = default;

            /// Called when this scene becomes the active scene.
            /// Use this to initialize resources, reset state, or start animations.
            virtual void on_enter() = 0;

            /// Called when this scene is no longer the active scene.
            /// Use this to clean up resources, save state, or stop animations.
            virtual void on_exit() = 0;

            /// Process input state for this scene.
            /// Called once per frame with the input state sampled at frame start.
            /// The same input state is used for all fixed ticks within the frame.
            /// @param input Platform-independent input state
            virtual void handle_input(const InputState& input) = 0;

            /// Update scene logic with fixed timestep.
            /// Called zero, one, or multiple times per frame depending on frame rate.
            /// @param deltaTime Fixed timestep in seconds (always 1/60)
            virtual void update(float deltaTime) = 0;

            /// Render the scene to the screen.
            /// Called once per frame after all fixed updates have completed.
            /// @param renderer The renderer to draw with
            virtual void render(Renderer& renderer) = 0;

        protected:
            // Protected constructor to prevent direct instantiation
            Scene() = default;

            // Non-copyable and non-movable (scenes have unique lifecycle)
            Scene(const Scene&) = delete;
            Scene& operator=(const Scene&) = delete;
            Scene(Scene&&) = delete;
            Scene& operator=(Scene&&) = delete;
    };
} //namespace Qeng
