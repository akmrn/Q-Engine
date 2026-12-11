/// Game.hpp
/// Main Game class responsible for game loop, state, and subsystem orchestration.

#pragma once

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "platform/SDLContext.hpp"
#include "platform/Window.hpp"
#include "renderer/Renderer.hpp"
#include "renderer/ResourceManager.hpp"
#include "events/EventLoop.hpp"
#include "core/TimeManager.hpp"
#include "input/InputManager.hpp"
#include "scene/SceneManager.hpp"

namespace Qeng
{
    /// The main game class — owns the window, renderer, and high-level game orchestration.
    /// Delegates entity-specific logic to specialized classes (e.g., Player).
    class Game
    {
        // Core engine subsystems
        Qeng::SDLContext        m_sdl;
        Qeng::Window            m_window;
        Qeng::Renderer          m_renderer;
        Qeng::ResourceManager   m_resources;
        Qeng::EventLoop         m_eventLoop;
        Qeng::TimeManager       m_time;
        Qeng::InputManager      m_input;
        Qeng::SceneManager      m_sceneManager;

        // Window configuration
        const float m_windowWidth = 1280.0f;
        const float m_windowHeight = 720.0f;
        // Window presentaion mode
        SDL_RendererLogicalPresentation m_presentationMode = SDL_LOGICAL_PRESENTATION_LETTERBOX;

    public:
        Game();
        ~Game();   // Declared here, defined once in Game.cpp

        // Non-copyable and non-moveable to ensure unique game instance lifecycle
        Game(const Game&) = delete;
        Game& operator = (const Game&) = delete;
        Game(Game&&) = delete;
        Game& operator = (Game&&) = delete;

        /// Start and run the main game loop until quit is requested.
        void run();

    private:
        /// Register SDL event handlers for window and input events
        void registerHandlers();

        /// Initialize and activate the initial scene (gameplay scene)
        void initializeScene();
    };
} //namespace Qeng
