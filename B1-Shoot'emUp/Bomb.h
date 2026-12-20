#pragma once
#include "Entity.h"

namespace shmup::game {

	// Circular area attack: the outline shows the final size, the inner disc grows until the explosion.
	class Bomb final : public Entity {

		float m_radius = 0.0f;
		// Charge time (harmless preview) then a short explosion phase.
		float m_chargeTime = 0.0f;
		float m_timer = 0.0f;
		float m_explosionTime = 0.25f;

		int m_damage = 0;
		bool m_hasHit = false;

	public:
		Bomb(float centerX, float centerY, float radius, float chargeTime, int damage);

		void update(float seconds) override;
		void draw(SDL_Renderer* renderer, float cameraX) const override;

		bool isExploding() const;
		bool hasHit() const;
		void markHit();
		int getDamage() const;

		// Circle vs rectangle collision.
		bool touches(const Entity& other) const;
	};
}