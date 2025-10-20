#define SDL_MAIN_HANDLED
#include <iostream>
#include <SDL.h>
#include <SDL_ttf.h>
#include <fstream>
#include <vector>

struct Vec2 { float x, y; };

struct Rectangle
{
    Vec2 position;
    Vec2 velocity;
    int width, height;
    SDL_Color color;
    std::string text;
};

TTF_Font* font;
std::vector<Rectangle> rectangles;

struct Config
{
    int winW, winH;
    std::string fontPath;
};

Config loadFromFile(const std::string& filename)
{
    Config cfg;
    std::ifstream fin(filename);
    std::string id;

    std::string text;
    float x, y, velX, velY;
    int r, g, b, a, w, h;

    while (fin >> id)
    {
        if (id == "Window") { fin >> cfg.winW >> cfg.winH; }
        
        else if (id == "Font") { fin >> cfg.fontPath; }

        else if (id == "Rectangle")
        {
            fin >> text >> x >> y >> velX >> velY >> r >> g >> b >> a >> w >> h;
            rectangles.push_back({{x, y}, {velX, velY}, w, h, {(Uint8)r, (Uint8)g, (Uint8)b, (Uint8)a}, text});
        }
    }

    return cfg;
}

bool init(SDL_Window*& window, SDL_Renderer*& renderer, int w, int h, std::string fontPath)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cerr << "Erro ao inicializar SDL: " << SDL_GetError() << std::endl;
        return false;
    }

    window = SDL_CreateWindow("Bouncing Shapes", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, SDL_WINDOW_SHOWN);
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

    font = TTF_OpenFont(fontPath.c_str(), 28);
    if (!font)
    {
        std::cout << "Erro ao carregar fonte: " << TTF_GetError() << std::endl;
        return false;
    }

    return true;
}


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

        SDL_FreeSurface(text_surface);
        SDL_DestroyTexture(text_texture);
}

int main()
{
    Config config = loadFromFile("../assets/config.txt");

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    if (!init(window, renderer, config.winW, config.winH, config.fontPath))
    {
        return 1;
    }

    bool running = true;
    SDL_Event event;

    while (running)
    {
        while(SDL_PollEvent(&event))
        {
            SDL_Keycode key = event.key.keysym.sym;
            if (event.type == SDL_QUIT) { running = false; }

            if (event.type == SDL_KEYDOWN)
            {
                if (key == SDLK_ESCAPE) { running = false; }
            }
        }
    
        
        SDL_SetRenderDrawColor(renderer, 28, 28, 28, 255);
        SDL_RenderClear(renderer);

        for (auto& rect : rectangles)
        {
            changeDirection(rect);
            SDL_Rect r = {(int)rect.position.x, (int)rect.position.y, rect.width, rect.height};
            SDL_SetRenderDrawColor(renderer, rect.color.r, rect.color.g, rect.color.b, rect.color.a);
            SDL_RenderFillRect(renderer, &r);

            writeText(renderer, font, rect.text, rect.position.x, rect.position.y - 20);
        }
        SDL_RenderPresent(renderer);

    }


    TTF_CloseFont(font);
    TTF_Quit();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
