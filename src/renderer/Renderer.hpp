#pragma once

#include <SDL3/SDL.h>

#include "../platform/Window.hpp"

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <utility>

namespace Qeng
{

    /// RAII owner of an SDL_Renderer.
    /// The window must outlive the renderer (Renderer keeps only a raw handle).
    class Renderer
    {
        public:
            /// `driver` may be nullptr to let SDL pick the best backend.
            explicit Renderer(const Window& window, const char* driver = nullptr);
            ~Renderer();

            Renderer(const Renderer&)            = delete;
            Renderer& operator=(const Renderer&) = delete;

            Renderer(Renderer&&) noexcept;
            Renderer& operator=(Renderer&&) noexcept;

            [[nodiscard]] SDL_Renderer* get() const noexcept { return renderer_; }
            explicit operator bool() const noexcept { return renderer_ != nullptr; }

            [[nodiscard]] SDL_Renderer* release() noexcept;
            void reset(SDL_Renderer* renderer = nullptr) noexcept;

            /// Set draw color, Clear the back buffer.
            void clear(SDL_Color color);
            /// Flip the back buffer to the screen.
            void present();

            // First mode: draw the entire image (without cropping)
            void draw_texture(SDL_Texture* texture, const SDL_FRect* dest);
            // Second mode: Drawing with frame cropping (for animation)
            void draw_texture(SDL_Texture* texture, const SDL_FRect* src, const SDL_FRect* dest);
            // Third mode: Drawing with frame cropping and flipping
            void draw_texture(SDL_Texture* texture, const SDL_FRect* src, const SDL_FRect* dest, SDL_FlipMode flip);

            void fill_rect(const SDL_FRect& rect, SDL_Color color);

            void set_vsync(bool enabled);
            void set_logical_size(int width, int height, SDL_RendererLogicalPresentation mode = SDL_LOGICAL_PRESENTATION_LETTERBOX);
            [[nodiscard]] std::pair<int, int> output_size() const noexcept;

        private:
            SDL_Renderer* renderer_ = nullptr;
    };

} // namespace Qeng
