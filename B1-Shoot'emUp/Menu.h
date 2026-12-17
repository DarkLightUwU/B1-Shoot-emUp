#pragma once

struct SDL_Renderer;
struct TTF_Font;
struct SDL_Texture;
struct SDL_Surface;
struct SDL_FRect;

namespace shmup::game {

	enum class MenuState{Play,Exit,None};

	class Menu
	{
		SDL_Surface* m_background = nullptr;
		SDL_Texture* m_texture = nullptr;

		MenuState m_menuState = MenuState::None;

		bool isInside(SDL_FRect rect, float x,float y) const;

		void drawStartRect(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight) const;
		void drawExitRect(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight) const;

	public:
		Menu(SDL_Renderer* renderer);
		~Menu();

		SDL_FRect valueStartRect(float windowWidth, float windowHeight) const;
		SDL_FRect valueExitRect(float windowWidth, float windowHeight) const;

		void draw(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight) const;

		MenuState getButtonAt(float x, float y, float windowWidth, float windowHeight) const;

		
	};

}