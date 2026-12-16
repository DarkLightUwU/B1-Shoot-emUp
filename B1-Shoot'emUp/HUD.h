#pragma once

struct SDL_Renderer;
struct TTF_Font;

namespace shmup::game {

	class Boss;

	class HUD
	{

		int m_score = 0;

		void drawScore(SDL_Renderer* renderer, TTF_Font* font) const;

		void drawBossHealthBar(SDL_Renderer* renderer, TTF_Font* font,const Boss* boss) const;

	public:

		HUD();

		int getScore() const;

		void removeScore();

		void addScore();

		void draw(SDL_Renderer* renderer, TTF_Font* font,const Boss* boss) const;

		

	};

}

