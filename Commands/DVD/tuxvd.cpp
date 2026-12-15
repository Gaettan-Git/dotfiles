#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_timer.h>
#define IMG_SPEED 300  //Max speed of the image, in px/sec
#define WANTED_FPS 60  //Max framerate, no use to put it > IMG_SPEED
#define WDS_height 1000 //Change the windows resolution if your computer has a smaller screen
#define WDS_width 1920
#define IMG_LENGTH 200 //Size of the square that the image take, in pixels

using namespace std;
//Creating variables for the SDL programm
SDL_Rect tuxrect;
SDL_Rect Robrect;
SDL_Window *win=NULL;
SDL_Renderer *renderer=NULL;
SDL_Surface *tux=NULL;
SDL_Texture *tux_tex=NULL;
SDL_Surface *Rob=NULL;
SDL_Texture *Rob_tex=NULL;

int main(int argc, char *argv[])
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) < 0) {
        std::cout << "Error SDL2 Initialization : " << SDL_GetError();
        return 1;
    }

    if (IMG_Init(IMG_INIT_PNG) == 0) {
        std::cout << "Error SDL2_image Initialization";
        return 2;
    }

    //the windows
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
            printf("error initializing SDL: %s\n", SDL_GetError());
    }
    win = SDL_CreateWindow("GAME",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WDS_width, WDS_height, 0);

    //The renderer
    renderer = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        std::cout << "Error renderer creation";
        return 4;
    }

    //Loading the image
    tux = IMG_Load("Tux.png");
    if(!tux)
    {
        printf("Error charging image : %s",SDL_GetError());
        return 5;
    }
    Rob = IMG_Load("Robotech.png");
    if(!Rob)
    {
        printf("Error charging image : %s",SDL_GetError());
        return 5;
    }
    //Passing it into a texture (array of pixels) because we don't have a software processing.
    tux_tex = SDL_CreateTextureFromSurface(renderer, tux);
    if (tux_tex == NULL) {
        printf("Error creating texture : %s",SDL_GetError());
        return 6;
    }
    Rob_tex = SDL_CreateTextureFromSurface(renderer, Rob);
    if (Rob_tex == NULL) {
        printf("Error creating texture : %s",SDL_GetError());
        return 6;
    }

    SDL_FreeSurface(tux);
    SDL_FreeSurface(Rob);
    //Texture are now loaded !
    //preparing the display zone, for both images
    int directionx_tux=1,directiony_tux=1;
    int directionx_Rob=-1,directiony_Rob=1;
    //For a DVD display effect, diagonal <=> y and x evolving at the same pace
    tuxrect.x=500; //Change those line to change start position
    tuxrect.y=500;
    tuxrect.w=tuxrect.h=IMG_LENGTH;
    Robrect.x=750; //Change those line to change start position
    Robrect.y=750;
    Robrect.w=Robrect.h=IMG_LENGTH;
    //Preparing the framerate
    int last_ticks = SDL_GetTicks();

    while (1) {
        if (SDL_GetTicks() - last_ticks < 1000/WANTED_FPS) {
            continue;
        }
        last_ticks = SDL_GetTicks();

        SDL_Event e;
        if (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                break;
            }
        }
        SDL_RenderClear(renderer);  //Cleanup for display

        //Posing images at current position, with calculated direction
        tuxrect.x += directionx_tux*(IMG_SPEED/WANTED_FPS);
        tuxrect.y += directiony_tux*(IMG_SPEED/WANTED_FPS);
        SDL_RenderCopy(renderer, tux_tex, NULL, &tuxrect);

        Robrect.x += directionx_Rob*(IMG_SPEED/WANTED_FPS);
        Robrect.y += directiony_Rob*(IMG_SPEED/WANTED_FPS);
        SDL_RenderCopy(renderer, Rob_tex, NULL, &Robrect);

        //Collisions with each others
        if ((tuxrect.x+tuxrect.w==Robrect.x || Robrect.x+Robrect.w==tuxrect.x) && tuxrect.y<=Robrect.y+Robrect.h && Robrect.y<=tuxrect.y+tuxrect.h){
            directionx_Rob=-directionx_Rob;
            directionx_tux=-directionx_tux;
        }
        if ((tuxrect.y+tuxrect.h==Robrect.y || Robrect.y+Robrect.h==tuxrect.y) && tuxrect.x<=Robrect.x+Robrect.w && Robrect.x<=tuxrect.x+tuxrect.w){
            directiony_Rob=-directiony_Rob;
            directiony_tux=-directiony_tux;
        }

        //Collisions with borders
        if (tuxrect.x<0 || tuxrect.x>WDS_width-tuxrect.w)
            directionx_tux=-directionx_tux;
        if (tuxrect.y<0 || tuxrect.y>WDS_height-tuxrect.h)
            directiony_tux=-directiony_tux;

        if (Robrect.x<0 || Robrect.x>WDS_width-Robrect.w)
            directionx_Rob=-directionx_Rob;
        if (Robrect.y<0 || Robrect.y>WDS_height-Robrect.h)
            directiony_Rob=-directiony_Rob;

        SDL_RenderPresent(renderer);
    }
    //Quitting the windows, cleaning resources of SDL
    SDL_DestroyTexture(tux_tex);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(win);
    IMG_Quit();
    SDL_Quit();

    return 0;
}
