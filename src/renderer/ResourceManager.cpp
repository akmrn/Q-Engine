#include "ResourceManager.hpp"
#include "Renderer.hpp"
#include <iostream>
#include <memory>

namespace Qeng
{
    ResourceManager::ResourceManager(Renderer& renderer)
        : renderer_(renderer)
        {}

    std::shared_ptr<Qeng::Texture> ResourceManager::loadTexture(const std::string& path)
    {
        // Check if texture is already in cache
        auto it = texture_.find(path);
        if (it != texture_.end())
        {
            return it->second;
        }

        // Load new texture
        auto texture = std::make_shared<Qeng::Texture>(renderer_.get(), path.c_str());
        texture_[path] = texture;

        return texture;
    }
} //namespace Qeng
