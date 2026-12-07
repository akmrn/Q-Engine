#pragma once

#include "AnimationFrame.hpp"

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <vector>
#include <memory>
#include <cstdint>

namespace Qeng
{
    class Texture;

    class Animation
    {
        public:
            Animation(std::shared_ptr<Texture> texture, bool loop = true);
            ~Animation() = default;

            Animation(const Animation&) = default;
            Animation& operator=(const Animation&) = default;
            Animation(Animation&&) noexcept = default;
            Animation& operator=(Animation&&) noexcept = default;

            static std::shared_ptr<const Animation> create_from_grid(
              std::shared_ptr<Texture> texture,
              int frame_width,
              int frame_height,
              int columns,
              int first_frame,
              int frame_count,
              float frame_duration,
              bool loop = true
            );

            void add_frame(const SDL_FRect& src_rect, float duration);

            [[nodiscard]] const AnimationFrame& get_frame(size_t index) const;
            [[nodiscard]] size_t get_frame_count() const noexcept;
            [[nodiscard]] const std::shared_ptr<Texture>& get_texture() const noexcept;
            [[nodiscard]] bool is_looping() const noexcept;
            [[nodiscard]] double get_total_duration() const noexcept;

        private:
            std::shared_ptr<Texture> texture_;
            std::vector<AnimationFrame> frames_;
            double total_duration_ = 0.0;
            bool loop_;
    };

} //namespace Qeng
