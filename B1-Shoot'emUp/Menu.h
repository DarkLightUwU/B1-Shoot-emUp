#pragma once

struct SDL_Renderer;
struct TTF_Font;
struct SDL_Texture;
struct SDL_Surface;

namespace shmup::game {

	class Menu
	{
		SDL_Surface* m_background = nullptr;
		SDL_Texture* m_texture = nullptr;
	public:
		Menu(SDL_Renderer* renderer);
		~Menu();

		void draw(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight) const;
	};

}