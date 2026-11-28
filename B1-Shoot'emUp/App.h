#pragma once
#include "Window.h"
#include "SdlContext.h"

namespace shmup::core {

	class App
	{

		SdlContext m_SdlContext;
		Window m_WindowName;

	public:

		bool isLoaded() const;

		int run();

	};

}