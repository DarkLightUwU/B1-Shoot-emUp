#include "Window.h"
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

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

		m_font = TTF_OpenFont("assets/Orbitron-Bold.ttf", 48);

		if (m_font == nullptr) {
			std::cout << SDL_GetError();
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

		if (m_font != nullptr) 
		{
			TTF_CloseFont(m_font);
		}

	}

	bool Window::isLoaded() const
	{
		return m_window != nullptr && m_renderer != nullptr && m_font != nullptr;

	}
	void Window::draw(std::string text)
	{
		SDL_SetRenderDrawColor(m_renderer, 255, 0, 0, 255);

		SDL_RenderClear(m_renderer);

		SDL_Color White{ 255,255,255,255 };

		SDL_Surface* surface = TTF_RenderText_Blended(m_font, text.c_str(), 0, White);

		SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);

		SDL_FRect rect{ 100.0f, 100.0f, 0.0f, 0.0f };
		SDL_GetTextureSize(texture, &rect.w, &rect.h);

		SDL_RenderTexture(m_renderer, texture, nullptr, &rect);

		SDL_DestroyTexture(texture);	
		SDL_DestroySurface(surface);

		SDL_RenderPresent(m_renderer);

		
	}
}