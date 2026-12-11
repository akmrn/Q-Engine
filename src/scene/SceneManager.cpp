/// SceneManager.cpp
/// Implementation of scene management and transition logic.

#include "SceneManager.hpp"
#include "Scene.hpp"

namespace Qeng
{
    void SceneManager::set_scene(std::unique_ptr<Scene> scene)
    {
        // Store the new scene for deferred activation at the next safe point.
        // This prevents mid-frame corruption when set_scene is called from
        // within handle_input(), update(), or render() callbacks.
        pending_scene_ = std::move(scene);
    }

    void SceneManager::apply_pending_transition()
    {
        // Only proceed if there is a pending scene transition
        if (!pending_scene_)
        {
            return;
        }

        // Exit the current scene if one exists
        if (current_scene_)
        {
            current_scene_->on_exit();
        }

        // Replace current scene with pending scene
        current_scene_ = std::move(pending_scene_);
        pending_scene_.reset();

        // Enter the new scene
        if (current_scene_)
        {
            current_scene_->on_enter();
        }
    }

    void SceneManager::handle_input(const InputState &input)
    {
        // Delegate input handling to the active scene
        // If no scene is active, input is silently ignored
        if (current_scene_)
        {
            current_scene_ -> handle_input(input);
        }
    }

    void SceneManager::update(float deltaTime)
    {
        // Delegate fixed timestep update to the active scene
        // If no scene is active, update is skipped
        if (current_scene_)
        {
            current_scene_->update(deltaTime);
        }
    }

    void SceneManager::render(Renderer &renderer)
    {
        // Delegate rendering to the active scene
        // If no scene is active, nothing is rendered (clear screen remains)
        if (current_scene_)
        {
            current_scene_->render(renderer);
        }
    }

    bool SceneManager::has_active_scene() const noexcept
    {
        return current_scene_ != nullptr;
    }

} //namespace Qeng
