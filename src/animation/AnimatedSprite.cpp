#include "AnimationSprite.hpp"
#include "../renderer/Renderer.hpp"
#include "../renderer/Texture.hpp"

#include <cmath>

namespace Qeng {

AnimatedSprite::AnimatedSprite(std::shared_ptr<const Animation> animation)
    : m_animation(std::move(animation))
{
}

void AnimatedSprite::set_animation(std::shared_ptr<const Animation> animation)
{
    if (m_animation != animation) {
        m_animation = std::move(animation);
        reset();
    }
}

void AnimatedSprite::update(float dt)
{
    if (!m_playing || !m_animation || m_animation->get_frame_count() == 0) {
        return;
    }
    if (!std::isfinite(dt) || dt <= 0.0f) {
        return;
    }

    double advance = static_cast<double>(dt) * static_cast<double>(m_speed);
    double total = m_animation->get_total_duration();
    size_t count = m_animation->get_frame_count();

    if (total <= 0.0) {
        return;
    }

    if (m_animation->is_looping()) {
        m_phase = std::fmod(m_phase + advance, total);
        if (m_phase < 0.0) {
            m_phase += total;
        }
    } else {
        m_phase += advance;
        if (m_phase >= total) {
            m_phase = total;
            m_frame_index = count - 1;
            m_playing = false;
            return;
        }
    }

    double accumulated = 0.0;
    for (size_t i = 0; i < count; ++i) {
        accumulated += static_cast<double>(m_animation->get_frame(i).duration);
        if (m_phase < accumulated || i == count - 1) {
            m_frame_index = i;
            break;
        }
    }
}

void AnimatedSprite::render(Renderer& renderer, const SDL_FRect& dest_rect) const
{
    if (!m_animation || m_animation->get_frame_count() == 0) {
        return;
    }

    const auto& frame = m_animation->get_frame(m_frame_index);
    const auto& texture = m_animation->get_texture();

    if (texture && texture->get()) {
        renderer.draw_texture(texture->get(), &frame.src_rect, &dest_rect);
    }
}

void AnimatedSprite::play() noexcept  { m_playing = true; }
void AnimatedSprite::pause() noexcept { m_playing = false; }
void AnimatedSprite::stop() noexcept  { m_playing = false; reset(); }
void AnimatedSprite::reset() noexcept { m_phase = 0.0; m_frame_index = 0; }
void AnimatedSprite::set_speed(float speed) noexcept { m_speed = speed; }
size_t AnimatedSprite::get_current_frame_index() const noexcept { return m_frame_index; }
bool AnimatedSprite::is_playing() const noexcept { return m_playing; }

} // namespace Qeng
