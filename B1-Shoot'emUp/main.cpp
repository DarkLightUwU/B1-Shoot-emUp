#include "App.h"
#include <iostream>
#include <SDL3/SDL.h>

int main(int argc, char* argv[])
{
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		std::cout << SDL_GetError();
		return 1;
	}

	int result = 0;

	{
		shmup::core::App app;
		
		result = app.run();
	}

	SDL_Quit();
	return result;
}