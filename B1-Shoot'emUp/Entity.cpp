#include "Entity.h"
#include <SDL3/SDL.h>

using namespace shmup::game;

Entity::Entity()
{
}

Entity::~Entity()
{
}

void Entity::setTexture(SDL_Texture* texture)
{
	m_texture = texture;

}

Projectile::Projectile(std::string name, float speed)
{
	m_name = name;
	m_speed = speed;
}

void Projectile::update(float seconds)
{
}

void Projectile::draw(SDL_Renderer* renderer) const
{
}



Character::Character(std::string name, int hp, float speed)
{
	m_name = name;
	m_speed = speed;
	m_healthPoint = hp;
}

int Character::getHealthPoint() const
{
	return m_healthPoint;
}

Player::Player(std::string name, int hp, float speed) : Character(name, hp, speed)
{	
}

void Player::update(float seconds)
{
}

void Player::draw(SDL_Renderer* renderer) const
{
}


Enemy::Enemy(std::string name, int hp, float speed) : Character(name, hp, speed)
{
}

void Enemy::update(float seconds)
{
}

void Enemy::draw(SDL_Renderer* renderer) const
{
}

Boss::Boss(std::string name, int hp, float speed) : Enemy(name, hp, speed)
{
}

void Boss::update(float seconds)
{
}

void Boss::draw(SDL_Renderer* renderer) const
{
}






