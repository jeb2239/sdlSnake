#pragma once

#include "SDL3/SDL_events.h"
#include "SDL3/SDL_render.h"
#include "Snake.h"

class Game {
    public:
        Game();

        void update();

        void render(SDL_Renderer*);

        void shutdown();

        void handleKeyDown(SDL_KeyboardEvent);

        bool processCollisions();

    private:
        Snake snake;
        std::pair<int,int> fruit;

};