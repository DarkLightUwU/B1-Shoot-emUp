#include "Entity.h"
#include "Animation.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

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

void shmup::game::Entity::setPosition(float positionX, float positionY)
{
	m_coordinateX = positionX;
	m_coordinateY = positionY;
}

void shmup::game::Entity::drawOverlay(SDL_Renderer* renderer, float cameraX) const
{
}

Projectile::Projectile(std::string name, float speed)
{
	m_name = name;
	m_speed = speed;
}

void Projectile::update(float seconds)
{
}

void Projectile::draw(SDL_Renderer* renderer, float cameraX) const
{
}



Character::Character(std::string name, int hp, float speed)
{
	m_name = name;
	m_speed = speed;
	m_maxHealthPoint = hp;
	m_healthPoint = m_maxHealthPoint;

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

int shmup::game::Character::getMaxHealthPoint() const
{
	return m_maxHealthPoint;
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

void Player::draw(SDL_Renderer* renderer, float cameraX) const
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

void Enemy::draw(SDL_Renderer* renderer, float cameraX) const
{
}

Boss::Boss(std::string name, int hp, float speed) : Enemy(name, hp, speed)
{
	m_font = TTF_OpenFont("assets/Orbitron-Bold.ttf", 30);
}

shmup::game::Boss::~Boss()
{
	if (m_font != nullptr) TTF_CloseFont(m_font);
}


void Boss::update(float seconds)
{
	m_animation->update(seconds);
}

void Boss::draw(SDL_Renderer* renderer, float cameraX) const
{
	float bossW;
	float bossH;

	SDL_Texture* frame;

	frame = m_animation->getCurrentFrame();

	if (frame == nullptr) return;

	SDL_GetTextureSize(frame, &bossW, &bossH);

	int outputW;
	int outputH;

	SDL_GetRenderOutputSize(renderer, &outputW, &outputH);

	float bossY = (outputH - bossH * m_scale) / 2;

	SDL_FRect bossRect{ m_coordinateX - cameraX,bossY,bossW * m_scale,bossH * m_scale};

	SDL_RenderTexture(renderer, frame, nullptr, &bossRect);

}

void shmup::game::Boss::drawHealthBar(SDL_Renderer* renderer) const
{
	

	int outputW;
	int outputH;	

	float margin = 40.0f;

	SDL_GetRenderOutputSize(renderer, &outputW, &outputH);

	float barW = outputW * 0.5f;
	float barH = 30.0f;

	float border = 4.0f;

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

	SDL_FRect outlineBossBar{ (outputW - barW) / 2 - border, outputH - margin - barH - border , barW + 2 * border  ,barH + 2 * border };

	SDL_RenderFillRect(renderer, &outlineBossBar);


	SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);

	SDL_FRect bossBar{ (outputW - barW) / 2, outputH - margin - barH , barW  ,barH };

	SDL_RenderFillRect(renderer, &bossBar);



	SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

	float fractionHp = static_cast<float>(getHealthPoint()) / getMaxHealthPoint();

	int hpRemain = static_cast<int>(fractionHp * 100);

	std::string percentHpRemain = std::to_string(hpRemain) + "%";

	SDL_FRect hpBossBar{ (outputW - barW) / 2, outputH - margin - barH ,barW * fractionHp ,barH };

	SDL_RenderFillRect(renderer, &hpBossBar);


	SDL_Color White{ 255,255,255,255 };

	if (m_font == nullptr) return;
	
	SDL_Surface* surface = TTF_RenderText_Blended(m_font, percentHpRemain.c_str(), 0, White);

	if (surface == nullptr) return;

	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

	SDL_FRect percentRect{0.0f ,0.0f ,0.0f ,0.0f };

	SDL_GetTextureSize(texture, &percentRect.w, &percentRect.h);

	percentRect.x = bossBar.x + (bossBar.w - percentRect.w) / 2;
	percentRect.y = bossBar.y + (bossBar.h - percentRect.h) / 2;

	SDL_RenderTexture(renderer, texture, nullptr, &percentRect);

	SDL_DestroyTexture(texture);
	SDL_DestroySurface(surface);

}

void shmup::game::Boss::drawOverlay(SDL_Renderer* renderer, float cameraX) const
{
	float bossW;
	float bossH;

	

	SDL_Texture* frame;

	frame = m_animation->getCurrentFrame();

	if (frame == nullptr) return;

	SDL_GetTextureSize(frame, &bossW, &bossH);

	int outputW;
	int outputH;

	SDL_GetRenderOutputSize(renderer, &outputW, &outputH);

	float bossY = (outputH - bossH * m_scale) / 2;

	SDL_FRect bossRect{ m_coordinateX - cameraX,bossY,bossW * m_scale,bossH * m_scale };

	if (bossRect.x + bossRect.w <= outputW) {
		drawHealthBar(renderer);
	}
}
