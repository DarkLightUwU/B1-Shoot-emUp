#pragma once
#include <string>
	
struct SDL_Window;

struct SDL_Renderer;

struct TTF_Font;

namespace shmup::core {

	class Window
	{
		SDL_Window* m_window = nullptr;

		SDL_Renderer* m_renderer = nullptr;

		TTF_Font* m_font = nullptr;


	public:

		Window();

		~Window();

		bool isLoaded() const;
		
		void draw(std::string text);
	};

}