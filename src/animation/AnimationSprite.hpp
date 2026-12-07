#pragma once

#include "Animation.hpp"
#include <memory>

namespace Qeng {

class Renderer; // Forward declaration

class AnimatedSprite {
public:
    explicit AnimatedSprite(std::shared_ptr<const Animation> animation);
    ~AnimatedSprite() = default;

    AnimatedSprite(const AnimatedSprite&) = default;
    AnimatedSprite& operator=(const AnimatedSprite&) = default;
    AnimatedSprite(AnimatedSprite&&) noexcept = default;
    AnimatedSprite& operator=(AnimatedSprite&&) noexcept = default;

    void set_animation(std::shared_ptr<const Animation> animation);
    void update(float dt);
    void render(Renderer& renderer, const SDL_FRect& dest_rect) const;

    void play() noexcept;
    void pause() noexcept;
    void stop() noexcept;
    void reset() noexcept;
    void set_speed(float speed) noexcept;

    [[nodiscard]] size_t get_current_frame_index() const noexcept;
    [[nodiscard]] bool is_playing() const noexcept;

private:
    std::shared_ptr<const Animation> m_animation;
    double m_phase = 0.0;
    size_t m_frame_index = 0;
    float m_speed = 1.0f;
    bool m_playing = true;
};

} // namespace Qeng
