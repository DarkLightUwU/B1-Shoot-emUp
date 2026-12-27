#include "Animation.h"
#include <SDL3_image/SDL_image.h>
#include <SDL3/SDL.h>

using namespace shmup::game;

Animation::~Animation()
{
	if (m_gifEntity != nullptr) IMG_FreeAnimation(m_gifEntity);

	for (SDL_Texture* texture : m_textureEntity) {
		if (texture != nullptr) SDL_DestroyTexture(texture);
	}
}

// Loads the GIF, then converts each frame into a texture.
bool Animation::loadEntityAsset(const std::string& path, SDL_Renderer* renderer)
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

// Advances the frame when the frame delay (in ms) has elapsed.
void Animation::update(float seconds)
{
	if (m_gifEntity == nullptr) return;
	
	m_gifFrameTimer = m_gifFrameTimer + 1000.0f * seconds;

	if (m_gifFrameTimer > m_gifEntity->delays[m_gifFrame])
	{
		m_gifFrameTimer = 0.0f;
		m_gifFrame++;
		if (m_gifFrame > m_gifEntity->count - 1) {
			m_gifFrame = 0;
		}
	}

}

SDL_Texture* Animation::getCurrentFrame() const
{
	if (m_textureEntity.empty()) return nullptr;
	else return m_textureEntity[m_gifFrame];
	
}
