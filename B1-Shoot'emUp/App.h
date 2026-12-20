#pragma once
#include "Window.h"
#include "SdlContext.h"
#include <string>

namespace shmup::core {

	// Owns SDL and the window, runs the main loop.
	class App
	{

		// SDL is initialised before the window (declaration order).
		SdlContext m_SdlContext;
		Window m_Window;

	public:

		bool isLoaded() const;

		int run();

	};

}