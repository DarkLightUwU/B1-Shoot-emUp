#include "Menu.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <iostream>

using namespace shmup::game;

bool shmup::game::Menu::isInside(SDL_FRect rect, float x,float y) const
{
	return x >= rect.x && y >= rect.y && x <= rect.x + rect.w && y <= rect.y + rect.h;
}

void shmup::game::Menu::drawStartRect(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight) const
{
	SDL_FRect startRect(valueStartRect(windowWidth,windowHeight));

	SDL_RenderTexture(renderer, m_buttonTexture, nullptr, &startRect);

	SDL_Surface* surfaceStart = TTF_RenderText_Blended(font, "Start", 0, SDL_Color{ 255,255,255,255 });

	if (surfaceStart == nullptr) return;

	SDL_Texture* textureStart = SDL_CreateTextureFromSurface(renderer, surfaceStart);

	if (textureStart == nullptr) {
		SDL_DestroySurface(surfaceStart);
		return;
	}

	float textStartW = 0.0f;
	float textStartH = 0.0f;
	SDL_GetTextureSize(textureStart, &textStartW, &textStartH);

	SDL_FRect textStartRect{ startRect.x + (startRect.w - textStartW) / 2.0f, startRect.y + (startRect.h - textStartH) / 2.0f, textStartW, textStartH };

	SDL_RenderTexture(renderer, textureStart, nullptr, &textStartRect);

	SDL_DestroyTexture(textureStart);
	SDL_DestroySurface(surfaceStart);
}

void shmup::game::Menu::drawExitRect(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight) const
{
	SDL_FRect exitRect(valueExitRect(windowWidth,windowHeight));

	SDL_RenderTexture(renderer, m_buttonTexture, nullptr, &exitRect);

	SDL_Surface* surfaceExit = TTF_RenderText_Blended(font, "Exit", 0, SDL_Color{ 255,255,255,255 });

	if (surfaceExit == nullptr) return;

	SDL_Texture* textureExit = SDL_CreateTextureFromSurface(renderer, surfaceExit);

	if (textureExit == nullptr) {
		SDL_DestroySurface(surfaceExit);
		return;
	}

	float textExitW = 0.0f;
	float textExitH = 0.0f;

	SDL_GetTextureSize(textureExit, &textExitW, &textExitH);

	SDL_FRect textExitRect{ exitRect.x + (exitRect.w - textExitW) / 2.0f, exitRect.y + (exitRect.h - textExitH) / 2.0f, textExitW, textExitH };

	SDL_RenderTexture(renderer, textureExit, nullptr, &textExitRect);

	SDL_DestroySurface(surfaceExit);
	SDL_DestroyTexture(textureExit);
}



Menu::Menu(SDL_Renderer* renderer)
{


	m_texture = loadTexture(renderer, "assets/background/menu/menu.png");

	if (m_texture == nullptr) {
		std::cout << SDL_GetError();
		return;
	}

	m_victoryTexture = loadTexture(renderer, "assets/background/menu/victory.png");
	if (m_victoryTexture == nullptr) {
		std::cout << SDL_GetError();
		return;
	}

	m_gameOverTexture = loadTexture(renderer, "assets/background/menu/gameover.png");
	if (m_gameOverTexture == nullptr) {
		std::cout << SDL_GetError();
		return;
	}

	m_buttonTexture = loadTexture(renderer, "assets/background/menu/button.png");
	if (m_buttonTexture == nullptr) {
		std::cout << SDL_GetError();
		return;
	}

}

Menu::~Menu()
{
	if (m_texture != nullptr) {
		SDL_DestroyTexture(m_texture);
		m_texture = nullptr;
	}

	if (m_victoryTexture != nullptr) {
		SDL_DestroyTexture(m_victoryTexture);
		m_victoryTexture = nullptr;
	}

	if (m_gameOverTexture != nullptr) {
		SDL_DestroyTexture(m_gameOverTexture);
		m_gameOverTexture = nullptr;
	}

	if (m_buttonTexture != nullptr) {
		SDL_DestroyTexture(m_buttonTexture);
		m_buttonTexture = nullptr;
	}
}

SDL_FRect Menu::valueStartRect(float windowWidth, float windowHeight) const
{
	
	return { windowWidth * 0.4f, windowHeight * 0.55f, windowWidth * 0.2f, windowHeight * 0.1f };
	
}

SDL_FRect shmup::game::Menu::valueExitRect(float windowWidth, float windowHeight) const
{
	return { windowWidth * 0.4f ,windowHeight * 0.7f ,windowWidth * 0.2f ,windowHeight * 0.1f };
}

void Menu::draw(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight) const
{
	
	if (m_texture == nullptr) {
		return;
	}

	float textureW = 0.0f;
	float textureH = 0.0f;

	SDL_GetTextureSize(m_texture, &textureW, &textureH);

	float ratio = windowHeight / textureH;
	float widthDisplay = textureW * ratio;

	SDL_FRect rect{ (windowWidth - widthDisplay) / 2 ,0.0f ,widthDisplay ,windowHeight };

	SDL_RenderTexture(renderer, m_texture, nullptr, &rect);

	SDL_SetRenderDrawColor(renderer, 72, 72, 72, 255);
	
	drawStartRect(renderer, font, windowWidth, windowHeight);
	drawExitRect(renderer, font, windowWidth, windowHeight);
}

MenuState shmup::game::Menu::getButtonAt(float x, float y, float windowWidth, float windowHeight) const
{
	if (isInside(valueStartRect(windowWidth, windowHeight), x, y) == true) {
		return MenuState::Play;
	}

	if (isInside(valueExitRect(windowWidth, windowHeight), x, y) == true) {
		return MenuState::Exit;
	}

	return MenuState::None;
}

SDL_Texture* shmup::game::Menu::loadTexture(SDL_Renderer* renderer, const char* path) const
{
	SDL_Surface* surface = SDL_LoadPNG(path);

	if (surface == nullptr) {
		return nullptr;
	}

	SDL_Texture* texture(SDL_CreateTextureFromSurface(renderer, surface));

	SDL_DestroySurface(surface);

	if (texture == nullptr) {
		return nullptr;
	}

	return texture;
}

void Menu::drawEndMenu(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight, MenuState state) const
{
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 192);
	SDL_FRect victoryBackGround{ 0.0f ,0.0f ,static_cast<float>(windowWidth) ,static_cast<float>(windowHeight) };
	SDL_RenderFillRect(renderer, &victoryBackGround);
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);

	

	if (state == MenuState::GameOver) {
		if (m_gameOverTexture != nullptr) {
			float textureW = 0.0f;
			float textureH = 0.0f;
			SDL_GetTextureSize(m_gameOverTexture, &textureW, &textureH);
			float ratio = (windowHeight * 0.3f) / textureH;
			float widthDisplay = textureW * ratio;
			SDL_FRect rect{ (windowWidth - widthDisplay) / 2 ,windowHeight * 0.15f ,widthDisplay ,textureH * ratio };
			SDL_RenderTexture(renderer, m_gameOverTexture, nullptr, &rect);
		}
	}
	else if (state == MenuState::Victory) {
		if (m_victoryTexture != nullptr) {
			float textureW = 0.0f;
			float textureH = 0.0f;
			SDL_GetTextureSize(m_victoryTexture, &textureW, &textureH);
			float ratio = (windowHeight * 0.3f) / textureH;
			float widthDisplay = textureW * ratio;
			SDL_FRect rect{ (windowWidth - widthDisplay) / 2 ,windowHeight * 0.15f ,widthDisplay ,textureH * ratio };
			SDL_RenderTexture(renderer, m_victoryTexture, nullptr, &rect);
		}
	}

	SDL_SetRenderDrawColor(renderer, 72, 72, 72, 255);

	SDL_FRect startRect(valueStartRect(windowWidth, windowHeight));

	SDL_RenderTexture(renderer, m_buttonTexture, nullptr, &startRect);

	SDL_Surface* surfaceMainMenu = TTF_RenderText_Blended(font, "Main Menu", 0, SDL_Color{ 255,255,255,255 });

	if (surfaceMainMenu == nullptr) return;

	SDL_Texture* textureStart = SDL_CreateTextureFromSurface(renderer, surfaceMainMenu);

	if (textureStart == nullptr) {
		SDL_DestroySurface(surfaceMainMenu);
		return;
	}

	float textStartW = 0.0f;
	float textStartH = 0.0f;
	SDL_GetTextureSize(textureStart, &textStartW, &textStartH);

	SDL_FRect textStartRect{ startRect.x + (startRect.w - textStartW) / 2.0f, startRect.y + (startRect.h - textStartH) / 2.0f, textStartW, textStartH };

	SDL_RenderTexture(renderer, textureStart, nullptr, &textStartRect);

	SDL_DestroyTexture(textureStart);
	SDL_DestroySurface(surfaceMainMenu);

	
	drawExitRect(renderer, font, windowWidth, windowHeight);
}
