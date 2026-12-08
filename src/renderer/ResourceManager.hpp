#pragma once

#include <SDL3/SDL.h>

#include <string>
#include <unordered_map>
#include <memory>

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

            // Load or get existing texture
            std::shared_ptr<Qeng::Texture> loadTexture(const std::string& path);

        private:
            Renderer& renderer_;
            std::unordered_map<std::string, std::shared_ptr<Qeng::Texture>> texture_;
    };
} //namespace Qeng
