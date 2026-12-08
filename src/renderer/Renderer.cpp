#include "Renderer.hpp"

#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <format>
#include <stdexcept>
#include <utility>

namespace Qeng
{

    Renderer::Renderer(const Window& window, const char* driver)
    {
        renderer_ = SDL_CreateRenderer(window.get(), driver);
        if (!renderer_)
        {
            throw std::runtime_error(
                std::format("SDL_CreateRenderer failed: {}", SDL_GetError()));
        }
    }

    Renderer::~Renderer()
    {
        SDL_DestroyRenderer(renderer_);
    }

    Renderer::Renderer(Renderer&& other) noexcept
        : renderer_{std::exchange(other.renderer_, nullptr)}
    {}

    Renderer& Renderer::operator=(Renderer&& other) noexcept
    {
        if (this != &other)
        {
            SDL_DestroyRenderer(renderer_);
            renderer_ = std::exchange(other.renderer_, nullptr);
        }
        return *this;
    }

    SDL_Renderer* Renderer::release() noexcept
    {
        return std::exchange(renderer_, nullptr);
    }

    void Renderer::reset(SDL_Renderer* renderer) noexcept
    {
        if (renderer_ != renderer)
        {
            SDL_DestroyRenderer(renderer_);
            renderer_ = renderer;
        }
    }

    void Renderer::clear(SDL_Color color)
    {
        if (!SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a))
        {
            throw std::runtime_error(
            std::format("SDL_SetRenderDrawColor failed: {}", SDL_GetError()));
        }
        if (!SDL_RenderClear(renderer_))
        {
            throw std::runtime_error(
            std::format("SDL_RenderClear failed: {}", SDL_GetError()));
        }
    }

    void Renderer::present()
    {
        if (!SDL_RenderPresent(renderer_)) {
            throw std::runtime_error(
                std::format("SDL_RenderPresent failed: {}", SDL_GetError()));
        }
    }

    // Implementation of the first mode: It elegantly delegates the task to the second variant by passing nullptr as src.
    void Renderer::draw_texture(SDL_Texture* texture, const SDL_FRect* dest)
    {
        draw_texture(texture, nullptr, dest);
    }
    // Implementation of the second mode: performs the main work using SDL
    void Renderer::draw_texture(SDL_Texture *texture, const SDL_FRect* src, const SDL_FRect *dest)
    {
        if (!SDL_RenderTexture(renderer_, texture, src, dest))
        {
            throw std::runtime_error(
                std::format("SDL_RenderTexture failed: {}", SDL_GetError()));
        }
    }

    void Renderer::draw_texture(SDL_Texture *texture, const SDL_FRect* src, const SDL_FRect *dest, SDL_FlipMode flip)
    {
        if (flip == SDL_FLIP_NONE)
            {
                if (!SDL_RenderTexture(renderer_, texture, src, dest))
                {
                    throw std::runtime_error(
                        std::format("SDL_RenderTexture failed: {}", SDL_GetError()));
                }
            }
            else
            {
                if (!SDL_RenderTextureRotated(renderer_, texture, src, dest, 0.0, nullptr, flip))
                {
                    throw std::runtime_error(
                        std::format("SDL_RenderTextureRotated failed: {}", SDL_GetError()));
                }
            }
    }

    void Renderer::fill_rect(const SDL_FRect& rect, SDL_Color color)
    {
        if (!SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a))
        {
            throw std::runtime_error(
                std::format("SDL_SetRenderDrawColor failed: {}", SDL_GetError()));
        }
        if (!SDL_RenderFillRect(renderer_, &rect))
        {
            throw std::runtime_error(
                std::format("SDL_SetRenderFillRect failed: {}", SDL_GetError()));
        }
    }

    void Renderer::set_vsync(bool enabled)
    {
        if (!SDL_SetRenderVSync(renderer_, enabled ? 1 : 0)) {
            throw std::runtime_error(
                std::format("SDL_SetRenderVSync failed: {}", SDL_GetError()));
        }
    }

    void Renderer::set_logical_size(int width, int height, SDL_RendererLogicalPresentation mode)
    {
        if (!SDL_SetRenderLogicalPresentation(
                renderer_, width, height, mode)) {
            throw std::runtime_error(
                std::format("SDL_SetRenderLogicalPresentation failed: {}", SDL_GetError()));
        }
    }

    std::pair<int, int> Renderer::output_size() const noexcept
    {
        int w = 0, h = 0;
        SDL_GetCurrentRenderOutputSize(renderer_, &w, &h);
        return {w, h};
    }
} // namespace Qeng
