#pragma once
	
struct SDL_Window;

namespace shmup::core {

	class Window
	{
		SDL_Window* m_window = nullptr;


	public:

		Window();

		~Window();

		bool isLoaded() const;
	};

}