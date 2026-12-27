#include "Bomb.h"
#include <SDL3/SDL.h>
#include <cmath>
#include <algorithm>

using namespace shmup::game;

Bomb::Bomb(float centerX, float centerY, float radius, float chargeTime, int damage)
{
	m_type = EntityType::Bomb;
	m_coordinateX = centerX;
	m_coordinateY = centerY;
	m_radius = radius;
	m_chargeTime = chargeTime;
	m_damage = damage;
	m_width = radius * 2.0f;
	m_height = radius * 2.0f;
}

// Timer only: the bomb disappears after charge + explosion time.
void Bomb::update(float seconds)
{
	m_timer += seconds;

	if (m_timer >= m_chargeTime + m_explosionTime) {
		m_isAlive = false;
	}
}

// Outline = final radius (48-segment polygon). Inner disc = horizontal lines,
void Bomb::draw(SDL_Renderer* renderer, float cameraX) const
{
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

	SDL_SetRenderDrawColor(renderer, 255, 60, 60, 140);

	const int segments = 48;
	SDL_FPoint points[segments + 1];

	for (int i = 0; i <= segments; i++) {
		float angle = i * 2.0f * 3.14159265f / segments;
		points[i].x = m_coordinateX + std::cos(angle) * m_radius;
		points[i].y = m_coordinateY + std::sin(angle) * m_radius;
	}
	SDL_RenderLines(renderer, points, segments + 1);

	float fillRadius;

	if (isExploding()) {
		fillRadius = m_radius;
		SDL_SetRenderDrawColor(renderer, 255, 255, 200, 230);
	}
	else {
		fillRadius = m_radius * (m_timer / m_chargeTime);
		SDL_SetRenderDrawColor(renderer, 255, 60, 60, 120);
	}

	for (float dy = -fillRadius; dy <= fillRadius; dy += 1.0f) {
		float half = std::sqrt(fillRadius * fillRadius - dy * dy);
		SDL_RenderLine(renderer, m_coordinateX - half, m_coordinateY + dy, m_coordinateX + half, m_coordinateY + dy);
	}

	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
}

bool Bomb::isExploding() const { return m_timer >= m_chargeTime; }
bool Bomb::hasHit() const { return m_hasHit; }
void Bomb::markHit() { m_hasHit = true; }
int Bomb::getDamage() const { return m_damage; }

// Closest point of the rectangle to the circle centre; hit if its distance <= radius.
bool Bomb::touches(const Entity& other) const
{
	float left = other.getCoordinateX();
	float right = left + other.getWidth();
	float top = other.getCoordinateY();
	float bottom = top + other.getHeight();

	float closestX = std::max(left, std::min(m_coordinateX, right));
	float closestY = std::max(top, std::min(m_coordinateY, bottom));

	float dx = m_coordinateX - closestX;
	float dy = m_coordinateY - closestY;

	return dx * dx + dy * dy <= m_radius * m_radius;
}