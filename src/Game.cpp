/// Game.cpp
#include "Game.hpp"

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_video.h>
#include <iostream>
#include <memory>

#include "scene/GameplayScene.hpp"

namespace Qeng
{
    Game::Game()
        : m_sdl(SDL_INIT_VIDEO)
        , m_window("Q-Engine", 1280, 720, SDL_WINDOW_RESIZABLE)
        , m_renderer(m_window)
        , m_resources(m_renderer)
    {
        /// Set up logical rendering resolution
        m_renderer.set_logical_size(static_cast<int>(m_windowWidth), static_cast<int>(m_windowHeight));

        /// Register input and window event handlers
        registerHandlers();

        /// Initialize and activate the initial scene
         initializeScene();

         std::cout << "Game initialized successfully \n";
    }

    // Destructor defined here; the = default in Game.hpp is removed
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

    void Game::initializeScene()
    {
        // Create and activate the gameplay scene as the initial scene
        auto gameplayScene = std::make_unique<GameplayScene>(
            m_renderer,
            m_resources,
            m_windowWidth,
            m_windowHeight
        );

        m_sceneManager.set_scene(std::move(gameplayScene));

        // Apply the transition immediately to activate the scene before the first frame
        m_sceneManager.apply_pending_transition();
    }

    void Game::run()
    {
        // Fixed timestep game loop using accumulator pattern
        // See "Fix Your Timestep" by Glenn Fiedler for detailed explanation
        while (!m_eventLoop.quit_requested()) {
            // Begin new frame and calculate elapsed time
            m_time.begin_frame(SDL_GetTicks());

            // Process SDL events (once per frame)
            // This handles window events, quit requests, and one-shot actions (ESC, F11, F9)
            m_eventLoop.poll();

            // Early exit if quit was requested during event processing
            if (m_eventLoop.quit_requested())
            {
                break;
            }

            // Sample input state once per frame (after event processing)
            // This captures the current keyboard state and maps SDL scancodes to game actions.
            // The captured state remains constant for all simulation ticks in this frame.
            m_input.sample_input();

            // Delegate input handling to the active scene(once per frame)
            // The same input state is used for all fixed ticks in this frame
            m_sceneManager.handle_input(m_input.get_state());

            // Fixed timestep simulation: may run zero, one, or multiple times per frame
            // - At 60 FPS: typically one tick per frame
            // - At 30 FPS: typically two ticks per frame
            // - At 120 FPS: one tick every two frames
            // - After long pause: capped at MAX_TICKS_PER_FRAME to prevent spiral of death
            //
            // Input behavior in multi-tick frames:
            // All ticks in this frame use the SAME input state captured above.
            // This is correct for continuous movement (held keys) and prevents
            // one-shot actions from being processed multiple times.
            while (m_time.should_tick())
            {
                const float fixedDt = m_time.get_fixed_dt();  // Always 1/60 second

                // Delegate fixed timestep update to the active scene
                m_sceneManager.update(fixedDt);

                m_time.consume_tick();
            }

            // Apply any pending scene transitions at this safe boundary
            // This occurs after all fixed ticks complete and before rendering.
            // If a scene requested a transition during handle_input() or update(),
            // it is applied here to prevent mid-frame state corruption.
            // The old scene's on_exit() and new scene's on_enter() are called here.
            m_sceneManager.apply_pending_transition();

            // Render once per frame (regardless of number of simulation ticks)
            // Clear the screen with a dark background
            m_renderer.clear(SDL_Color{30, 30, 40, 255});

            // Delegate rendering to the active scene
            m_sceneManager.render(m_renderer);

            m_renderer.present();
        }
    }

} //namespace Qeng
