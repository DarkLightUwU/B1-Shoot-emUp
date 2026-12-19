#pragma once
#include <string>
#include <vector>

struct SDL_Renderer;
struct TTF_Font;
struct SDL_Texture;
struct SDL_Surface;
struct SDL_FRect;



namespace shmup::game {

	enum class MenuState{Play ,Exit ,Victory ,GameOver ,SelectLevel1 ,SelectLevel2 ,StartLevel ,Back ,None };

	class Menu
	{
		SDL_Texture* m_mainMenuTexture = nullptr;
		SDL_Texture* m_buttonTexture = nullptr;
		SDL_Texture* m_victoryTexture = nullptr;
		SDL_Texture* m_gameOverTexture = nullptr;
		SDL_Texture* m_levelMenuTexture = nullptr;

		SDL_Texture* m_level1Texture = nullptr;
		SDL_Texture* m_level2Texture = nullptr;

		SDL_Texture* m_levelNameTexture = nullptr;

		std::vector<std::string> m_levelNames;

		MenuState m_menuState = MenuState::None;

		bool isInside(SDL_FRect rect, float x,float y) const;

		void drawStartRect(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight) const;
		void drawExitRect(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight) const;
		void drawLevelRect(SDL_Renderer* renderer, SDL_Texture* texture,float x, float y, float side) const;
		void drawCenteredText(SDL_Renderer* renderer, TTF_Font* font, const std::string& text, const SDL_FRect& rect) const;
		void drawGlow(SDL_Renderer* renderer, const SDL_FRect& rect) const;

	public:

		Menu(SDL_Renderer* renderer);
		~Menu();

		SDL_FRect valueStartRect(float windowWidth, float windowHeight) const;
		SDL_FRect valueExitRect(float windowWidth, float windowHeight) const;
		SDL_FRect valueLevel1Rect(float windowWidth, float windowHeight) const;
		SDL_FRect valueLevel2Rect(float windowWidth, float windowHeight) const;
		SDL_FRect valueLevelNameRect(float windowWidth, float windowHeight) const;
		SDL_FRect valueLevelStartRect(float windowWidth, float windowHeight) const;
		SDL_FRect valueBackRect(float windowWidth, float windowHeight) const;



		void drawMainMenu(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight) const;

		MenuState getButtonAt(float x, float y, float windowWidth, float windowHeight) const;

		MenuState getLevelButtonAt(float x, float y, float windowWidth, float windowHeight) const;

		SDL_Texture* loadTexture(SDL_Renderer* renderer, const char* path) const;

		void drawEndMenu(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight, MenuState state) const;

		void drawLevelMenu(SDL_Renderer* renderer, TTF_Font* font, float windowWidth, float windowHeight, int selectedLevel) const;

		
	};

}