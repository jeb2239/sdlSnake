#pragma once
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_stdinc.h"
#include <deque>
#include <utility>
constexpr float GAME_WIDTH = 800.f;
constexpr float GAME_HEIGHT = 600.f;
constexpr float BLOCK_SIZE = 20.f;
constexpr int SNAKE_WIDTH = 800.f / BLOCK_SIZE;
constexpr int SNAKE_HEIGHT = 600.f / BLOCK_SIZE;
inline SDL_FRect point_to_rect(std::pair<int, int> coords) {
  return SDL_FRect{float(coords.first) * BLOCK_SIZE,
                   float(coords.second) * BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE};
}

inline std::pair<int, int>
random_fruit(std::pair<int, int> head,
             const std::deque<std::pair<int, int>> &tail) {
  // Re-roll until the fruit lands on a cell the snake doesn't occupy
  while (true) {
    std::pair<int, int> fruit = {SDL_rand(SNAKE_WIDTH), SDL_rand(SNAKE_HEIGHT)};
    if (fruit == head) {
      continue;
    }
    bool on_tail = false;
    for (auto coord : tail) {
      if (fruit == coord) {
        on_tail = true;
        break;
      }
    }
    if (!on_tail) {
      return fruit;
    }
  }
}
