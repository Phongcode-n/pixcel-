#include <SDL.h>
#include <SDL_image.h>
#include <iostream>
#include <vector>
#include <string>

// Hàm load texture t? file
SDL_Texture* LoadTexture(const std::string& path, SDL_Renderer* renderer) {
    SDL_Surface* surface = IMG_Load(path.c_str());
    if (!surface) {
        std::cerr << "IMG_Load Error: " << path << " -> " << IMG_GetError() << std::endl;
        return nullptr;
    }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    return texture;
}

int main(int argc, char* argv[]) {
    // Kh?i t?o SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL Init Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    // Kh?i t?o SDL_image (h? tr? PNG)
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        std::cerr << "SDL_image Init Error: " << IMG_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    // T?o c?a s?
    SDL_Window* window = SDL_CreateWindow("PixcelGuard Asset Test",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1000, 700, SDL_WINDOW_SHOWN);

    if (!window) {
        std::cerr << "SDL CreateWindow Error: " << SDL_GetError() << std::endl;
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // Danh sách file asset
    std::vector<std::string> files = {
        "assets/BT.png",
        "assets/KD.png",
        "assets/KHOI.png",
        "assets/NAM.png",
        "assets/ND.png",
        "assets/NV.png",
        "assets/OC.png",
        "assets/Xu.png",
        "assets/XR.png"
    };

    // Load t?t c? texture
    std::vector<SDL_Texture*> textures;
    for (auto& f : files) {
        SDL_Texture* tex = LoadTexture(f, renderer);
        if (tex) {
            textures.push_back(tex);
        }
    }

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // V? t?t c? asset (s?p x?p theo hàng ngang)
        int x = 50;
        int y = 50;
        for (auto tex : textures) {
            SDL_Rect dst = { x, y, 100, 100 };
            SDL_RenderCopy(renderer, tex, NULL, &dst);
            x += 120; // cách nhau 120px
            if (x > 900) {
                x = 50;
                y += 120;
            }
        }

        SDL_RenderPresent(renderer);
    }

    // D?n d?p
    for (auto tex : textures) {
        SDL_DestroyTexture(tex);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}

