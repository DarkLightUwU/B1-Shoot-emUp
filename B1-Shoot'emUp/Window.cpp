#include "Window.h"
#include <iostream>
#include <SDL3/SDL.h>


namespace shmup::core {

	Window::Window()
	{
		SDL_Window* Window = SDL_CreateWindow("Shoot", 1000, 960, 0);

		if (Window == nullptr) {
			std::cout << SDL_GetError();
		}

		m_window = Window;

		if (m_window != nullptr) {
			m_renderer = SDL_CreateRenderer(m_window, nullptr);


				if (m_renderer == nullptr) {
					std::cout << SDL_GetError();
				}
		}
	}


	Window::~Window()
	{
		if (m_renderer != nullptr)
		{
			SDL_DestroyRenderer(m_renderer);
		}

		if (m_window != nullptr) 
		{
			SDL_DestroyWindow(m_window);
		}	
	}

	bool Window::isLoaded() const
	{
		return m_window != nullptr;

	}
	void Window::draw()
	{
		SDL_SetRenderDrawColor(m_renderer, 255, 0, 0, 255);

		SDL_RenderClear(m_renderer);

		SDL_SetRenderDrawColor(m_renderer, 0, 255, 0, 255);

		SDL_RenderDebugText(m_renderer, 100.0f, 100.0f, "Test");

		SDL_SetRenderScale(m_renderer,4,4);

		SDL_RenderPresent(m_renderer);

		
	}
}