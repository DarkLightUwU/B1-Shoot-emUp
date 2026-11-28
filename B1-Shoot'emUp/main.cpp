#include "App.h"
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

int main(int argc, char* argv[])
{
	int result = 0;

	{
		shmup::core::App app;
		
		result = app.run(argv[1]);
	}

	return result;
}
