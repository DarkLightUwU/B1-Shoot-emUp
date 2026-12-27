#include "Beam.h"
#include <SDL3/SDL.h>

using namespace shmup::game;

Beam::Beam(float screenX, int damage)
{
	m_type = EntityType::Beam;
	m_coordinateX = screenX;
	m_coordinateY = 0.0f;
	m_damage = damage;
}

// Beam size follows the screen size; the beam dies after warning + active time.
void Beam::update(float seconds)
{
	m_timer += seconds;

	m_width = 0.07f * m_screenW;
	m_height = m_screenH;

	if (m_timer >= m_warningTime + m_activeTime) {
		m_isAlive = false;
	}
}

// Translucent red during the warning, almost opaque when dangerous.
void Beam::draw(SDL_Renderer* renderer, float cameraX) const
{
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

	if (isDangerous()) {
		SDL_SetRenderDrawColor(renderer, 255, 60, 60, 220);
	}
	else {
		SDL_SetRenderDrawColor(renderer, 255, 60, 60, 70);
	}

	SDL_FRect rect{ m_coordinateX, m_coordinateY, m_width, m_height };
	SDL_RenderFillRect(renderer, &rect);

	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
}

bool Beam::isDangerous() const { return m_timer >= m_warningTime; }
bool Beam::hasHit() const { return m_hasHit; }
void Beam::markHit() { m_hasHit = true; }
int Beam::getDamage() const { return m_damage; }