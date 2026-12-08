#include "Game.hpp"

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_video.h>
#include <iostream>

namespace Qeng
{
    Game::Game()
        : m_sdl(SDL_INIT_VIDEO)
        , m_window("Q-Engine", 1280, 720, SDL_WINDOW_RESIZABLE)
        , m_renderer(m_window)
        , m_resources(m_renderer)
    {
        // Set up logical rendering resolution
        m_renderer.set_logical_size(static_cast<int>(m_windowWidth), static_cast<int>(m_windowHeight));

        // Register input and window event handlers
        registerHandlers();

        try {
            // Initialize player at center of screen
            const float initialX = (m_windowWidth - 150.0f) / 2.0f;  // Center horizontally
            const float initialY = (m_windowHeight - 150.0f) / 2.0f; // Center vertically

            m_player = std::make_unique<Player>(m_resources, initialX, initialY);

            std::cout << "Game initialized successfully\n";
        } catch (const std::exception& e) {
            std::cerr << "FATAL: Failed to initialize game: " << e.what() << "\n";
            throw; // Re-throw to prevent running with invalid state
        }
    }

    // Destructor defined ONCE here; the = default in Game.hpp is removed
    Game::~Game() = default;

    void Game::registerHandlers()
    {
        // Quit on window close or quit event
        m_eventLoop.on(SDL_EVENT_QUIT, [this](const SDL_Event&) {
            m_eventLoop.request_quit();
        });

        m_eventLoop.on(SDL_EVENT_WINDOW_CLOSE_REQUESTED, [this](const SDL_Event&) {
            m_eventLoop.request_quit();
        });

        // ESC key quits the game
        m_eventLoop.on(SDL_EVENT_KEY_DOWN, [this](const SDL_Event& e) {
            if (e.key.scancode == SDL_SCANCODE_ESCAPE) {
                m_eventLoop.request_quit();
            }
        });

        // F11 toggles fullscreen
        m_eventLoop.on(SDL_EVENT_KEY_DOWN, [this](const SDL_Event& e) {
            if (e.key.scancode == SDL_SCANCODE_F11) {
                bool isFullscreen = SDL_GetWindowFlags(m_window.get()) & SDL_WINDOW_FULLSCREEN;
                SDL_SetWindowFullscreen(m_window.get(), !isFullscreen);
            }

            // F9 toggles presentation mode (letterbox vs stretch)
            if (e.key.scancode == SDL_SCANCODE_F9) {
                if (m_presentationMode == SDL_LOGICAL_PRESENTATION_LETTERBOX) {
                    m_presentationMode = SDL_LOGICAL_PRESENTATION_STRETCH;
                } else {
                    m_presentationMode = SDL_LOGICAL_PRESENTATION_LETTERBOX;
                }
                m_renderer.set_logical_size(static_cast<int>(m_windowWidth), static_cast<int>(m_windowHeight), m_presentationMode);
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

            // Cap delta time to prevent large jumps (e.g., when window is moved or debugger pauses)
            if (deltaTime > 0.1f) {
                deltaTime = 0.1f;
            }

            m_eventLoop.poll();
            update(deltaTime);
            render();
        }
    }

    void Game::update(float deltaTime)
    {
        // Delegate input handling to player
        if (m_player) {
            m_player->handle_input();
        }

        // Delegate entity updates to player
        if (m_player) {
            m_player->update(deltaTime, m_windowWidth, m_windowHeight);
        }

        // Future: Update other game systems here (enemies, particles, physics, etc.)
    }

    void Game::render()
    {
        // Clear the screen with a dark background
        m_renderer.clear(SDL_Color{30, 30, 40, 255});

        // Delegate rendering to player
        if (m_player) {
            m_player->render(m_renderer);
        }

        // Future: Render other game entities here (enemies, UI, effects, etc.)

        m_renderer.present();
    }

} //namespace Qeng
