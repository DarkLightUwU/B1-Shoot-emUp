#include "SdlContext.h"
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

namespace shmup::core {

	SdlContext::SdlContext()
	{
		if (!SDL_Init(SDL_INIT_VIDEO)) {
			std::cout << SDL_GetError();
			m_Sdl3isLoaded = false;
		}
		else {
			m_Sdl3isLoaded = true;

			if (!TTF_Init()) {
				std::cout << SDL_GetError();
				m_TtfisLoaded = false;
			}
			else {
				m_TtfisLoaded = true;
			}
		}
		
	}

	SdlContext::~SdlContext()
	{
		if (m_TtfisLoaded == true) {
			TTF_Quit();
		}

		if (m_Sdl3isLoaded == true) {

			SDL_Quit();
		}
	}

	bool SdlContext::isLoaded() const
	{
		return m_Sdl3isLoaded && m_TtfisLoaded;
	}




}