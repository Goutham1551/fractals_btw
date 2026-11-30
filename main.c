#include <SDL2/SDL.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

#define WIN_WIDTH   800
#define WIN_HEIGHT  600

// complex plane boundaries
#define X_MAX 1
#define X_MIN -2.5
#define Y_MAX 1.5
#define Y_MIN -1.5

typedef struct{
    double real;
    double imag;
} Complex;

//gives the real,imaginary point of the nomral pixel in math scale
Complex get_tranlated_points(int x,int y){
    Complex c;
    c.real = X_MIN + (double)x * (X_MAX-X_MIN) / (WIN_WIDTH - 1);
    c.imag = Y_MAX - (double)y * (Y_MAX-Y_MIN) / (WIN_HEIGHT - 1);
    return c;
}

int main(){
    if(SDL_Init(SDL_INIT_VIDEO)!=0){
        printf("SDL Error : %s \n",SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Fractals_btw",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIN_WIDTH,
        WIN_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if(!window){
        printf("error creating window!!");
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED);

    clock_t st_time = clock();

    for(int x=0;x<WIN_WIDTH;x++){
        for(int y=0;y<WIN_HEIGHT;y++){
            Complex c = get_tranlated_points(x,y);
            double zx = 0;
            double zy = 0;
            
            int iter = 0;
            int max_iter = 100;
            while(zx*zx + zy*zy <= 4.0 && iter<max_iter){
                iter++;
                double temp = zx*zx - zy*zy + c.real;
                zy = 2*zx*zy + c.imag;
                zx = temp;
            }

            if(zx*zx + zy*zy <= 4.0 ){
                SDL_SetRenderDrawColor(renderer,0,0,0,255);
            } else{
                SDL_SetRenderDrawColor(renderer,255,255,255,255);
            }
            SDL_RenderDrawPoint(renderer,x,y);
        }
    }

    clock_t end_time = clock();

    double time_taken = ((double) (end_time - st_time))/CLOCKS_PER_SEC;
    printf("totla time taken for rendering is : %f\n",time_taken);
    
    SDL_RenderPresent(renderer);
    
    int running = 1;
    SDL_Event event;
    while(running){
        while(SDL_PollEvent(&event)){
            if(event.type==SDL_QUIT)
                return 0;
        }

        SDL_Delay(10);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
