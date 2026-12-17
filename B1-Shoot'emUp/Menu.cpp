#include "Menu.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <iostream>

using namespace shmup::game;

Menu::Menu(SDL_Renderer* renderer)
{

	m_background = SDL_LoadPNG("assets/background/menu/menu.png");
	if (m_background == nullptr) {
		std::cout << SDL_GetError();
		return;
	}
	m_texture = SDL_CreateTextureFromSurface(renderer, m_background);

	if (m_texture == nullptr) {
		std::cout << SDL_GetError();
		return;
	}

	if (m_background != nullptr) {
		SDL_DestroySurface(m_background);
		m_background = nullptr;
	}


}

Menu::~Menu()
{
	if (m_background != nullptr) {
		SDL_DestroySurface(m_background);
		m_background = nullptr;
	}
	if (m_texture != nullptr) {
		SDL_DestroyTexture(m_texture);
		m_texture = nullptr;
	}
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

	SDL_FRect startRect{ windowWidth * 0.4f ,windowHeight * 0.55f ,windowWidth * 0.2f ,windowHeight * 0.1f };

	SDL_RenderFillRect(renderer, &startRect);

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

	SDL_FRect textStartRect{ startRect.x + (startRect.w - textStartW) / 2.0f, startRect.y + (startRect.h - textStartH) / 2.0f, textStartW, textStartH};

	SDL_RenderTexture(renderer, textureStart, nullptr, &textStartRect);

	SDL_FRect exitRect{ windowWidth * 0.4f ,windowHeight * 0.7f ,windowWidth * 0.2f ,windowHeight * 0.1f };

	SDL_RenderFillRect(renderer, &exitRect);

	SDL_Surface* surfaceExit = TTF_RenderText_Blended(font, "Exit", 0, SDL_Color{ 255,255,255,255 });

	if(surfaceExit == nullptr) {
		SDL_DestroyTexture(textureStart);
		SDL_DestroySurface(surfaceStart);
		return;
	}

	SDL_Texture* textureExit = SDL_CreateTextureFromSurface(renderer, surfaceExit);

	if (textureExit == nullptr) {
		SDL_DestroyTexture(textureStart);
		SDL_DestroySurface(surfaceStart);
		SDL_DestroySurface(surfaceExit);
		return;
	}

	float textExitW = 0.0f;
	float textExitH = 0.0f;

	SDL_GetTextureSize(textureExit, &textExitW, &textExitH);

	SDL_FRect textExitRect{ exitRect.x + (exitRect.w - textExitW) / 2.0f, exitRect.y + (exitRect.h - textExitH) / 2.0f, textExitW, textExitH };

	SDL_RenderTexture(renderer, textureExit, nullptr, &textExitRect);

	SDL_DestroySurface(surfaceStart);
	SDL_DestroySurface(surfaceExit);
	SDL_DestroyTexture(textureStart);
	SDL_DestroyTexture(textureExit);

}
