#pragma once
#include <vector>
#include <string>

struct IMG_Animation;

struct SDL_Texture;

struct SDL_Renderer;

namespace shmup::game {

	// Plays an animated GIF as a list of textures, one per frame.
	class Animation
	{
		IMG_Animation* m_gifEntity = nullptr;

		int m_gifFrame = 0;

		float m_gifFrameTimer = 0.0f;

		std::vector<SDL_Texture*> m_textureEntity;

		

	public:

		~Animation();

		bool loadEntityAsset(const std::string& path,SDL_Renderer* renderer);

		void update(float seconds);

		SDL_Texture* getCurrentFrame() const;
	};

}