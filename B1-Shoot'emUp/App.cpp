#include "App.h"
#include "Window.h"
#include <iostream>
#include <SDL3/SDL.h>

namespace shmup::core {

	bool App::isLoaded() const
	{
		return m_WindowName.isLoaded();
	}

	int App::run()
	{
		if (isLoaded() != true) {
			return 1;
		}

		bool inGame = true;

		while (inGame) 
		{
			SDL_Event event;

			while (SDL_PollEvent(&event)) 
			{
				if (event.type == SDL_EVENT_QUIT) 
				{
					inGame = false;
				}
			}
		}


		return 0;
	}

}