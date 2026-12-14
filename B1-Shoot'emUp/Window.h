#pragma once
#include <string>
#include <vector>

#define SAFE_DELETE(X, CALLEE) { if(X) { CALLEE(X); X = nullptr; } }

namespace shmup::game {
	class Animation;
	class Entity;
	class Player;
	class Boss;
	class HUD;
}
struct SDL_Window;

struct SDL_Renderer;

struct TTF_Font;

struct SDL_Texture;

struct SDL_Surface;

namespace shmup::core {

	class Window
	{
		SDL_Window* m_window = nullptr;

		SDL_Renderer* m_renderer = nullptr;

		SDL_Surface* m_logo = nullptr;

		TTF_Font* m_font = nullptr;

		std::vector<SDL_Texture*> m_backgrounds;
		std::vector<SDL_Texture*> m_walls;

		float m_offset = 0.0f;

		int m_outputW = 0;
		int m_outputH = 0;

		std::vector<shmup::game::Entity*> m_entities;

		bool loadBackAsset(const std::vector<std::string>& names, std::vector<SDL_Texture*>& backAssets);

		float sectionWidth() const;

		shmup::game::Player* m_player = nullptr;
		shmup::game::Boss* m_boss = nullptr;

		shmup::game::HUD* m_hud = nullptr;

	public:

		Window();

		~Window();

		bool isLoaded() const;

		void toggleFullScreen();

		void draw(std::string text) const;

		void displayBackground(const std::vector<SDL_Texture*>& texture) const;

		void update(float seconds);

	};

}