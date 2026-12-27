#pragma once
#include "Entity.h"

namespace shmup::game {

	// Vertical laser: a warning phase (harmless), then a dangerous phase, then it disappears.
	class Beam final : public Entity {

		// Time since creation; the phase is deduced from it.
		float m_timer = 0.0f;
		float m_warningTime = 1.0f;
		float m_activeTime = 0.5f;

		int m_damage = 0;
		bool m_hasHit = false;

	public:
		Beam(float screenX, int damage);

		void update(float seconds) override;

		void draw(SDL_Renderer* renderer, float cameraX) const override;

		// True once the warning time has elapsed.
		bool isDangerous() const;
		// A beam hurts the player only once (hasHit / markHit).
		bool hasHit() const;
		void markHit();
		int getDamage() const;
	};
}