#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <chrono>
#include <iostream>
#include <string>
#include <string_view>

#include "includes/assets.hpp"
#include "includes/game.hpp"

int main(int argc, char *argv[]) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    std::cerr << SDL_GetError() << '\n';
    return 1;
  }

  TTF_Init();

  TTF_Font *f =
      TTF_OpenFont(Game::Assets::fonts[Game::Assets::JetBrainsMonoBold], 24);
  if (f == nullptr) {
    std::cerr << "Failed to load Font! Error: " << SDL_GetError() << "\n";
    return 1;
  }

  SDL_Window *window =
      SDL_CreateWindow("Speed Writer", 1280, 720, SDL_WINDOW_RESIZABLE);
  if (!window) {
    std::cerr << "Failed to create Window! Error: " << SDL_GetError() << "\n";
    return 1;
  }

  SDL_Renderer *renderer = SDL_CreateRenderer(window, nullptr);
  if (!renderer) {
    std::cerr << "Failed to create Renderer! Error: " << SDL_GetError() << "\n";
    return 1;
  }

  SDL_StartTextInput(window);

  int width, height;

  Game::Game g;

  g.generateRandomString();

  volatile bool running = true;
  SDL_Event event;

  bool lastTimeWrong = false;
  bool firstInput = true;

  std::chrono::steady_clock::time_point startTime;

  while (running) {
    // Input:

    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_EVENT_QUIT:
        running = false;
        break;
      case SDL_EVENT_KEY_DOWN:
        if (event.key.key == SDLK_ESCAPE) {
          running = false;
        }

        break;

      case SDL_EVENT_TEXT_INPUT:
        if (firstInput) {
          startTime = std::chrono::steady_clock::now();
          firstInput = false;
        }

        for (const char *c = event.text.text; *c != '\0'; ++c) {
          if (!g.isFinished())
            lastTimeWrong = !g.correctInput(*c);
        }
      }

      break;
    }
    // GameUpdates:

    // Clear Screen

    SDL_GetCurrentRenderOutputSize(renderer, &width, &height);

    SDL_RenderClear(renderer);

    // Create Surfaces and Textures

    SDL_Surface *wordSurface = TTF_RenderText_Blended(
        f, g.getCurrentWord().c_str(), 0, {255, 255, 255, 255});

    std::string s(1, g.getCurrentChar());

    SDL_Surface *currentLetterSurface = TTF_RenderText_Blended(
        f, s.c_str(), 0, Game::evaluateColor(lastTimeWrong));

    SDL_Texture *wordTexture =
        SDL_CreateTextureFromSurface(renderer, wordSurface);
    SDL_Texture *currentLetterTexture =
        SDL_CreateTextureFromSurface(renderer, currentLetterSurface);

    // Set Text destination

    SDL_FRect wordDestination{100.0f, 100.0f,
                              static_cast<float>(wordSurface->w),
                              static_cast<float>(wordSurface->h)};

    SDL_FRect letterDestination{100.0f + (g.getLetterIndex() * 12.5f), 80.0f,
                                static_cast<float>(wordSurface->w) / 3.0f,
                                static_cast<float>(wordSurface->h) / 1.5f};

    // Render Texture while the game is not finished

    if (!g.isFinished()) {
      SDL_RenderTexture(renderer, wordTexture, nullptr, &wordDestination);
      SDL_RenderTexture(renderer, currentLetterTexture, nullptr,
                        &letterDestination);
    }

    SDL_DestroySurface(wordSurface);
    SDL_DestroyTexture(wordTexture);
    SDL_DestroySurface(currentLetterSurface);
    SDL_DestroyTexture(currentLetterTexture);

    SDL_RenderPresent(renderer);
  }

  // Clear the render buffer to ensure nothing is drawn on the screen

  SDL_RenderClear(renderer);

  double elapsed{0};

  if (!firstInput) {
    auto endTime = std::chrono::steady_clock::now();
    elapsed = std::chrono::duration<double>(endTime - startTime).count();
  }

  std::string s = std::to_string(elapsed);

  SDL_Surface *timeSurface =
      TTF_RenderText_Blended(f, s.c_str(), 0, {0, 255, 255, 255});
  SDL_Texture *timeTexture =
      SDL_CreateTextureFromSurface(renderer, timeSurface);

  float w = timeTexture->w;
  float h = timeTexture->h;

  SDL_FRect middlePoint{(width - timeSurface->w) / 2.0f,
                        (height - timeTexture->h) / 2.0f, w, h};

  SDL_RenderTexture(renderer, timeTexture, nullptr, &middlePoint);

  SDL_RenderPresent(renderer);

  while (SDL_WaitEvent(&event)) { // Im not sure why this isnt yielding
    if (event.type == SDL_EVENT_QUIT)
      break;

    if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_RETURN)
      break;
  }

  SDL_DestroyTexture(timeTexture);
  SDL_DestroySurface(timeSurface);
  SDL_DestroyRenderer(renderer);

  SDL_StopTextInput(window);
  SDL_DestroyWindow(window);

  TTF_CloseFont(f);
  TTF_Quit();
  SDL_Quit();

  return 0;
}
