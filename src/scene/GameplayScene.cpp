/// GameplayScene.cpp
/// Implementation of the main gameplay scene.

#include "GameplayScene.hpp"
#include "../entities/Player.hpp"
#include "../renderer/Renderer.hpp"
#include "../renderer/ResourceManager.hpp"
#include "../input/InputState.hpp"

#include <iostream>

namespace Qeng
{
    GameplayScene::GameplayScene(Renderer& renderer, ResourceManager& resources,
                                 float windowWidth, float windowHeight)
        : renderer_(renderer)
        , resources_(resources)
        , windowWidth_(windowWidth)
        , windowHeight_(windowHeight)
    {
        // Constructor only stores dependencies.
        // Player initialization happens in on_enter() to separate construction
        // from activation and allow scene reuse in the future.
    }

    GameplayScene::~GameplayScene() = default;

    void GameplayScene::on_enter()
    {
        std::cout << "GameplayScene: Entering gameplay scene\n";

        // Initialize player at center of screen
        const float initialX = (windowWidth_ - 150.0f) / 2.0f;  // Center horizontally
        const float initialY = (windowHeight_ - 150.0f) / 2.0f; // Center vertically

        try {
            player_ = std::make_unique<Player>(resources_, initialX, initialY);
            std::cout << "GameplayScene: Player initialized successfully\n";
        } catch (const std::exception& e) {
            std::cerr << "FATAL: Failed to initialize player in GameplayScene: "
                      << e.what() << "\n";
            throw; // Re-throw to prevent running with invalid state
        }
    }

    void GameplayScene::on_exit()
    {
        std::cout << "GameplayScene: Exiting gameplay scene\n";

        // Player is automatically destroyed via unique_ptr
        // Future: Save game state, stop audio, etc.
        player_.reset();
    }

    void GameplayScene::handle_input(const InputState& input)
    {
        // Delegate input handling to player
        // Input state is constant across all ticks in this frame
        if (player_) {
            player_->handle_input(input);
        }
    }

    void GameplayScene::update(float deltaTime)
    {
        // Delegate entity updates to player
        // Animation updates happen here via Player::update → AnimatedSprite::update
        if (player_) {
            player_->update(deltaTime, windowWidth_, windowHeight_);
        }

        // Future: Update other game systems here (enemies, particles, physics, etc.)
    }

    void GameplayScene::render(Renderer& renderer)
    {
        // Delegate rendering to player
        if (player_) {
            player_->render(renderer);
        }

        // Future: Render other game entities here (enemies, UI, effects, etc.)
    }

} // namespace Qeng
