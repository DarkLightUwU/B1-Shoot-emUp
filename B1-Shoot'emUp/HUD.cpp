#include "HUD.h"
#include "Entity.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

using namespace shmup::game;

// Score text at the top right.
void HUD::drawScore(SDL_Renderer* renderer, TTF_Font* font) const
{
	int outputW;
	int outputH;

	SDL_GetRenderOutputSize(renderer, &outputW, &outputH);

	SDL_Color White{ 255,255,255,255 };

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

	scoreRect.x = outputW * 0.82f;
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

// Draws the three parts of the HUD.
void HUD::draw(SDL_Renderer* renderer, TTF_Font* font,const Boss* boss, const Player* player) const
{
	drawScore(renderer, font);
	drawPlayerHealthBar(renderer, font, player);
	drawBossHealthBar(renderer, font, boss);
}

// Bar at the bottom of the screen: black border, grey background, red fraction, % text.
void HUD::drawBossHealthBar(SDL_Renderer* renderer, TTF_Font* font, const Boss* boss) const
{

	if (boss == nullptr) return;
	int outputW = 0;
	int outputH = 0;

	float margin = 40.0f;

	SDL_GetRenderOutputSize(renderer, &outputW, &outputH);

	float barW = outputW * 0.5f;
	float barH = 30.0f;

	float border = 4.0f;

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

	SDL_FRect outlineBossBar{ (outputW - barW) / 2 - border, outputH - margin - barH - border , barW + 2 * border  ,barH + 2 * border };

	SDL_RenderFillRect(renderer, &outlineBossBar);


	SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);

	SDL_FRect bossBar{ (outputW - barW) / 2, outputH - margin - barH , barW  ,barH };

	SDL_RenderFillRect(renderer, &bossBar);



	SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

	float fractionHp = static_cast<float>(boss->getHealthPoint()) / boss->getMaxHealthPoint();

	int hpRemain = static_cast<int>(fractionHp * 100);

	std::string percentHpRemain = std::to_string(hpRemain) + "%";

	SDL_FRect hpBossBar{ (outputW - barW) / 2, outputH - margin - barH ,barW * fractionHp ,barH };

	SDL_RenderFillRect(renderer, &hpBossBar);


	SDL_Color White{ 255,255,255,255 };

	if (font == nullptr) return;

	SDL_Surface* surface = TTF_RenderText_Blended(font, percentHpRemain.c_str(), 0, White);

	if (surface == nullptr) return;

	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

	if (texture == nullptr) return;

	SDL_FRect percentRect{ 0.0f ,0.0f ,0.0f ,0.0f };

	SDL_GetTextureSize(texture, &percentRect.w, &percentRect.h);

	percentRect.x = bossBar.x + (bossBar.w - percentRect.w) / 2;
	percentRect.y = bossBar.y + (bossBar.h - percentRect.h) / 2;

	SDL_RenderTexture(renderer, texture, nullptr, &percentRect);

	SDL_DestroyTexture(texture);
	SDL_DestroySurface(surface);
	
}

// Same bar for the player, at the top left.
void shmup::game::HUD::drawPlayerHealthBar(SDL_Renderer* renderer, TTF_Font* font, const Player* player) const
{
	if (player == nullptr) return;
	int outputW = 0;
	int outputH = 0;

	SDL_GetRenderOutputSize(renderer, &outputW, &outputH);

	float margin = outputH * 0.02f;

	float barW = outputW * 0.2f;
	float barH = outputH * 0.025f;

	float border = 3.0f;

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

	SDL_FRect outlinePlayerBar{ margin - border, margin - border , barW + 2 * border  ,barH + 2 * border };

	SDL_RenderFillRect(renderer, &outlinePlayerBar);


	SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);

	SDL_FRect playerBar{ margin, margin , barW  ,barH };

	SDL_RenderFillRect(renderer, &playerBar);



	SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

	float fractionHp = static_cast<float>(player->getHealthPoint()) / player->getMaxHealthPoint();

	int hpRemain = static_cast<int>(fractionHp * 100);

	std::string percentHpRemain = std::to_string(hpRemain) + "%";

	SDL_FRect hpPlayerBar{ margin, margin ,barW * fractionHp ,barH };

	SDL_RenderFillRect(renderer, &hpPlayerBar);


	SDL_Color White{ 255,255,255,255 };

	if (font == nullptr) return;

	SDL_Surface* surface = TTF_RenderText_Blended(font, percentHpRemain.c_str(), 0, White);

	if (surface == nullptr) return;

	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

	if (texture == nullptr) return;

	SDL_FRect percentRect{ 0.0f ,0.0f ,0.0f ,0.0f };

	SDL_GetTextureSize(texture, &percentRect.w, &percentRect.h);

	percentRect.h = barH;
	percentRect.w = barW * 0.2f;


	percentRect.x = playerBar.x + (playerBar.w - percentRect.w) / 2;
	percentRect.y = playerBar.y + (playerBar.h - percentRect.h) / 2;

	SDL_RenderTexture(renderer, texture, nullptr, &percentRect);

	SDL_DestroyTexture(texture);
	SDL_DestroySurface(surface);
}
