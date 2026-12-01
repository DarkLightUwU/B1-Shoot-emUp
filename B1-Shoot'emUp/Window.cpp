#include "Window.h"
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>
#include <vector>




using namespace shmup::core;

Window::Window()
{
	SDL_Window* Window = SDL_CreateWindow("Core Digger", 1920, 900, SDL_WINDOW_FULLSCREEN);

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

	m_font = TTF_OpenFont("assets/Oxanium-regular.ttf", 48);

	if (m_font == nullptr) {
		std::cout << SDL_GetError();
	}

	std::vector<std::string> backgroundNames = {
		for (int i = 0; )
	}

	SDL_Surface* surface = SDL_LoadPNG("assets/background/zone/zone3.png");
	SDL_Surface* wall = SDL_LoadPNG("assets/background/zone/wall3.png");

	if (surface == nullptr) {
		std::cout << SDL_GetError();
	}
	else {
		m_backgrounds = SDL_CreateTextureFromSurface(m_renderer, surface);
		SDL_DestroySurface(surface);


		if (m_backgrounds == nullptr) {
			std::cout << SDL_GetError();
		}
		else {
			SDL_SetTextureColorMod(m_backgrounds, 64, 64, 64);
		}
	}

	if (wall == nullptr) {
		std::cout << SDL_GetError();
	}
	else {
		m_walls = SDL_CreateTextureFromSurface(m_renderer, wall);
		SDL_DestroySurface(wall);

		if (m_walls == nullptr) {
			std::cout << SDL_GetError();
		}
	}

}


Window::~Window()
{
	SAFE_DELETE2(m_backgrounds, SDL_DestroyTexture);
	SAFE_DELETE2(m_walls, SDL_DestroyTexture);
	SAFE_DELETE2(m_renderer, SDL_DestroyRenderer);
	SAFE_DELETE2(m_window, SDL_DestroyWindow);
	SAFE_DELETE2(m_font, TTF_CloseFont);


}

bool Window::isLoaded() const
{
	return m_window != nullptr && m_renderer != nullptr && m_font != nullptr && m_backgrounds != nullptr && m_walls != nullptr;

}

void Window::toggleFullScreen()
{
	bool isFullScreen = SDL_GetWindowFlags(m_window) & SDL_WINDOW_FULLSCREEN;

	SDL_SetWindowFullscreen(m_window, !isFullScreen);
}

void Window::draw(std::string text) const
{
	SDL_Color White{ 255,255,255,255 };


	SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 255);

	SDL_RenderClear(m_renderer);

	int windowW = 0;
	int windowH = 0;

	SDL_GetWindowSize(m_window, &windowW, &windowH);

	SDL_FRect backgroundRect{ 0.0f, 0.0f, 0.0f, 0.0f };


	SDL_GetTextureSize(m_backgrounds, &backgroundRect.w, &backgroundRect.h);

	float ratio = (windowW / backgroundRect.w);

	backgroundRect.w = backgroundRect.w * ratio;
	backgroundRect.h = backgroundRect.h * ratio;

	backgroundRect.y = (windowH - backgroundRect.h) / 2;

	SDL_RenderTexture(m_renderer, m_backgrounds, nullptr, &backgroundRect);



	SDL_RenderTexture(m_renderer, m_walls, nullptr, &backgroundRect);

	SDL_Surface* surface = TTF_RenderText_Blended(m_font, text.c_str(), 0, White);



	SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);

	SDL_FRect rect{ 100.0f, 100.0f, 0.0f, 0.0f };
	SDL_GetTextureSize(texture, &rect.w, &rect.h);

	SDL_RenderTexture(m_renderer, texture, nullptr, &rect);

	SDL_DestroyTexture(texture);
	SDL_DestroySurface(surface);

	SDL_RenderPresent(m_renderer);



}