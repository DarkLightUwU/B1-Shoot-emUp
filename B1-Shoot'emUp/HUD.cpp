#include "HUD.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

using namespace shmup::game;

void HUD::drawScore(SDL_Renderer* renderer, TTF_Font* font) const
{
	int outputW;
	int outputH;

	SDL_GetRenderOutputSize(renderer, &outputW, &outputH);

	SDL_Color White{ 255,255,255,255 };
	SDL_Color Black{ 0,0,0,255 };

	std::string score = "Score : " + std::to_string(getScore());

	if (font == nullptr) return;

	SDL_Surface* surface = TTF_RenderText_Blended(font, score.c_str(), 0, White);
	 
	if (surface == nullptr) return;

	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

	if (texture == nullptr) {
		SDL_DestroySurface(surface);
		return;
	}

	SDL_FRect scoreRect{ 0.0f ,0.0f ,0.0f ,0.0f };

	SDL_GetTextureSize(texture, &scoreRect.w, &scoreRect.h);

	scoreRect.x = outputW * 0.82;
	scoreRect.y = 0;

	SDL_RenderTexture(renderer, texture, nullptr, &scoreRect);

	SDL_DestroyTexture(texture);
	SDL_DestroySurface(surface);

}

HUD::HUD()
{
}

int HUD::getScore() const
{
	return m_score;
}

void HUD::removeScore()
{
	m_score -= 1200;
}

void HUD::addScore()
{
	m_score += 3600;
}

void HUD::draw(SDL_Renderer* renderer, TTF_Font* font) const
{
	drawScore(renderer, font);
}


