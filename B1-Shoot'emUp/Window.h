#pragma once
#include <string>
#include <vector>

#define SAFE_DELETE(X, CALLEE) { if(X) { CALLEE(X); X = nullptr; } }

namespace shmup::game {
	class Animation;
}
struct SDL_Window;

struct SDL_Renderer;

struct TTF_Font;

struct SDL_Texture;

namespace shmup::core {

	class Window
	{
		SDL_Window* m_window = nullptr;

		SDL_Renderer* m_renderer = nullptr;

		TTF_Font* m_font = nullptr;

		std::vector<SDL_Texture*> m_backgrounds;
		std::vector<SDL_Texture*> m_walls;

		float m_offset = 0.0f;

		shmup::game::Animation* m_bossAnimation = nullptr;

		bool loadBackAsset(const std::vector<std::string>& names, std::vector<SDL_Texture*>& backAssets);

		float sectionWidth() const;

	public:

		Window();

		~Window();

		bool isLoaded() const;

		void toggleFullScreen();

		void draw(std::string text) const;

		void displayBackground(std::vector<SDL_Texture*> texture) const;

		void update(float seconds);

	};

}