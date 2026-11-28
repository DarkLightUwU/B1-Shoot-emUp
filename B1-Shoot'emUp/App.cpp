#include "App.h"
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

namespace shmup::core {

	bool App::isLoaded() const
	{
		return m_WindowName.isLoaded() && m_SdlContext.isLoaded();
	}

	int App::run(std::string text)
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

			m_WindowName.draw(text);

		}


		return 0;
	}

}