#pragma once
#include <string>
	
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

		SDL_Texture* m_background = nullptr;


	public:

		Window();

		~Window();

		bool isLoaded() const;

		void toggleFullScreen();
		
		void draw(std::string text);
	};

}