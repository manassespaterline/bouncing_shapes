#include <iostream>
#include <SDL.h>

bool init(SDL_Window*& window, SDL_Renderer*& renderer)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cerr << "Erro ao inicializar SDL: " << SDL_GetError() << std::endl;
        return false;
    }

    window = SDL_CreateWindow("Bouncing Shapes", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640, 480, SDL_WINDOW_SHOWN);
    if (!window)
    {
        std::cerr << "Erro ao criar janela: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        std::cerr << "Erro ao criar renderizador: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return false;
    }
    return true;
}


struct MovingRect
{
    SDL_Rect rect;
    float velocityX;
    float velocityY;
};

void changeDirection(MovingRect &obj)
{
    obj.rect.x += obj.velocityX;
    obj.rect.y += obj.velocityY;

    if (obj.rect.x <= 0 || obj.rect.x + 100 >= 640)
    {
        obj.velocityX = -obj.velocityX;
    }
    if (obj.rect.y <= 0 || obj.rect.y + 100 >= 480)
    {
        obj.velocityY = -obj.velocityY;
    }
}


int main()
{
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    if (!init(window, renderer))
    {
        return 1;
    }

    MovingRect rect = {{200, 200, 100, 100}, 1.0f, 1.0f};
    MovingRect otherRect = {{200, 300, 100, 100}, 2.0f, 2.0f};

    bool running = true;
    SDL_Event event;

    bool isIntangible = false;

    while (running)
    {
        while(SDL_PollEvent(&event))
        {
            SDL_Keycode key = event.key.keysym.sym;
            if (event.type == SDL_QUIT) { running = false; }

            if (event.type == SDL_KEYDOWN)
            {
                if (key == SDLK_ESCAPE) { running = false; }
                if (key == SDLK_i) { isIntangible = !isIntangible; }
            }
        }
    
        changeDirection(rect);
        changeDirection(otherRect);

        if (!isIntangible)
        {

            if (SDL_HasIntersection(&rect.rect, &otherRect.rect))
            {
                rect.velocityX = -rect.velocityX;
                rect.velocityY = -rect.velocityY;

                otherRect.velocityX = -rect.velocityX;
                otherRect.velocityY = -rect.velocityY;
            }
        }

        SDL_SetRenderDrawColor(renderer, 28, 28, 28, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 200, 20, 20, 255);
        SDL_RenderFillRect(renderer, &rect.rect);


        SDL_SetRenderDrawColor(renderer, 20, 150, 40, 255);
        SDL_RenderFillRect(renderer, &otherRect.rect);

        SDL_RenderPresent(renderer);

    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
