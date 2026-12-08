/// Player.cpp
/// Implementation of the Player entity class.

#include "Player.hpp"

#include <SDL3/SDL_keyboard.h>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace Qeng {

Player::Player(ResourceManager& resources, float initialX, float initialY)
    : m_x(initialX)
    , m_y(initialY)
{
    try {
        // ============================================================
        // CONFIGURABLE PARAMETERS - Adjust per your sprite sheet layout
        // ============================================================

        // Idle animation configuration
        const char* idleTexturePath = "../Q-Engine/assets/images/idle.png";
        const int idleFrameWidth = 150;
        const int idleFrameHeight = 150;
        const int idleColumns = 4;        // Total frames in the idle texture
        const int idleFirstFrame = 0;     // Start from frame 0
        const int idleFrameCount = 4;     // Use all 4 frames
        const float idleFrameDuration = 0.15f; // 150ms per frame

        // Walk animation configuration
        const char* walkTexturePath = "../Q-Engine/assets/images/Move.png";
        const int walkFrameWidth = 150;
        const int walkFrameHeight = 150;
        const int walkColumns = 4;        // Total frames in the walk texture
        const int walkFirstFrame = 0;     // Start from frame 0
        const int walkFrameCount = 4;     // Use all 4 frames
        const float walkFrameDuration = 0.10f; // 100ms per frame (faster)

        // ============================================================

        // Load idle animation from its own texture file
        auto idleTexture = resources.loadTexture(idleTexturePath, Qeng::TextureFilter::Nearest);
        m_idleAnimation = Animation::create_from_grid(
            idleTexture,
            idleFrameWidth,
            idleFrameHeight,
            idleColumns,
            idleFirstFrame,
            idleFrameCount,
            idleFrameDuration,
            true  // loop
        );

        // Load walk animation from its own texture file
        auto walkTexture = resources.loadTexture(walkTexturePath, Qeng::TextureFilter::Nearest);
        m_walkAnimation = Animation::create_from_grid(
            walkTexture,
            walkFrameWidth,
            walkFrameHeight,
            walkColumns,
            walkFirstFrame,
            walkFrameCount,
            walkFrameDuration,
            true  // loop
        );

        // Initialize sprite with default constructor
        m_sprite = std::make_unique<AnimatedSprite>();

        // Register both animations by name
        m_sprite->add_animation("idle", m_idleAnimation);
        m_sprite->add_animation("walk", m_walkAnimation);

        m_sprite->play("idle", true);
        m_state = PlayerState::Idle;

        // Start with idle state
        set_state(PlayerState::Idle);

        std::cout << "Player initialized at (" << m_x << ", " << m_y << ")\n";

    } catch (const std::exception& e) {
        std::cerr << "FATAL: Failed to initialize player: " << e.what() << "\n";
        throw; // Re-throw to let Game handle the failure
    }
}

void Player::handle_input()
{
    const bool* keys = SDL_GetKeyboardState(nullptr);

    // Reset velocity
    m_velocityX = 0.0f;
    m_velocityY = 0.0f;

    // Check WASD and Arrow keys for movement input
    if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A]) {
        m_velocityX -= 1.0f;
        m_facingDirection = Direction::Left;
        if (m_sprite) m_sprite->set_flip(SDL_FLIP_HORIZONTAL);
    }
    if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D]) {
        m_velocityX += 1.0f;
        m_facingDirection = Direction::Right;
        if (m_sprite) m_sprite->set_flip(SDL_FLIP_NONE);
    }
    if (keys[SDL_SCANCODE_UP] || keys[SDL_SCANCODE_W]) {
        m_velocityY -= 1.0f;
    }
    if (keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_S]) {
        m_velocityY += 1.0f;
    }
}

void Player::update(float deltaTime, float windowWidth, float windowHeight)
{
    // Normalize diagonal movement to prevent sqrt(2) speed exploit
    const float velocityMagnitude = std::sqrt(m_velocityX * m_velocityX + m_velocityY * m_velocityY);
    const bool isMoving = (velocityMagnitude > 0.0f);

    if (isMoving) {
        // Normalize direction vector
        const float normalizedX = m_velocityX / velocityMagnitude;
        const float normalizedY = m_velocityY / velocityMagnitude;

        // Apply speed and update position
        m_x += normalizedX * m_speed * deltaTime;
        m_y += normalizedY * m_speed * deltaTime;

        // Clamp to window boundaries
        m_x = std::clamp(m_x, 0.0f, windowWidth - m_width);
        m_y = std::clamp(m_y, 0.0f, windowHeight - m_height);

        // Transition to walking state
        set_state(PlayerState::Walking);
    } else {
        // Transition to idle state when not moving
        set_state(PlayerState::Idle);
    }

    // Update animation frame based on elapsed time
    if (m_sprite) {
        m_sprite->update(deltaTime);
    }
}

void Player::render(Renderer& renderer)
{
    if (!m_sprite) {
        return; // Safety check: nothing to render
    }

    // Define render destination rectangle
    SDL_FRect destRect = {
        m_x,
        m_y,
        m_width,
        m_height
    };

    // Delegate rendering to the sprite
    m_sprite->render(renderer, destRect);
}

void Player::set_state(PlayerState newState)
{
    // Only transition if state actually changed
    if (m_state != newState) {
        m_state = newState;

        // Update animation to match new state using the actual API
        if (m_sprite) {
            if (m_state == PlayerState::Idle) {
                // Switch to idle animation, restart from frame 0 for clean transition
                m_sprite->play("idle", true);
            } else if (m_state == PlayerState::Walking) {
                // Switch to walk animation, restart from frame 0 for clean transition
                m_sprite->play("walk", true);
            }
        }
    }
}

} // namespace Qeng
