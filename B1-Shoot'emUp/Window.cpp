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
	}


	Window::~Window()
	{
		if (m_window != nullptr) {

			SDL_DestroyWindow(m_window);
		}
	}

	bool Window::isLoaded() const
	{
		return m_window != nullptr;

	}
}