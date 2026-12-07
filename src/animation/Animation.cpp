#include "Animation.hpp"
#include "../renderer/Texture.hpp"

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <cmath>
#include <utility>

namespace Qeng
{
    Animation::Animation(std::shared_ptr<Texture> texture, bool loop)
        : texture_(std::move(texture)), loop_(loop)
    {
        if (!texture_ || !texture_->get())
        {
            throw std::invalid_argument("Animation received an invalid texture.");
        }
    }

    void Animation::add_frame(const SDL_FRect &src_rect, float duration)
    {
        if (!std::isfinite(duration) || duration <= 0.0f)
        {
            throw std::out_of_range("Frame duration must be positive and finite.");
        }
        frames_.push_back(AnimationFrame{src_rect, duration});
        total_duration_ += static_cast<double>(duration);
    }

    const AnimationFrame& Animation::get_frame(size_t index) const
    {
        return frames_.at(index);
    }

    size_t Animation::get_frame_count() const noexcept
    {
        return frames_.size();
    }

    const std::shared_ptr<Texture>& Animation::get_texture() const noexcept
    {
        return texture_;
    }

    bool Animation::is_looping() const noexcept
    {
        return loop_;
    }

    double Animation::get_total_duration() const noexcept
    {
        return total_duration_;
    }

    std::shared_ptr<const Animation> Animation::create_from_grid(
        std::shared_ptr<Texture> texture,
        int frame_width,
        int frame_height,
        int columns,
        int first_frame,
        int frame_count,
        float frame_duration,
        bool loop)
    {
        if (!texture || !texture->get()) {
            throw std::invalid_argument("create_from_grid: Texture cannot be null.");
        }
        if (frame_width <= 0 || frame_height <= 0 || columns <= 0 || frame_count <= 0 || first_frame < 0) {
            throw std::invalid_argument("create_from_grid: Invalid grid dimensions or counts.");
        }
        if (!std::isfinite(frame_duration) || frame_duration <= 0.0f) {
            throw std::invalid_argument("create_from_grid: Frame duration must be positive and finite.");
        }

        float tex_w = 0.0f;
        float tex_h = 0.0f;
        if (!SDL_GetTextureSize(texture->get(), &tex_w, &tex_h)) {
            throw std::runtime_error("create_from_grid: Failed to get texture dimensions.");
        }

        Animation anim(texture, loop);

        for (int i = 0; i < frame_count; ++i) {
            int index = first_frame + i;
            int col = index % columns;
            int row = index / columns;

            float src_x = static_cast<float>(col * frame_width);
            float src_y = static_cast<float>(row * frame_height);

            if (src_x + frame_width > tex_w || src_y + frame_height > tex_h) {
                throw std::out_of_range("create_from_grid: Frame coordinates exceed texture boundaries.");
            }

            SDL_FRect src {
                src_x,
                src_y,
                static_cast<float>(frame_width),
                static_cast<float>(frame_height)
            };

            anim.add_frame(src, frame_duration);
        }

        return std::make_shared<const Animation>(std::move(anim));
    }
} //namespace Qeng
