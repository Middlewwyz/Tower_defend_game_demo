#define SDL_MAIN_HANDLED
#include<iostream>
#include<string>
#include<fstream>
#include<sstream>

#include"manager.h"
#include"game_manager.h"

#include<SDL2/SDL.h>
#include<SDL2/SDL_ttf.h>
#include<SDL2/SDL_image.h>
#include<SDL2/SDL_mixer.h>
#include<SDL2/SDL2_gfxPrimitives.h>

int main(int argc, char** argv){
    return GameManager::instance()->run(argc,argv);
}