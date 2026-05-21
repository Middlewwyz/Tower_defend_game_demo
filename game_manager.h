#ifndef _GAME_MANAGER_H_
#define _GAME_MANAGER_H_
#include<SDL2/SDL.h>
#include<SDL2/SDL_ttf.h>
#include<SDL2/SDL_image.h>
#include<SDL2/SDL_mixer.h>
#include"manager.h"
class GameManager : public Manager<GameManager>{
friend class Manager<GameManager>;

public:
int run(int argc, char** argv)
{
    while(!Is_quit)
    {
        while(SDL_PollEvent(&event)){
        Uint64 Last_counter = SDL_GetPerformanceCounter();
        const Uint64 counter_freq = SDL_GetPerformanceFrequency();

        on_input();

        Uint64 current_counter = SDL_GetPerformanceCounter();
        double delta = (double)(current_counter - Last_counter) / static_cast<double>(counter_freq);
        Last_counter = current_counter;

        if(delta/1000.0 < 1.0 / 120.0)
            SDL_Delay(static_cast<Uint32>(1000.0 / 120.0 - delta * 1000.0));

        on_update(delta);

        SDL_SetRenderDrawColor(renderer,0,0,0,255);
        SDL_RenderClear(renderer);

        on_render();

        SDL_RenderPresent(renderer);

            if(event.type == SDL_QUIT)
                Is_quit = true;
        }
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);
    }

return 0;
}

   protected:
   GameManager(){
   init_assert(!SDL_Init(SDL_INIT_EVERYTHING),"Failed to initialize SDL2");
   init_assert(IMG_Init(IMG_INIT_PNG| IMG_INIT_PNG),"Failed to initialize SDL2_image");
   init_assert(TTF_Init() == 0,"Failed to initialize SDL2_ttf");
   init_assert(Mix_Init(MIX_INIT_OGG),"Failed to initialize SDL2_mixer");
   Mix_OpenAudio(44100,MIX_DEFAULT_FORMAT,2,2048);
   SDL_SetHint(SDL_HINT_IME_SHOW_UI,"1");

   window = SDL_CreateWindow("TD Game",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,800,600,SDL_WINDOW_SHOWN);
   init_assert(window,"Failed to create window");

   renderer = SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_TARGETTEXTURE);
   if(!renderer){
    SDL_DestroyWindow(window);
    init_assert(false,"Failed to create renderer");
   }


}
   ~GameManager(){
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    Mix_CloseAudio();
    Mix_Quit();
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
   }
   private:
   bool Is_quit = false;
   SDL_Event event;
    SDL_Window* window;
    SDL_Renderer* renderer;
private:
void init_assert(bool flag,const char* err_msg){
    if(flag)return;
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"Error",err_msg,window);
    exit(-1);
}

void on_input(){

}

void on_update(double delta){

}

void on_render(){}
   
};

#endif