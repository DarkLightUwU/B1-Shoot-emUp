#pragma once
#include <string>
#include <vector>

#define SAFE_DELETE(X, CALLEE) { if(X) { CALLEE(X); X = nullptr; } }

struct SDL_Window;

struct SDL_Renderer;

struct TTF_Font;

struct SDL_Texture;

struct IMG_Animation;

namespace shmup::core {

	class Window
	{




		SDL_Window* m_window = nullptr;

		SDL_Renderer* m_renderer = nullptr;

		TTF_Font* m_font = nullptr;

		IMG_Animation* m_boss = nullptr;

		int m_bossFrame = 0;

		float m_bossFrameTimer = 0.0f;

		std::vector<SDL_Texture*> m_textureBoss;
		std::vector<SDL_Texture*> m_backgrounds;
		std::vector<SDL_Texture*> m_walls;

		float m_offset = 00.0f;

		bool loadBackAsset(const std::vector<std::string>& names, std::vector<SDL_Texture*>& backAssets);

		bool loadEntityAsset();

		float sectionWidth() const;

	public:

		Window();

		~Window();

		bool isLoaded() const;

		void toggleFullScreen();
		
		void draw(std::string text) const;

		float displayBackground(std::vector<SDL_Texture*> texture) const;

		void update(float seconds);

	};

}