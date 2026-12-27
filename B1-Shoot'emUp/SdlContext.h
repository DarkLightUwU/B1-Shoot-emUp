#pragma once

namespace shmup::core {

	// RAII wrapper: initialises SDL and SDL_ttf in the constructor, shuts them down in the destructor.
	class SdlContext {

		bool m_Sdl3isLoaded = false;
		bool m_TtfisLoaded = false;

	public:

		SdlContext();
		~SdlContext();

		bool isLoaded() const;
	};
}