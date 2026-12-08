#include "Entity.h"
#include "Animation.h"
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

	m_animation = new Animation;
}

shmup::game::Character::~Character()
{
	delete m_animation;
	m_animation = nullptr;
}

bool shmup::game::Character::loadAnimation(const std::string& path, SDL_Renderer* renderer)
{
	m_animation->loadEntityAsset(path, renderer);

	if (m_animation == nullptr) return false;

	return true;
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
	m_animation->update(seconds);
}

void Player::draw(SDL_Renderer* renderer) const
{
	if (m_texture == nullptr) return;

	SDL_FRect playerRect{ m_coordinateX,m_coordinateY,m_width,m_height };

	SDL_RenderTexture(renderer, m_texture, nullptr, &playerRect);
}


Enemy::Enemy(std::string name, int hp, float speed) : Character(name, hp, speed)
{
}

void Enemy::update(float seconds)
{
	m_animation->update(seconds);
}

void Enemy::draw(SDL_Renderer* renderer) const
{
}

Boss::Boss(std::string name, int hp, float speed) : Enemy(name, hp, speed)
{
}

void Boss::update(float seconds)
{
	m_animation->update(seconds);
}

void Boss::draw(SDL_Renderer* renderer) const
{
	float bossW;
	float bossH;

	if (m_animation->getCurrentFrame() != nullptr) {

		SDL_GetTextureSize(m_animation->getCurrentFrame(), &bossW, &bossH);

		SDL_FRect bossRect{ m_coordinateX,m_coordinateY,m_width,m_height };

		SDL_RenderTexture(renderer, m_animation->getCurrentFrame(), nullptr, &bossRect);
	}
}






