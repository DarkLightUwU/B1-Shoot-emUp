#include <iostream>
#include <SDL3/SDL.h>

int main(int argc, char* argv[])
{
	
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		std::cout << SDL_GetError();
		return 1;
	}
	std::cout << "SDL START!";

	SDL_Window* Window = SDL_CreateWindow("Shoot",1000,960,0);

	if (Window == nullptr) {
		std::cout << SDL_GetError();
		SDL_Quit();
		return 2;
	}


	SDL_Delay(10000);

	SDL_DestroyWindow(Window);
	SDL_Quit();

	return 0;
}
