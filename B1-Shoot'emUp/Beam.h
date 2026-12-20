#pragma once
#include "Entity.h"

namespace shmup::game {

	class Beam final : public Entity {

		float m_timer = 0.0f;
		float m_warningTime = 1.0f;
		float m_activeTime = 0.5f;

		int m_damage = 0;
		bool m_hasHit = false;

	public:
		Beam(float screenX, int damage);

		void update(float seconds) override;

		void draw(SDL_Renderer* renderer, float cameraX) const override;

		bool isDangerous() const;
		bool hasHit() const;
		void markHit();
		int getDamage() const;
	};
}