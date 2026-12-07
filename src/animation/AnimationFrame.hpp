#pragma once

#include <SDL3/SDL_rect.h>

namespace Qeng {

struct AnimationFrame {
    SDL_FRect src_rect{0.0f, 0.0f, 0.0f, 0.0f};
    float duration{0.1f};
};

} // namespace Qeng
