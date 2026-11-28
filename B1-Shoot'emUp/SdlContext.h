#pragma once

namespace shmup::core {

	class SdlContext {

		bool m_Sdl3isLoaded = false;
		bool m_TtfisLoaded = false;

	public:

		SdlContext();
		~SdlContext();

		bool isLoaded() const;
	};
}