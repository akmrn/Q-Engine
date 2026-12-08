#pragma once

#include <SDL3/SDL.h>

#include <string>
#include <unordered_map>
#include <memory>
#include <optional>

#include "Texture.hpp"

namespace Qeng
{
    class Renderer;

    class ResourceManager
    {
        public:
            ResourceManager(Renderer& renderer);
            ~ResourceManager() = default;

            // Prevent copying
            ResourceManager(const ResourceManager&) = delete;
            ResourceManager& operator = (const ResourceManager&) = delete;

            // Set global default filter mode for newly loaded textures
            void set_default_filter(TextureFilter filter) noexcept { m_defaultFilter = filter; }
            [[nodiscard]] TextureFilter get_default_filter() const noexcept { return m_defaultFilter; }

            // Load or get existing texture. If filter is not specified, m_defaultFilter is used.
                    std::shared_ptr<Qeng::Texture> loadTexture(
                        const std::string& path,
                        std::optional<TextureFilter> filter = std::nullopt
                    );

        private:
            Renderer& renderer_;
            TextureFilter m_defaultFilter = TextureFilter::Nearest; // Default to pixel-art
            std::unordered_map<std::string, std::shared_ptr<Qeng::Texture>> texture_;
    };
} //namespace Qeng
