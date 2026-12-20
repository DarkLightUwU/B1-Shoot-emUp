#pragma once
#include <string>

struct SDL_Texture;

struct SDL_Renderer;

struct TTF_Font;



namespace shmup::game {

	class Animation;

////////////////////////////////////////////////////////////////////////////
////////////             Entity              //////////////////////////////
//////////////////////////////////////////////////////////////////////////

	enum class EntityType { Projectile, Player, Enemy, Boss, Beam, Bomb, None };

	class Entity {
		
	protected:

		std::string m_name;

		float m_speed = 0;

		float m_width = 0.0f;
		float m_height = 0.0f;

		float m_screenW = 0.0f;
		float m_screenH = 0.0f;

		float m_coordinateX = 0.0f;
		float m_coordinateY = 0.0f;

		SDL_Texture* m_texture = nullptr;

		float m_heightFraction = 0.1f;

		bool m_isAlive = true;

		EntityType m_type = EntityType::None;

		bool m_invincible = false;


	public:

		Entity();
		virtual ~Entity();

		virtual void update(float seconds) = 0;

		virtual void draw(SDL_Renderer* renderer, float cameraX) const = 0;

		void setTexture(SDL_Texture* texture);

		void setPosition(float positionX, float positionY);

		float computeScale(int windowHeight, float textureHeight) const;

		void setScreenSize(float width, float height);

		bool isAlive() const;

		bool overlaps(const Entity&, float cameraX = 0.0f) const;

		bool isOffScreenLeft(float cameraX) const;

		void kill();

		float getCoordinateX() const;
		float getCoordinateY() const;

		float getHeight() const;
		float getWidth() const;

		EntityType getEntityType() const;
	};

////////////////////////////////////////////////////////////////////////////
////////////             Projectile             ///////////////////////////
//////////////////////////////////////////////////////////////////////////
	enum class Team { Player, Enemy, None };

	class Projectile final : public Entity {

		Team m_team = Team::None;

		float m_velocityX = 0.0f;
		float m_velocityY = 0.0f;

		int m_damage = 0;

		float m_accelerationY = 0.0f;

	public:
		Projectile(std::string name, float velocityX, float velocityY, int damage, Team team);

		void update(float seconds) override;

		void draw(SDL_Renderer* renderer, float cameraX) const override;

		int getDamage() const;

		Team getTeam() const;

		void setAccelerationY(float acceleration);


	};

////////////////////////////////////////////////////////////////////////////
////////////             Character              ///////////////////////////
//////////////////////////////////////////////////////////////////////////
	class Character : public Entity {
	protected:

		int m_maxHealthPoint = 0;
		int m_healthPoint = 0;
		

		Animation* m_animation = nullptr;

	public:
		Character(std::string name, int hp,float speed);

		~Character();

		bool loadAnimation(const std::string& path, SDL_Renderer* renderer);

		int getMaxHealthPoint() const;

		int getHealthPoint() const;

		void takeDamage(int damage);

		void setInvincible(bool value);

		
	};

////////////////////////////////////////////////////////////////////////////
////////////             Player              //////////////////////////////
//////////////////////////////////////////////////////////////////////////
	class Player final : public Character {

		float m_fireDelay = 0.4f;
		float m_fireTimer = 0.0f;

		bool m_shotReady = false;

	public:
		Player(std::string name, int hp, float speed);

		void update(float seconds) override;

		void draw(SDL_Renderer* renderer, float cameraX) const override;



		bool consumeShot();

	};

////////////////////////////////////////////////////////////////////////////
////////////             Enemy              ///////////////////////////////
//////////////////////////////////////////////////////////////////////////

	class Enemy : public Character {
	protected:

		float m_fireDelay = 1.6f;
		float m_fireTimer = 0.0f;

		bool m_shotReady = false;

	public:

		Enemy(std::string name, int hp, float speed);

		void update(float seconds) override;

		virtual void draw(SDL_Renderer* renderer, float cameraX) const override;

		bool consumeShot();

		
	};

////////////////////////////////////////////////////////////////////////////
////////////             BOSS              ////////////////////////////////
//////////////////////////////////////////////////////////////////////////
	class Boss final : public Enemy {

		int m_attackLevel = 1;

	public:

		Boss(std::string name, int hp, float speed = 0);

		void update(float seconds) override;

		void draw(SDL_Renderer* renderer, float cameraX) const override;

		void setAttackLevel(int level);

		int getAttackLevel() const;
		
	};
}