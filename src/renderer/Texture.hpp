#pragma once

#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>
#include <stdexcept>
#include <format>

namespace Qeng
{
    // Strong-typed enum wrapper over SDL_ScaleMode for engine safety and clarity
        enum class TextureFilter {
            Nearest = SDL_SCALEMODE_NEAREST, // Crisp pixels (Pixel Art)
            Linear  = SDL_SCALEMODE_LINEAR   // Smooth interpolation (HD 2D)
        };

    // Automatically destroys the texture when it goes out of scope (RAII)
    class Texture {

        public:
            // Constructor accepting texture filter mode (defaults to Nearest for pixel art engines)
            Texture(SDL_Renderer* renderer, const char* path, TextureFilter filter = TextureFilter::Nearest)
                : m_handle(IMG_LoadTexture(renderer, path))
            {
                // SDL3_image uses SDL_GetError(), not IMG_GetError()
                if (!m_handle) {
                    throw std::runtime_error(SDL_GetError());
                }

                // Apply initial texture filtering mode
                set_filter(filter);
            }

            ~Texture() {
                if (m_handle) {
                    SDL_DestroyTexture(m_handle);
                }
            }

            Texture(const Texture&) = delete;
            Texture& operator=(const Texture&) = delete;

            Texture(Texture&& other) noexcept : m_handle(other.m_handle) {
                other.m_handle = nullptr;
            }

            Texture& operator=(Texture&& other) noexcept {
                if (this != &other) {
                    if (m_handle) SDL_DestroyTexture(m_handle);
                    m_handle = other.m_handle;
                    other.m_handle = nullptr;
                }
                return *this;
            }

            [[nodiscard]] SDL_Texture* get() const noexcept { return m_handle; }

            // Set scaling mode at runtime
            void set_filter(TextureFilter filter) {
                if (m_handle) {
                    SDL_SetTextureScaleMode(m_handle, static_cast<SDL_ScaleMode>(filter));
                }
            }

            // Query current scale mode
            [[nodiscard]] TextureFilter get_filter() const {
                if (!m_handle) return TextureFilter::Nearest;
                SDL_ScaleMode mode = SDL_SCALEMODE_NEAREST;
                SDL_GetTextureScaleMode(m_handle, &mode);
                return static_cast<TextureFilter>(mode);
            }

        private:
            SDL_Texture* m_handle = nullptr;
    };
} //namespace Qeng
