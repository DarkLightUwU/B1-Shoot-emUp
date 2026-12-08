#pragma once
#include <string>

struct SDL_Texture;

struct SDL_Renderer;



namespace shmup::game {

	class Animation;

	class Entity {
		
	protected:

		std::string m_name;

		float m_speed = 0;

		float m_width = 0.0f;
		float m_height = 0.0f;

		float m_coordinateX = 0.0f;
		float m_coordinateY = 0.0f;

		SDL_Texture* m_texture = nullptr;


	public:

		Entity();
		virtual ~Entity();

		virtual void update(float seconds) = 0;

		virtual void draw(SDL_Renderer* renderer) const = 0;

		void setTexture(SDL_Texture* texture);
		
	};

	class Projectile final : public Entity {


	public:
		Projectile(std::string name, float speed);

		void update(float seconds) override;

		void draw(SDL_Renderer* renderer) const override;


	};

	class Character : public Entity {

	protected:

		int m_healthPoint = 0;

		Animation* m_animation = nullptr;

	public:
		Character(std::string name, int hp,float speed);

		~Character();

		bool loadAnimation(const std::string& path, SDL_Renderer* renderer);

		int getHealthPoint() const;

		
	};

	class Player final : public Character {

	public:
		Player(std::string name, int hp, float speed);

		void update(float seconds) override;

		void draw(SDL_Renderer* renderer) const override;

	};

	class Enemy : public Character {

	public:

		Enemy(std::string name, int hp, float speed);

		void update(float seconds) override;

		virtual void draw(SDL_Renderer* renderer) const override;


	};

	class Boss final : public Enemy {


	public:

		Boss(std::string name, int hp, float speed = 0);

		void update(float seconds) override;

		void draw(SDL_Renderer* renderer) const override;

		


	};
}