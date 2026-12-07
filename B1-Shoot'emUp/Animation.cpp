#include "Animation.h"
#include <SDL3_image/SDL_image.h>
#include <SDL3/SDL.h>

using namespace shmup::game;

shmup::game::Animation::~Animation()
{
	if (m_gifEntity != nullptr) 
}

bool shmup::game::Animation::loadEntityAsset(const std::string& path, SDL_Renderer* renderer)
{
	m_gifEntity = IMG_LoadAnimation(path.c_str());

	if (m_gifEntity == nullptr) {
		return false;
	}

	for (int i = 0; i < m_gifEntity->count; i++) {

		SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, m_gifEntity->frames[i]);

		if (texture == nullptr) {
			return false;
		}

		m_textureEntity.push_back(texture);

	}

	return true;
}

void shmup::game::Animation::update(float seconds)
{
}

SDL_Texture* shmup::game::Animation::getCurrentFrame() const
{
	return nullptr;
}
