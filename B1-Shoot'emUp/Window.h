#pragma once
#include <string>
#include <vector>
#include <random>
#include <cstdint>

#define SAFE_DELETE(X, CALLEE) { if(X) { CALLEE(X); X = nullptr; } }

namespace shmup::game {
	class Animation;
	class Entity;
	class Player;
	class Boss;
	class HUD;
	class Projectile;

	class Menu;
}


struct SDL_Window;
struct SDL_Renderer;
struct TTF_Font;
struct SDL_Texture;
struct SDL_Surface;
struct SDL_FPoint;

namespace shmup::core {

	enum class GameState{Playing,Victory,GameOver,MainMenu,LevelMenu};

	class Window
	{
		GameState m_state = GameState::MainMenu;

		std::mt19937 m_generator;

		SDL_Window* m_window = nullptr;

		SDL_Renderer* m_renderer = nullptr;

		SDL_Surface* m_logo = nullptr;

		TTF_Font* m_font = nullptr;

		std::vector<SDL_Texture*> m_backgrounds;
		std::vector<SDL_Texture*> m_walls;

		float m_offset = 0.0f;

		int m_outputW = 0;
		int m_outputH = 0;

		int m_selectedLevel = 1;

		std::vector<std::string> m_levelPaths;

		std::vector<shmup::game::Entity*> m_entities;

		std::vector<std::string> m_enemyNames;

		bool loadBackAsset(const std::vector<std::string>& names, std::vector<SDL_Texture*>& backAssets);

		std::string pickEnemyName();

		float sectionWidth() const;

		shmup::game::Player* m_player = nullptr;
		shmup::game::Boss* m_boss = nullptr;

		shmup::game::HUD* m_hud = nullptr;

		shmup::game::Menu* m_menu = nullptr;

		std::uint64_t m_lastClickTime = 0;

		bool spawnEnemy(float x, float y);

		SDL_FPoint genEnemyCoord(int section);

		bool hasEnemyOnScreen(const shmup::game::Entity* enemy,float offset ,float windowW) const;

		bool hasEnemyInZone(float offset) const;

		bool loadLevelList(const std::string& path);

		int m_spiralShotsLeft = 0;
		float m_spiralTimer = 0.0f;
		float m_spiralAngle = 0.0f;

		void spawnBossFan(std::vector<shmup::game::Projectile*>& shots);

		void spawnBossAimedShot(std::vector<shmup::game::Projectile*>& shots);

		void spawnBossHalfCircle(std::vector<shmup::game::Projectile*>& shots);

		void spawnBossCurve(std::vector<shmup::game::Projectile*>& shots);

		void spawnBossWall(std::vector<shmup::game::Projectile*>& shots);

		void spawnBossBeams();

		void spawnBossBombs();

		void spawnBossSummon();

		void startBossSpiral();

	public:

		Window();

		~Window();

		bool isLoaded() const;

		void draw() const;

		void displayBackground(const std::vector<SDL_Texture*>& texture) const;

		void update(float seconds);

		GameState getGameState() const;

		void handleClick(float x, float y);

		bool loadLevel(const std::string& path);

		void unloadLevel();

		void skipToBoss();

	};

}