#pragma once
#include <string>
#include <vector>

#define SAFE_DELETE(X, CALLEE) { if(X) { CALLEE(X); X = nullptr; } }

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

		bool loadBackAsset(const std::vector<std::string>& names, std::vector<SDL_Texture*>& backAssets);

	public:

		Window();

		~Window();

		bool isLoaded() const;

		void toggleFullScreen();
		
		void draw(std::string text) const;

		void update(float seconds);



	};

}