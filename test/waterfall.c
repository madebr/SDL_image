#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#define FRAMETIME 40

static void cycle_right(SDL_Palette *palette, int start, int size)
{
    SDL_Color local_palette[256];
    SDL_assert(start >= 0 && size >= 0 && start + size <= palette->ncolors && start + size <= (int)SDL_arraysize(local_palette));
    local_palette[0] = palette->colors[start + size - 1];
    SDL_memcpy(&local_palette[1], &palette->colors[start], (size - 1) * sizeof(SDL_Color));
    SDL_SetPaletteColors(palette, local_palette, start, size);
}

int main()
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed (%s)", SDL_GetError());
        return 1;
    }

    SDL_Surface *waterfall = IMG_Load("waterfall.gif");
    if (!waterfall) {
        SDL_Log("Failed to load waterfall.gif (%s)", SDL_GetError());
        return 1;

    }
    if (waterfall->format != SDL_PIXELFORMAT_INDEX8) {
        SDL_Log("waterfall.gif's format must be %s, but is %s", SDL_GetPixelFormatName(SDL_PIXELFORMAT_INDEX8), SDL_GetPixelFormatName(waterfall->format));
        return 1;
    }
    SDL_Palette *waterfall_palette = SDL_GetSurfacePalette(waterfall);
    if (!waterfall_palette || waterfall_palette->ncolors != 32) {
        SDL_Log("Palette of waterfall must contain 32 colors, but have %d", waterfall_palette ? waterfall_palette->ncolors : -1);
        return 1;
    }
    for (int i = 0; i < waterfall_palette->ncolors; i++) {
        SDL_Log("pal[%2d] = %3d %3d %3d %3d", i, waterfall_palette->colors[i].r, waterfall_palette->colors[i].g, waterfall_palette->colors[i].b, waterfall_palette->colors[i].a);
    }

    SDL_Window *window;
    SDL_Renderer *renderer;
    if (!SDL_CreateWindowAndRenderer("Waterfall", 640, 480, 0, &window, &renderer)) {
        SDL_Log("SDL_CreateWindowAndRenderer failed (%s)", SDL_GetError());
        return 1;
    }

    SDL_Texture *waterfall_texture = SDL_CreateTextureFromSurface(renderer, waterfall);
    if (!waterfall_texture) {
        SDL_Log("SDL_CreateTextureFromSurface failed (%s)", SDL_GetError());
    }
    SDL_assert(SDL_GetTexturePalette(waterfall_texture) == waterfall_palette);

    Uint64 next_change = SDL_GetTicks() + FRAMETIME;
    while (true) {
        SDL_Event event;
        bool running = true;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
                break;
            }
        }
        if (!running) {
            break;
        }

        Uint64 now = SDL_GetTicks();
        if (now >= next_change) {
            cycle_right(waterfall_palette, 8, 8);
            cycle_right(waterfall_palette, 28, 4);
            next_change += FRAMETIME;
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);

        SDL_FRect dest = {
            0, 0, 640, 480 - 80
        };

        SDL_RenderTexture(renderer, waterfall_texture, NULL, &dest);

        for (int i = 0; i < 32; i++) {
            SDL_SetRenderDrawColor(renderer, waterfall_palette->colors[i].r, waterfall_palette->colors[i].g, waterfall_palette->colors[i].b, SDL_ALPHA_OPAQUE);

            float w = (640 / 16);
            SDL_FRect r = {
                w * (i % 16),
                400 + 40 *(i / 16),
                w,
                40
            };
            SDL_RenderFillRect(renderer, &r);
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroySurface(waterfall);
    SDL_DestroyTexture(waterfall_texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
