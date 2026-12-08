#include "AnimatedSprite.hpp"
#include "../renderer/Renderer.hpp"
#include "../renderer/Texture.hpp"

#include <SDL3/SDL_log.h>

namespace Qeng {

void AnimatedSprite::add_animation(std::string name, std::shared_ptr<const Animation> animation) {
    if (!animation) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,
                    "AnimatedSprite::add_animation: Attempted to add null animation '%s'",
                    name.c_str());
        return;
    }

    m_animations[std::move(name)] = std::move(animation);
}

bool AnimatedSprite::play(const std::string& name, bool restart) {
    // Check if the requested animation exists
    auto it = m_animations.find(name);
    if (it == m_animations.end()) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,
                    "AnimatedSprite::play: Animation '%s' not found",
                    name.c_str());
        return false;
    }

    // Check if we're switching to a different animation
    const bool animation_changed = (m_current_animation_name != name);

    // If we're already playing this animation and restart is false, do nothing
    if (!animation_changed && !restart && m_playing) {
        return true;
    }

    // Switch to the new animation
    m_current_animation_name = name;
    m_current_animation = it->second;

    // Reset playback state if switching animations or restart is requested
    if (animation_changed || restart) {
        m_phase = 0.0;
        m_frame_index = 0;
    }

    // Start playing
    m_playing = true;

    return true;
}

bool AnimatedSprite::play() noexcept {
    m_playing = true;
    return true;
}

bool AnimatedSprite::pause() noexcept {
    m_playing = false;
    return true;
}

bool AnimatedSprite::stop() noexcept {
    m_playing = false;
    m_phase = 0.0;
    m_frame_index = 0;
    return true;
}

bool AnimatedSprite::reset() noexcept {
    m_phase = 0.0;
    m_frame_index = 0;
    return true;
}

void AnimatedSprite::set_speed(float speed) noexcept {
    m_speed = speed;
}

void AnimatedSprite::update(float dt) {
    // No animation loaded or not playing
    if (!m_current_animation || !m_playing) {
        return;
    }

    const size_t frame_count = m_current_animation->get_frame_count();
    if (frame_count == 0) {
        return;
    }

    // Advance the animation phase
    m_phase += static_cast<double>(dt * m_speed);

    const double total_duration = m_current_animation->get_total_duration();
    const bool is_looping = m_current_animation->is_looping();

    // Handle animation completion
    if (m_phase >= total_duration) {
        if (is_looping) {
            // Loop: wrap the phase back to the beginning
            while (m_phase >= total_duration && total_duration > 0.0) {
                m_phase -= total_duration;
            }
        } else {
            // Non-looping: clamp to the last frame and stop
            m_phase = total_duration;
            m_frame_index = frame_count - 1;
            m_playing = false;
            return;
        }
    }

    // Determine which frame to display based on current phase
    double accumulated_time = 0.0;
    for (size_t i = 0; i < frame_count; ++i) {
        const auto& frame = m_current_animation->get_frame(i);
        accumulated_time += frame.duration;

        if (m_phase < accumulated_time) {
            m_frame_index = i;
            return;
        }
    }

    // Fallback: show the last frame (shouldn't normally reach here)
    m_frame_index = frame_count - 1;
}

void AnimatedSprite::render(Renderer& renderer, const SDL_FRect& dest_rect) const {
    // No animation loaded
    if (!m_current_animation) {
        return;
    }

    const size_t frame_count = m_current_animation->get_frame_count();
    if (frame_count == 0 || m_frame_index >= frame_count) {
        return;
    }

    // Get the current frame and its source rectangle
    const auto& frame = m_current_animation->get_frame(m_frame_index);
    const auto& texture = m_current_animation->get_texture();

    if (!texture || !texture->get()) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,
                    "AnimatedSprite::render: Invalid texture for animation '%s'",
                    m_current_animation_name.c_str());
        return;
    }

    // Render the frame
    renderer.draw_texture(texture->get(), &frame.src_rect, &dest_rect, m_flipMode);
}

size_t AnimatedSprite::get_current_frame_index() const noexcept {
    return m_frame_index;
}

bool AnimatedSprite::is_playing() const noexcept {
    return m_playing;
}

const std::string& AnimatedSprite::get_current_animation_name() const noexcept {
    return m_current_animation_name;
}

bool AnimatedSprite::has_animation(const std::string& name) const noexcept {
    return m_animations.find(name) != m_animations.end();
}

size_t AnimatedSprite::get_animation_count() const noexcept {
    return m_animations.size();
}

} // namespace Qeng
