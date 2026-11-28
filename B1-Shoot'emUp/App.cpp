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

		SDL_Delay(10000);


		return 0;
	}

}