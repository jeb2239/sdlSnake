#include "Game.h"
#include "Constants.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include <deque>

Game::Game() {
  // Initialize game state
  snake.head = {SNAKE_WIDTH / 2, SNAKE_HEIGHT / 2};
  snake.tail.push_back({snake.head.first + 1, snake.head.second});
  snake.tail.push_back({snake.head.first + 2, snake.head.second});
  snake.direction = {-1, 0};
  fruit = random_fruit(snake.head, snake.tail);
}

void Game::update() {
  // Update game logic
  snake.tail.push_front(snake.head);
  snake.head = {snake.head.first + snake.direction.first,
                snake.head.second + snake.direction.second};
  if (snake.extend) {
    snake.extend = false;
  } else {
    snake.tail.pop_back();
  }
}

bool Game::processCollisions() {
  for (auto coord : snake.tail) {
    if (snake.head == coord) {
      return true;
    }
  }

  if (snake.head.first >= SNAKE_WIDTH || snake.head.first < 0) {
    return true;
  }

  if (snake.head.second >= SNAKE_HEIGHT || snake.head.second < 0) {
    return true;
  }

  if (snake.head == fruit) {
    fruit = random_fruit(snake.head, snake.tail);
    snake.extend = true;
    return false;
  }

  return false;
}

void Game::handleKeyDown(SDL_KeyboardEvent key) {
  switch (key.key) {
  case SDLK_W:
    if (snake.direction.second != 1) {
      snake.direction = {0, -1};
    }
    break;
  case SDLK_A:
    if (snake.direction.first != 1) {
      snake.direction = {-1, 0};
    }
    break;
  case SDLK_S:
    if (snake.direction.second != -1) {
      snake.direction = {0, 1};
    }
    break;
  case SDLK_D:
    if (snake.direction.first != -1) {
      snake.direction = {1, 0};
    }
    break;
  default:
    break;
  }

  return;
}

void Game::render(SDL_Renderer *renderer) {
  // Render game state
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
  SDL_RenderClear(renderer);
  SDL_FRect head_rec = point_to_rect(snake.head);

  SDL_SetRenderDrawColor(renderer, 0, 255, 0, SDL_ALPHA_OPAQUE);
  SDL_RenderFillRect(renderer, &head_rec);

  SDL_SetRenderDrawColor(renderer, 0, 0, 255, SDL_ALPHA_OPAQUE);

  for (auto block : snake.tail) {
    auto tail_rec = point_to_rect(block);
    SDL_RenderFillRect(renderer, &tail_rec);
  }

  SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
  auto fruit_rec = point_to_rect(fruit);
  SDL_RenderFillRect(renderer, &fruit_rec);
  SDL_RenderPresent(renderer);
}

void Game::shutdown() {}