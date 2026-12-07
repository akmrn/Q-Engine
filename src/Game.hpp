/// Game.hpp
/// Main Game class responsible for game loop, state, and subsystem orchestration.

#pragma once

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <memory>                    // Required for std::unique_ptr
#include <optional>

#include "platform/SDLContext.hpp"
#include "platform/Window.hpp"
#include "renderer/Renderer.hpp"
#include "renderer/ResourceManager.hpp"
#include "renderer/Texture.hpp"
#include "events/EventLoop.hpp"
#include "animation/AnimationSprite.hpp"

namespace Qeng
{
    // The main game class — owns the window, renderer, and game state
    class Game {
        Qeng::SDLContext m_sdl;
        Qeng::Window     m_window;
        Qeng::Renderer   m_renderer;
        Qeng::ResourceManager m_resources;

        std::shared_ptr<Texture> m_texture;
        std::shared_ptr<Qeng::AnimatedSprite> m_playersprite;

        Qeng::EventLoop   m_eventLoop;

        SDL_RendererLogicalPresentation m_presentationMode = SDL_LOGICAL_PRESENTATION_LETTERBOX;

        float m_playerX = 350.0f;
        float m_playerY = 250.0f;
        float m_texW    = 250.0f;
        float m_texH    = 250.0f;

    public:
        Game();
        ~Game();   // Declared here, defined once in Game.cpp

        // Non-copyable and non-moveable to ensure unique game instance lifecycle
        Game(const Game&) = delete;
        Game& operator = (const Game&) = delete;
        Game(Game&&) = delete;
        Game& operator = (Game&&) = delete;

        void run();

    private:
        void registerHandlers();
        void update(float deltaTime);
        void render();
    };
} //namespace Qeng
