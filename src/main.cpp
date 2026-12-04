#define SDL_MAIN_USE_CALLBACKS 1
#include "Constants.h"
#include "Game.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_main.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_timer.h"

struct State {
  SDL_Window *window;
  SDL_Renderer *renderer;
  Game *game;
  Uint64 lastStep;
};

#define STEP_MS 100

SDL_AppResult SDL_AppInit(void **appState, int argc, char **argv) {
  State *st = new State();
  st->game = new Game();
  *appState = st;

  if (!SDL_Init(SDL_INIT_VIDEO)) {
    return SDL_APP_FAILURE;
  }

  if (!SDL_CreateWindowAndRenderer("My Snake Game", GAME_WIDTH, GAME_HEIGHT, 0,
                                   &st->window, &st->renderer)) {
    return SDL_APP_FAILURE;
  }

  if (!SDL_SetRenderLogicalPresentation(st->renderer, GAME_WIDTH, GAME_HEIGHT,
                                        SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
    return SDL_APP_FAILURE;
  }

  SDL_SetRenderVSync(st->renderer, 1);

  st->lastStep = SDL_GetTicks();

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appState, SDL_Event *event) {
  State *st = (State *)appState;
  switch (event->type) {
  case SDL_EVENT_QUIT:
    return SDL_APP_SUCCESS;
  case SDL_EVENT_KEY_DOWN:
    st->game->handleKeyDown(event->key);
    break;
  default:
    break;
  }

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appState) {
  State *st = (State *)appState;
  Uint64 now = SDL_GetTicks();
  if (now - st->lastStep >= STEP_MS) {
    st->game->update();
    if (st->game->processCollisions()) {
      SDL_Event quit_event;
      SDL_zero(quit_event);
      quit_event.type = SDL_EVENT_QUIT;
      if (!SDL_PushEvent(&quit_event)) {
        SDL_Log("Failed to push quit event");
      }
    }
    st->lastStep = now;
  }
  st->game->render(st->renderer);

  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appState, SDL_AppResult result) {

  if (appState != NULL) {
    State *st = (State *)appState;
    st->game->shutdown();
    SDL_DestroyRenderer(st->renderer);
    SDL_DestroyWindow(st->window);
    delete st->game;
    delete st;
  }
}