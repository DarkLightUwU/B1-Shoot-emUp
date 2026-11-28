#pragma once
#include "Window.h"

namespace shmup::core {

	class App
	{
		Window m_WindowName;

	public:

		bool isLoaded() const;

		int run();

	};

}