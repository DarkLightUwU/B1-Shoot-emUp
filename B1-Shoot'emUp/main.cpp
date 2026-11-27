#include <iostream>
#include <SDL3/SDL.h>

int main(int argc, char* argv[])
{
	
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		std::cout << SDL_GetError();
		return 1;
	}

	SDL_Quit();

	return 0;
}
