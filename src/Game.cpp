#include "Game.hpp"

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_video.h>

#include <memory>      // Required for std::make_unique
#include <iostream>
#include <algorithm>   // Required for std::clamp

namespace Qeng
{
    Game::Game()
        : m_sdl(SDL_INIT_VIDEO)
        , m_window("My Game", 1280, 720, SDL_WINDOW_RESIZABLE)
        , m_renderer(m_window)
        , m_resources(m_renderer)
    {
        m_renderer.set_logical_size(1280, 720);

        registerHandlers();

        try {
            auto sheet = m_resources.loadTexture("../Q-Engine/assets/images/player.png");
            auto anim = Qeng::Animation::create_from_grid(sheet, 150, 150, 8, 0, 8, 0.125f, true);
            m_playersprite = std::make_shared<AnimatedSprite>(anim);
        } catch (const std::exception& e) {
            std::cerr << "Note: using fallback texture, animated sprite disabled: " << e.what() << '\n';
            m_playersprite.reset();
        }
    }

    // Destructor defined ONCE here; the = default in Game.hpp is removed
    Game::~Game() = default;

    void Game::registerHandlers()
    {
        m_eventLoop.on(SDL_EVENT_QUIT, [this](const SDL_Event&) {
            m_eventLoop.request_quit();
        });

        m_eventLoop.on(SDL_EVENT_WINDOW_CLOSE_REQUESTED, [this](const SDL_Event&) {
            m_eventLoop.request_quit();
        });

        m_eventLoop.on(SDL_EVENT_KEY_DOWN, [this](const SDL_Event& e) {
            if (e.key.scancode == SDL_SCANCODE_ESCAPE)
                m_eventLoop.request_quit();
        });

        m_eventLoop.on(SDL_EVENT_KEY_DOWN, [this](const SDL_Event& e) {
            if (e.key.scancode == SDL_SCANCODE_F11)
            {
                bool isFullscreen = SDL_GetWindowFlags(m_window.get()) & SDL_WINDOW_FULLSCREEN;
                SDL_SetWindowFullscreen(m_window.get(), !isFullscreen);
            }

            if (e.key.scancode == SDL_SCANCODE_F9)
            {
                if (m_presentationMode == SDL_LOGICAL_PRESENTATION_LETTERBOX) {
                    m_presentationMode = SDL_LOGICAL_PRESENTATION_STRETCH;
                } else {
                    m_presentationMode = SDL_LOGICAL_PRESENTATION_LETTERBOX;
                }
                m_renderer.set_logical_size(1280, 720, m_presentationMode);
            }
        });
    }

    void Game::run()
    {
        Uint64 lastTicks = SDL_GetTicks();

        while (!m_eventLoop.quit_requested()) {
            Uint64 currentTicks = SDL_GetTicks();
            float deltaTime = (currentTicks - lastTicks) / 1000.0f;
            lastTicks = currentTicks;

            // Cap delta time to prevent large jumps when the window is moved
            if (deltaTime > 0.1f) deltaTime = 0.1f;

            m_eventLoop.poll();
            update(deltaTime);
            render();
        }
    }

    void Game::update(float deltaTime)
    {
        const bool* keys = SDL_GetKeyboardState(nullptr);
        float speed = 300.0f; // pixels per second

        if (keys[SDL_SCANCODE_LEFT])  m_playerX -= speed * deltaTime;
        if (keys[SDL_SCANCODE_RIGHT]) m_playerX += speed * deltaTime;
        if (keys[SDL_SCANCODE_UP])    m_playerY -= speed * deltaTime;
        if (keys[SDL_SCANCODE_DOWN])  m_playerY += speed * deltaTime;

        // Boundary check to keep the player inside the 800x600 window
        m_playerX = std::clamp(m_playerX, 0.0f, 1280.0f - m_texW);
        m_playerY = std::clamp(m_playerY, 0.0f, 720.0f - m_texH);

        if (m_playersprite) { m_playersprite->update(deltaTime); }
    }

    void Game::render()
    {
        m_renderer.clear(SDL_Color{30, 30, 30, 255});

        SDL_FRect dest = {m_playerX, m_playerY, m_texW, m_texH};

        if (m_playersprite) {
            m_playersprite->render(m_renderer, dest);
        } else if (m_texture) {
          m_renderer.draw_texture(m_texture->get(), &dest);
        } else {
            m_renderer.fill_rect(dest, SDL_Color{255, 255, 255, 255});
        }

        m_renderer.present();
    }
} //namespace Qeng
