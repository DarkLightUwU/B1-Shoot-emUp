#pragma once

struct SDL_Renderer;
struct TTF_Font;

namespace shmup::game {

	class HUD
	{

		int m_score = 0;

		void drawScore(SDL_Renderer* renderer, TTF_Font* font) const;

	public:

		HUD();

		int getScore() const;

		void removeScore();

		void addScore();

		void draw(SDL_Renderer* renderer, TTF_Font* font) const;

	};

}

