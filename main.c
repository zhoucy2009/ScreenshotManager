#include <SDL.h>
#include <stdio.h>

int main(void)
{
    int running = 1;
    SDL_Event event;
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("SDL init failed:%s\n", SDL_GetError());
        return 1;
    }
    printf("SDL init success\n");
    int window_length = 300; 
    int window_width = 1000;
    SDL_Window *window = SDL_CreateWindow("My First Window", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, window_length, window_width, 0);
    if (window == NULL)
    {
        printf("Window create failed:%s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    printf("Window create success\n");
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer == NULL)
    {
        printf("Renderer create failed:%s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    printf("Renderer create success\n");
    int rect_length = 200; 
    int rect_width = 300;
    int mid_xcor = ((window_length - rect_length)/2);
    SDL_Rect rect = {mid_xcor,100,rect_length, 400};
    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = 0;
            }
        }
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &rect);
        SDL_RenderPresent(renderer);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}