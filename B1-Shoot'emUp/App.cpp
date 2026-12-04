#include "App.h"
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

using namespace shmup::core;

bool App::isLoaded() const
{
	return m_Window.isLoaded() && m_SdlContext.isLoaded();
}

int App::run(std::string text)
{
	if (isLoaded() != true) {
		return 1;
	}

	Uint64 lastTime = SDL_GetTicks();

	bool inGame = true;

	while (inGame)
	{
		SDL_Event event;

		Uint64 now = SDL_GetTicks();

		float deltaTime = (now - lastTime) / 1000.0f;

		lastTime = now;

		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
			{
				inGame = false;
			}

			if (event.type == SDL_EVENT_KEY_DOWN) {
				if (event.key.key == SDLK_F11 && !event.key.repeat) {
					m_Window.toggleFullScreen();
				}

				if (event.key.key == SDLK_ESCAPE) {
					inGame = false;
				}
			}
		}


		m_Window.update(deltaTime);
		m_Window.draw(text);

	}


	return 0;


}