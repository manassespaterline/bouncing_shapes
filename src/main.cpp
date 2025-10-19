#include <iostream>
#include <SDL.h>
#include <SDL_ttf.h>
#include <SDL_image.h>

TTF_Font* font;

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

    if (TTF_Init() < 0)
    {
        std::cout << "Erro ao inicializar SDL_ttf: " << TTF_GetError() << std::endl;
        return false;
    }

    font = TTF_OpenFont("../assets/font.ttf", 28);
    if (!font)
    {
        std::cout << "Erro ao carregar fonte: " << TTF_GetError() << std::endl;
        return false;
    }

    if (IMG_Init(IMG_INIT_PNG) == 0)
    {
        std::cout << "Erro ao inicializar SDL_image: " << IMG_GetError() << std::endl;
        return false;
    }

    return true;
}

struct Vec2 { float x, y; };

struct Rectangle
{
    Vec2 position;
    Vec2 velocity;
    int width, height;
};

void changeDirection(Rectangle &obj)
{
    obj.position.x += obj.velocity.x;
    obj.position.y += obj.velocity.y;

    if (obj.position.x <= 0 || obj.position.x + obj.width >= 640)
    {
        obj.velocity.x = -obj.velocity.x;
    }
    if (obj.position.y <= 0 || obj.position.y + obj.height >= 480)
    {
        obj.velocity.y = -obj.velocity.y;
    }
}

void writeText(SDL_Renderer* renderer, TTF_Font* font, std::string text, int x, int y)
{
        SDL_Surface* text_surface = TTF_RenderText_Solid(font, text.c_str(), {255, 255, 255, 255});
        SDL_Texture* text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);
        SDL_Rect text_rect = {x, y, text_surface->w, text_surface->h};
        SDL_RenderCopy(renderer, text_texture, NULL, &text_rect); 
}

int main()
{
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    if (!init(window, renderer))
    {
        return 1;
    }

    //MovingRect rect = {{200, 200, 100, 100}, 0.5f, 0.5f};
    //MovingRect otherRect = {{200, 300, 100, 100}, 2.0f, 2.0f};

    Rectangle r1 = {{200.0f, 200.0f}, {0.5f, 0.5f}, 100, 100};
    Rectangle r2 = {{200.0f, 300.0f}, {0.1f, 0.1f}, 100, 100};
    Rectangle i1 = {{0.0f, 0.0f}, {0.1f, 0.1f}, 64, 64};

    bool running = true;
    SDL_Event event;

    bool isIntangible = false;

    SDL_Surface* image_surface = IMG_Load("../assets/squareSkin_01.png");
    SDL_Texture* image_texture = SDL_CreateTextureFromSurface(renderer, image_surface);
    SDL_FreeSurface(image_surface);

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
    
        changeDirection(r1);
        changeDirection(r2);
        changeDirection(i1);
        
        SDL_Rect rect = {
            static_cast<int>(r1.position.x),
            static_cast<int>(r1.position.y),
            r1.width,
            r1.height
        };

        SDL_Rect otherRect = {
            static_cast<int>(r2.position.x),
            static_cast<int>(r2.position.y),
            r2.width,
            r2.height
        };
       
        SDL_Rect dstRect = {
            static_cast<int>(i1.position.x),
            static_cast<int>(i1.position.y),
            i1.width,
            i1.height
        };
        
        /*if (!isIntangible)
        {
            if (SDL_HasIntersection(&rect, &otherRect))
            {
                r1.velocity.x = -r1.velocity.x;
                r1.velocity.y = -r1.velocity.y;

                r2.velocity.x = -r2.velocity.x;
                r2.velocity.y = -r2.velocity.y;
            }
        }*/
        
        SDL_SetRenderDrawColor(renderer, 28, 28, 28, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 200, 20, 20, 255);
        SDL_RenderFillRect(renderer, &rect);

        SDL_SetRenderDrawColor(renderer, 20, 150, 40, 255);
        SDL_RenderFillRect(renderer, &otherRect);

        writeText(renderer, font, "Hello, World", r1.position.x, r1.position.y);
        writeText(renderer, font, "asdkaosdk", r2.position.x, r2.position.y);

        SDL_RenderCopy(renderer, image_texture, NULL, &dstRect);

        writeText(renderer, font, "Purple", i1.position.x, i1.position.y);

        SDL_RenderPresent(renderer);

    }

    SDL_DestroyTexture(image_texture);

    TTF_CloseFont(font);
    TTF_Quit();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
