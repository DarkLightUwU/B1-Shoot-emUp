#pragma once
#include <string>
#include <vector>
#include <random>
#include <cstdint>

// Frees a resource with the given function, then nulls the pointer.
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

	// Global state machine of the application.
	enum class GameState{Playing,Victory,GameOver,MainMenu,LevelMenu};

	// Owns the SDL window/renderer, every entity of the current level, the HUD and the menus.
	class Window
	{
		GameState m_state = GameState::MainMenu;

		// Random generator used for enemy spawns and boss attack choice.
		std::mt19937 m_generator;

		SDL_Window* m_window = nullptr;

		SDL_Renderer* m_renderer = nullptr;

		SDL_Surface* m_logo = nullptr;

		TTF_Font* m_font = nullptr;

		std::vector<SDL_Texture*> m_backgrounds;
		std::vector<SDL_Texture*> m_walls;

		// Camera position in world coordinates (the level scrolls to the right).
		float m_offset = 0.0f;

		int m_outputW = 0;
		int m_outputH = 0;

		int m_selectedLevel = 1;

		// Level files, in the order given by assets/levels.txt.
		std::vector<std::string> m_levelPaths;

		// Owns every entity (player, enemies, boss, shots, beams, bombs).
		std::vector<shmup::game::Entity*> m_entities;

		std::vector<std::string> m_enemyNames;

		bool loadBackAsset(const std::vector<std::string>& names, std::vector<SDL_Texture*>& backAssets);

		std::string pickEnemyName();

		float sectionWidth() const;

		// Non-owning shortcuts: the objects are owned by m_entities.
		shmup::game::Player* m_player = nullptr;
		shmup::game::Boss* m_boss = nullptr;

		shmup::game::HUD* m_hud = nullptr;

		shmup::game::Menu* m_menu = nullptr;

		std::uint64_t m_lastClickTime = 0;

		bool spawnEnemy(float x, float y);

		SDL_FPoint genEnemyCoord(int section);

		// True if a living enemy (other than the given one) is visible on screen.
		bool hasEnemyOnScreen(const shmup::game::Entity* enemy,float offset ,float windowW) const;

		// True if a living enemy remains in the current zone or an earlier one.
		bool hasEnemyInZone(float offset) const;

		bool loadLevelList(const std::string& path);

		// State of the spiral attack, which fires over several frames.
		int m_spiralShotsLeft = 0;
		float m_spiralTimer = 0.0f;
		float m_spiralAngle = 0.0f;

		// One method per boss attack (chosen in update through a switch).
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

		// Test shortcut (F1): jump to the boss fight.
		void skipToBoss();

	};

}