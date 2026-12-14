#include "Entity.h"
#include "Animation.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

using namespace shmup::game;

////////////////////////////////////////////////////////////////////////////
////////////             Entity              //////////////////////////////
//////////////////////////////////////////////////////////////////////////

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

void Entity::setPosition(float positionX, float positionY)
{
	m_coordinateX = positionX;
	m_coordinateY = positionY;
}

void Entity::drawOverlay(SDL_Renderer* renderer, float cameraX) const
{
}

float Entity::computeScale(int windowHeight, float textureHeight) const
{
	return windowHeight * m_heightFraction / textureHeight;
}

void Entity::setScreenSize(float width, float height)
{
	m_screenH = height;
	m_screenW = width;
}

bool Entity::isAlive() const
{
	return m_isAlive;
}

bool Entity::overlaps(const Entity& other, float cameraX) const
{
	return other.isAlive() && m_coordinateX + m_width >= other.m_coordinateX - cameraX && m_coordinateX <= other.m_coordinateX - cameraX + other.m_width && m_coordinateY + m_height >= other.m_coordinateY && m_coordinateY <= other.m_coordinateY + other.m_height;
}

void shmup::game::Entity::kill()
{
	m_isAlive = false;
}

////////////////////////////////////////////////////////////////////////////
////////////             Projectile             ///////////////////////////
//////////////////////////////////////////////////////////////////////////

Projectile::Projectile(std::string name, float velocityX, float velocityY, int damage)
{
	m_name = name;
	m_velocityX = velocityX;
	m_velocityY = velocityY;

	m_damage = damage;

	m_width = 35.0f;
	m_height = 4.0f;
}

void Projectile::update(float seconds)
{
	m_coordinateX += m_velocityX * seconds;
	m_coordinateY += m_velocityY * seconds;

	if (m_coordinateX > m_screenW) {
		m_isAlive = false;
	}

	if (m_coordinateY + m_height < 0 || m_coordinateY > m_screenH) {
		m_isAlive = false;
	}



}

void Projectile::draw(SDL_Renderer* renderer, float cameraX) const
{
	SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255);

	SDL_FRect projectileRect{ m_coordinateX, m_coordinateY, m_width, m_height };

	SDL_RenderFillRect(renderer, &projectileRect);
}

int Projectile::getDamage() const
{
	return m_damage;
}

////////////////////////////////////////////////////////////////////////////
////////////             Character              ///////////////////////////
//////////////////////////////////////////////////////////////////////////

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
	if (!m_animation->loadEntityAsset(path, renderer)) return false;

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

void shmup::game::Character::takeDamage(int damage)
{
	m_healthPoint -= damage;

	if (m_healthPoint <= 0) m_healthPoint = 0;
}

////////////////////////////////////////////////////////////////////////////
////////////             Player              //////////////////////////////
//////////////////////////////////////////////////////////////////////////

Player::Player(std::string name, int hp, float speed) : Character(name, hp, speed)
{
	m_heightFraction = 0.1f;
	m_coordinateY = 400;
}

void Player::update(float seconds)
{
	m_animation->update(seconds);

	const bool* keys = SDL_GetKeyboardState(nullptr);

	if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D]) {
		m_coordinateX += m_speed * seconds;
	}
	else if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A]) {
		m_coordinateX -= m_speed * seconds;
	}

	if (keys[SDL_SCANCODE_UP] || keys[SDL_SCANCODE_W]) {
		m_coordinateY -= m_speed * seconds;
	}
	else if (keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_S]) {
		m_coordinateY += m_speed * seconds;
	}

	if (m_fireTimer <= 0) {

		m_shotReady = true;
		m_fireTimer = m_fireDelay;
	}

	m_fireTimer -= seconds;

	SDL_Texture* frame;
	float playerW;
	float playerH;

	frame = m_animation->getCurrentFrame();

	if (frame == nullptr) return;

	SDL_GetTextureSize(frame, &playerW, &playerH);
	float scale = computeScale(static_cast<int>(m_screenH), playerH);

	float displayW = scale * playerW;
	float displayH = scale * playerH;

	m_width = displayW;
	m_height = displayH;

	if (m_coordinateX < 0) {
		m_coordinateX = 0;
	}
	else if (m_coordinateX > 0.55f * m_screenW - displayW) {
		m_coordinateX = 0.55f * m_screenW - displayW;
	} 

	if (m_coordinateY < 0) {
		m_coordinateY = 0;
	}
	else if (m_coordinateY > m_screenH - displayH) {
		m_coordinateY = m_screenH - displayH;
	}
	
}

void Player::draw(SDL_Renderer* renderer, float cameraX) const
{
	float playerW;
	float playerH;

	SDL_Texture* frame;

	frame = m_animation->getCurrentFrame();

	if (frame == nullptr) return;

	SDL_GetTextureSize(frame, &playerW, &playerH);


	int outputW;
	int outputH;

	SDL_GetRenderOutputSize(renderer, &outputW, &outputH);

	float scale = computeScale(outputH, playerH);

	SDL_FRect playerRect{ m_coordinateX, m_coordinateY,playerW * scale, playerH * scale };

	SDL_RenderTexture(renderer, frame, nullptr, &playerRect);

}

float shmup::game::Player::getCoordinateX() const
{
	return m_coordinateX;
}

float shmup::game::Player::getCoordinateY() const
{
	return m_coordinateY;
}

float shmup::game::Player::getHeight() const
{
	return m_height;
}

float shmup::game::Player::getWidth() const
{
	return m_width;
}

bool shmup::game::Player::consumeShot()
{
	if (m_shotReady == true) {
		m_shotReady = false;
		return true;
	}
	return false;
}

////////////////////////////////////////////////////////////////////////////
////////////             Enemy              ///////////////////////////////
//////////////////////////////////////////////////////////////////////////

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


////////////////////////////////////////////////////////////////////////////
////////////             BOSS              ////////////////////////////////
//////////////////////////////////////////////////////////////////////////

Boss::Boss(std::string name, int hp, float speed) : Enemy(name, hp, speed)
{
	m_font = TTF_OpenFont("assets/Orbitron-Bold.ttf", 30);

	m_heightFraction = 0.6f;
}

Boss::~Boss()
{
	if (m_font != nullptr) TTF_CloseFont(m_font);
}


void Boss::update(float seconds)
{
	m_animation->update(seconds);

	SDL_Texture* frame;
	float bossW;
	float bossH;

	frame = m_animation->getCurrentFrame();

	if (frame == nullptr) return;

	SDL_GetTextureSize(frame, &bossW, &bossH);
	float scale = computeScale(static_cast<int>(m_screenH), bossH);
	m_width = bossW * scale;
	m_height = bossH * scale;

	m_coordinateY = (m_screenH - bossH * scale) / 2;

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

	float scale = computeScale(outputH, bossH);

	float bossY = (outputH - bossH * scale) / 2;

	SDL_FRect bossRect{ m_coordinateX - cameraX,bossY,bossW * scale,bossH * scale };

	SDL_RenderTexture(renderer, frame, nullptr, &bossRect);

}

void shmup::game::Boss::drawHealthBar(SDL_Renderer* renderer) const
{


	int outputW = 0;
	int outputH = 0;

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

	SDL_FRect percentRect{ 0.0f ,0.0f ,0.0f ,0.0f };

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

	float scale = computeScale(outputH, bossH);

	float bossY = (outputH - bossH * scale) / 2;

	SDL_FRect bossRect{ m_coordinateX - cameraX,bossY,bossW * scale,bossH * scale };

	if (bossRect.x + bossRect.w <= outputW) {
		drawHealthBar(renderer);
	}
}