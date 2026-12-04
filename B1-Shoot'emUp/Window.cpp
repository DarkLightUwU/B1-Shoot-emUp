#include "Window.h"
#include "Level.h"
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>
#include <string>
#include <vector>




using namespace shmup::core;

bool shmup::core::Window::loadBackAsset(const std::vector<std::string>& names, std::vector<SDL_Texture*>& backAssets)
{
	for (const std::string& name : names) {

		std::string path = "assets/background/zone/" + name;

		SDL_Surface* surface = SDL_LoadPNG(path.c_str());

		if (surface == nullptr) {
			return false;
		}

		SDL_Texture* texture(SDL_CreateTextureFromSurface(m_renderer, surface));

		if (texture == nullptr) {
			SDL_DestroySurface(surface);
			return false;
		}

		backAssets.push_back(texture);

		SDL_DestroySurface(surface);
	}

	return true;
}

bool shmup::core::Window::loadEntityAsset()
{
	m_boss = IMG_LoadAnimation("assets/Entity/boss2.gif");

	if (m_boss == nullptr) {
		return false;
	}

	for (int i = 0; i < m_boss->count; i++) {

		SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, m_boss->frames[i]);

		if (texture == nullptr) {
			return false;
		}

		m_textureBoss.push_back(texture);

	}

	return true;
}

float shmup::core::Window::sectionWidth() const
{
	int windowH;
	int windowW;

	float tw;
	float th;

	SDL_GetWindowSize(m_window, &windowW, &windowH);

	SDL_GetTextureSize(m_backgrounds[0], &tw, &th);

	float ratio = windowH / th;

	float widthDisplay = tw * ratio;

	return widthDisplay;
}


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

	Level level;

	if (!level.open("assets/level1.txt")) {
		return;
	}



	loadBackAsset(level.getBackgroundNames(), m_backgrounds);

	for (SDL_Texture* background : m_backgrounds)
	{
		SDL_SetTextureColorMod(background, 64, 64, 64);
	}

	loadBackAsset(level.getWallNames(), m_walls);

	loadEntityAsset();

}


Window::~Window()
{
	for (SDL_Texture* background : m_backgrounds) {
		SAFE_DELETE(background, SDL_DestroyTexture)
	}
	for (SDL_Texture* wall : m_walls) {
		SAFE_DELETE(wall, SDL_DestroyTexture)
	}
	SAFE_DELETE(m_boss, IMG_FreeAnimation);
	for (SDL_Texture* texture : m_textureBoss)
	{
		SAFE_DELETE(texture, SDL_DestroyTexture);
	}
	SAFE_DELETE(m_renderer, SDL_DestroyRenderer);
	SAFE_DELETE(m_window, SDL_DestroyWindow);
	SAFE_DELETE(m_font, TTF_CloseFont);


}

bool Window::isLoaded() const
{
	return m_window != nullptr && m_renderer != nullptr && m_font != nullptr && !m_backgrounds.empty() && !m_walls.empty() && m_backgrounds.size() == m_walls.size() && m_boss != nullptr;

}

void Window::toggleFullScreen()
{
	bool isFullScreen = SDL_GetWindowFlags(m_window) & SDL_WINDOW_FULLSCREEN;

	SDL_SetWindowFullscreen(m_window, !isFullScreen);
}

void Window::draw(std::string text) const
{
	SDL_Color White{ 255,255,255,255 };

	int windowW = 0;
	int windowH = 0;

	SDL_GetWindowSize(m_window, &windowW, &windowH);
	
	SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 255);

	SDL_RenderClear(m_renderer);

	displayBackground(m_backgrounds);

	SDL_FRect bossRect{ ((m_backgrounds.size() - 1) * sectionWidth() + (sectionWidth() * 0.75) - m_offset)/1.35, (windowH - (m_boss->h * 2)) / 2 , static_cast<float>(m_boss->w) * 2, static_cast<float>(m_boss->h) * 2 };

	SDL_RenderTexture(m_renderer, m_textureBoss[m_bossFrame], nullptr, &bossRect);

	displayBackground(m_walls);

	SDL_Surface* surface = TTF_RenderText_Blended(m_font, text.c_str(), 0, White);

	SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);

	SDL_FRect rect{ 100.0f, 100.0f, 0.0f, 0.0f };
	SDL_GetTextureSize(texture, &rect.w, &rect.h);

	SDL_RenderTexture(m_renderer, texture, nullptr, &rect);

	SDL_DestroyTexture(texture);
	SDL_DestroySurface(surface);

	SDL_RenderPresent(m_renderer);



}

float shmup::core::Window::displayBackground(std::vector<SDL_Texture*> texture) const 
{
	int windowW = 0;
	int windowH = 0;

	float textureW = 0.0f;
	float textureH = 0.0f;

	SDL_GetWindowSize(m_window, &windowW, &windowH);

	for (int i = 0; i < texture.size(); i++) {


		SDL_GetTextureSize(texture[i], &textureW, &textureH);

		float ratio = windowH / textureH;

		float screenW = textureW * ratio;
		float screenH = textureH * ratio;

		SDL_FRect rect{ i * screenW - m_offset, 0.0f, screenW, screenH };

		SDL_RenderTexture(m_renderer, texture[i], nullptr, &rect);

	}
	return windowH,windowW;
}

void shmup::core::Window::update(float seconds)
{
	if (m_offset < m_backgrounds.size() * sectionWidth() - sectionWidth()) {
		m_offset = m_offset + 20000.0f * seconds;
	}

	m_bossFrameTimer = m_bossFrameTimer + 1500.0f * seconds;

	if (m_bossFrameTimer > m_boss->delays[m_bossFrame]) 
	{
		m_bossFrameTimer = 0.0f;
		m_bossFrame++;
		if (m_bossFrame > m_boss->count - 1) {
			m_bossFrame = 0;
		}
	}

}

