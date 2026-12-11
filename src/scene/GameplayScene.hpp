/// GameplayScene.hpp
/// Main gameplay scene containing the player and core game logic.

#pragma once

#include "Scene.hpp"
#include <memory>

namespace Qeng
{
    // Forward declarations
    class Player;
    class Renderer;
    class ResourceManager;
    struct InputState;

    /// The main gameplay scene where the player can move around.
    /// Owns the Player entity and delegates input, update, and render to it.
    /// Future expansion: enemies, collectibles, level loading, etc.
    class GameplayScene : public Scene
    {
    public:
        /// Construct the gameplay scene with required dependencies.
        /// @param renderer Reference to the renderer (must outlive this scene)
        /// @param resources Reference to resource manager (must outlive this scene)
        /// @param windowWidth Width of the game window for boundary clamping
        /// @param windowHeight Height of the game window for boundary clamping
        GameplayScene(Renderer& renderer, ResourceManager& resources,
                     float windowWidth, float windowHeight);

        ~GameplayScene() override;

        // Non-copyable and non-movable (owns unique player state)
        GameplayScene(const GameplayScene&) = delete;
        GameplayScene& operator=(const GameplayScene&) = delete;
        GameplayScene(GameplayScene&&) = delete;
        GameplayScene& operator=(GameplayScene&&) = delete;

        /// Initialize the scene when it becomes active.
        /// Creates the player at the center of the screen.
        void on_enter() override;

        /// Clean up the scene when it becomes inactive.
        /// Currently no cleanup needed (Player destroyed automatically).
        void on_exit() override;

        /// Process input and delegate to player.
        /// @param input Platform-independent input state captured at frame start
        void handle_input(const InputState& input) override;

        /// Update player position, animation, and state with fixed timestep.
        /// @param deltaTime Fixed timestep in seconds (always 1/60)
        void update(float deltaTime) override;

        /// Render the player to the screen.
        /// @param renderer The renderer to draw with
        void render(Renderer& renderer) override;

    private:
        // Dependencies (references must remain valid for scene lifetime)
        Renderer& renderer_;
        ResourceManager& resources_;

        // Window dimensions for player boundary clamping
        float windowWidth_;
        float windowHeight_;

        // Game entities
        std::unique_ptr<Player> player_;
    };

} // namespace Qeng
