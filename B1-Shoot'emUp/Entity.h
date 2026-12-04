#pragma once
#include <string>

namespace shmup::game {

	class Entity {
		int m_healthPoint;
		std::string m_name;
		float m_speed;

	public:

		Entity();

		virtual int getHealthPoint();

	};

	class Projectile : public Entity {


	public:
		Projectile(std::string Name, float speed);
	};

	class Character : public Entity {

	public:
		Character(std::string Name, int hp);

	};

	class Player : public Character {

	public:
		Player(std::string Name, int Hp);
	};

	class Ennemy : public Character {

	public:

		Ennemy(std::string Name, int Hp);

	};

	class Boss : public Ennemy {


	public:

		Boss(std::string Name,int Hp);

	};
}