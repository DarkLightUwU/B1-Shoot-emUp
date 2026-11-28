#pragma once
	
struct SDL_Window;

struct SDL_Renderer;

namespace shmup::core {

	class Window
	{
		SDL_Window* m_window = nullptr;

		SDL_Renderer* m_renderer = nullptr;

	public:

		Window();

		~Window();

		bool isLoaded() const;
		
		void draw();
	};

}