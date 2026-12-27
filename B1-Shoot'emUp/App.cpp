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

// Main loop: delta time, events, update, draw.
int App::run()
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

				if (event.key.key == SDLK_ESCAPE) {
					inGame = false;
				}
			}

			if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
				if (event.button.button == SDL_BUTTON_LEFT) {
					m_Window.handleClick(event.button.x, event.button.y);
				}
			}

			if (event.type == SDL_EVENT_KEY_DOWN) {
				if (event.key.key == SDLK_F1) {
					m_Window.skipToBoss();
				}
			}
		}


		m_Window.update(deltaTime);
		m_Window.draw();

	}


	return 0;


}