#include "Entity.h"
#include "Animation.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

using namespace shmup::game;

////////////////////////////////////////////////////////////////////////////
////////////             Entity              //////////////////////////////
//////////////////////////////////////////////////////////////////////////

// ---------- Entity (base class) ----------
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

// Axis-aligned bounding box test. The other entity is shifted by cameraX (world -> screen).
bool Entity::overlaps(const Entity& other, float cameraX) const
{
	return other.isAlive() && m_coordinateX + m_width >= other.m_coordinateX - cameraX && m_coordinateX <= other.m_coordinateX - cameraX + other.m_width && m_coordinateY + m_height >= other.m_coordinateY && m_coordinateY <= other.m_coordinateY + other.m_height;
}

bool shmup::game::Entity::isOffScreenLeft(float cameraX) const
{
	return m_coordinateX + m_width < cameraX;
}

void shmup::game::Entity::kill()
{
	m_isAlive = false;
}

EntityType shmup::game::Entity::getEntityType() const
{
	return m_type;
}

float shmup::game::Entity::getCoordinateX() const
{
	return m_coordinateX;
}

float shmup::game::Entity::getCoordinateY() const
{
	return m_coordinateY;
}

float shmup::game::Entity::getHeight() const
{
	return m_height;
}

float shmup::game::Entity::getWidth() const
{
	return m_width;
}



////////////////////////////////////////////////////////////////////////////
////////////             Projectile             ///////////////////////////
//////////////////////////////////////////////////////////////////////////

// ---------- Projectile ----------
Projectile::Projectile(std::string name, float velocityX, float velocityY, int damage, Team team)
{
	m_type = EntityType::Projectile;
	m_team = team;

	m_name = name;
	m_velocityX = velocityX;
	m_velocityY = velocityY;

	m_damage = damage;

	m_width = 35.0f;
	m_height = 4.0f;
}



// Move, then apply acceleration to the vertical velocity (v += a * dt).
void Projectile::update(float seconds)
{
	m_coordinateX += m_velocityX * seconds;
	m_coordinateY += m_velocityY * seconds;

	m_velocityY += m_accelerationY * seconds;

	if (m_coordinateX > m_screenW) {
		m_isAlive = false;
	}

	if (m_coordinateY + m_height < 0 || m_coordinateY > m_screenH) {
		m_isAlive = false;
	}

	if (m_coordinateX + m_width < 0) {
		m_isAlive = false;
	}



}

// Player shots are blue, enemy shots are orange.
void Projectile::draw(SDL_Renderer* renderer, float cameraX) const
{
	if (m_team == Team::Player) {
		SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255);
	}
	else if (m_team == Team::Enemy) {
		SDL_SetRenderDrawColor(renderer, 206, 69, 0, 255);
	}
	

	SDL_FRect projectileRect{ m_coordinateX, m_coordinateY, m_width, m_height };

	SDL_RenderFillRect(renderer, &projectileRect);
}

int Projectile::getDamage() const
{
	return m_damage;
}

Team Projectile::getTeam() const
{
	return m_team;
}

void Projectile::setAccelerationY(float acceleration)
{
	m_accelerationY = acceleration;
}

////////////////////////////////////////////////////////////////////////////
////////////             Character              ///////////////////////////
//////////////////////////////////////////////////////////////////////////

// ---------- Character ----------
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

// Damage is ignored while invincible; health never goes below zero.
void shmup::game::Character::takeDamage(int damage)
{
	if (!m_invincible) {
		m_healthPoint -= damage;

		if (m_healthPoint <= 0) m_healthPoint = 0;
	}
}

void shmup::game::Character::setInvincible(bool value)
{
	m_invincible = value;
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
////////////             Player              //////////////////////////////
//////////////////////////////////////////////////////////////////////////

// ---------- Player ----------
Player::Player(std::string name, int hp, float speed) : Character(name, hp, speed)
{
	m_type = EntityType::Player;

	m_heightFraction = 0.1f;
	m_coordinateY = 400;
}

// Keyboard movement (arrows or WASD) and automatic fire timer.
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

	// Keep the player inside the allowed part of the screen (left 55 % horizontally).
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


////////////////////////////////////////////////////////////////////////////
////////////             Enemy              ///////////////////////////////
//////////////////////////////////////////////////////////////////////////

// ---------- Enemy ----------
Enemy::Enemy(std::string name, int hp, float speed) : Character(name, hp, speed)
{
	m_type = EntityType::Enemy;
}

// Advance the animation, compute the on-screen size and run the fire timer.
void Enemy::update(float seconds)
{
	m_animation->update(seconds);

	SDL_Texture* frame;
	float enemyW;
	float enemyH;

	frame = m_animation->getCurrentFrame();

	if (frame == nullptr) return;

	SDL_GetTextureSize(frame, &enemyW, &enemyH);
	float scale = computeScale(static_cast<int>(m_screenH), enemyH);
	m_width = enemyW * scale;
	m_height = enemyH * scale;

	if (m_fireTimer <= 0) {

		m_shotReady = true;
		m_fireTimer = m_fireDelay;
	}

	m_fireTimer -= seconds;
}

void Enemy::draw(SDL_Renderer* renderer, float cameraX) const
{
	float enemyW;
	float enemyH;

	SDL_Texture* frame;

	frame = m_animation->getCurrentFrame();

	if (frame == nullptr) return;

	SDL_GetTextureSize(frame, &enemyW, &enemyH);

	int outputW;
	int outputH;

	SDL_GetRenderOutputSize(renderer, &outputW, &outputH);

	float scale = computeScale(outputH, enemyH);

	SDL_FRect enemyRect{ m_coordinateX - cameraX,m_coordinateY,enemyW * scale,enemyH * scale };

	SDL_RenderTexture(renderer, frame, nullptr, &enemyRect);
}

// Same "consume" pattern as the player: the flag is read once.
bool shmup::game::Enemy::consumeShot()
{
	if (m_shotReady == true) {
		m_shotReady = false;
		return true;
	}
	return false;
}



////////////////////////////////////////////////////////////////////////////
////////////             BOSS              ////////////////////////////////
//////////////////////////////////////////////////////////////////////////

// ---------- Boss ----------
Boss::Boss(std::string name, int hp, float speed) : Enemy(name, hp, speed)
{
	m_type = EntityType::Boss;

	m_heightFraction = 0.6f;

	m_fireDelay = 2.0f;
	m_fireTimer = m_fireDelay;
}

// Rage phase: below 50 % health the boss fires faster.
void Boss::update(float seconds)
{
	m_animation->update(seconds);

	SDL_Texture* frame;
	float bossW;
	float bossH;

	frame = m_animation->getCurrentFrame();

	if (m_healthPoint * 2 < m_maxHealthPoint) {
		m_fireDelay = 1.2f;
	}

	if (!m_invincible) {
		if (m_fireTimer <= 0) {
			m_shotReady = true;
			m_fireTimer = m_fireDelay;
		}
		m_fireTimer -= seconds;
	}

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

void shmup::game::Boss::setAttackLevel(int level)
{
	m_attackLevel = level;
}

int shmup::game::Boss::getAttackLevel() const
{
	return m_attackLevel;
}




