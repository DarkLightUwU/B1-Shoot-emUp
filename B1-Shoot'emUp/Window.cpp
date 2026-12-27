// FILE
#include "Window.h"
#include "Level.h"
#include "Entity.h"
#include "HUD.h"
#include "Menu.h"
#include "Beam.h"
#include "Bomb.h"
// LIBRARY
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>
// STANDARD
#include <string>
#include <vector>
#include <iostream>
#include <random>
#include <fstream>
#include <cmath>



using namespace shmup::core;

// Loads each PNG of the list into a texture.
bool shmup::core::Window::loadBackAsset(const std::vector<std::string>& names, std::vector<SDL_Texture*>& backAssets)
{
	for (const std::string& name : names) {

		std::string path = "assets/background/zone/" + name;

		SDL_Surface* surface = SDL_LoadPNG(path.c_str());

		if (surface == nullptr) {
			return false;
		}

		SDL_Texture* texture(SDL_CreateTextureFromSurface(m_renderer, surface));

		if (texture == nullptr) {
			SDL_DestroySurface(surface);
			return false;
		}

		backAssets.push_back(texture);

		SDL_DestroySurface(surface);
	}

	return true;
}

// Picks a random enemy sprite among those allowed by the level file.
std::string Window::pickEnemyName()
{
	if (m_enemyNames.empty()) return "";

	std::uniform_int_distribution<size_t> distrubution(0, m_enemyNames.size() - 1);

	size_t index = distrubution(m_generator);

	return m_enemyNames[index];

}

// Width of one background section once scaled to the window height
float Window::sectionWidth() const
{
	int windowH;
	int windowW;

	float tw;
	float th;

	SDL_GetWindowSize(m_window, &windowW, &windowH);

	SDL_GetTextureSize(m_backgrounds[0], &tw, &th);

	float ratio = windowH / th;

	float widthDisplay = tw * ratio;

	return widthDisplay;
}


// Creates an enemy at world position (x, y); the Window owns it.
bool shmup::core::Window::spawnEnemy(float x, float y)
{
	shmup::game::Enemy* enemy = new shmup::game::Enemy("Eater", 33, 0);

	if (!enemy->loadAnimation("assets/Entity/" + pickEnemyName(), m_renderer)) {
		delete enemy;
		return false;
	}

	enemy->setPosition(x, y);

	m_entities.push_back(enemy);
	return true;
}

// Random position inside the given zone (kept away from the walls).
SDL_FPoint shmup::core::Window::genEnemyCoord(int section)
{
	int windowW = 0;
	int windowH = 0;

	SDL_GetWindowSize(m_window, &windowW, &windowH);

	std::uniform_real_distribution<float> distributionX(section * sectionWidth() + 0.58f * sectionWidth(), section * sectionWidth() + 0.98f * sectionWidth());
	std::uniform_real_distribution<float> distributionY(0.15f * windowH, 0.75f * windowH);

	return SDL_FPoint{ distributionX(m_generator), distributionY(m_generator) };
}

// screenX = world x - camera; the enemy is visible if it overlaps [0, windowW].
bool shmup::core::Window::hasEnemyOnScreen(const shmup::game::Entity* enemy, float offset, float windowW) const
{
	for (shmup::game::Entity* entity : m_entities) {
		if (entity->getEntityType() == shmup::game::EntityType::Enemy && entity->isAlive()) {
			float screenX = entity->getCoordinateX() - offset;
			bool isOnScreen = screenX + entity->getWidth() > 0 && screenX < windowW;
			if (isOnScreen && entity != enemy) {
				return true;
			}
		}
	}
	return false;

}

// Compares the zone index of each living enemy with the camera zone.
bool shmup::core::Window::hasEnemyInZone(float offset) const
{
	int zone = static_cast<int>(offset / sectionWidth());

	for (shmup::game::Entity* entity : m_entities) {
		if (entity->getEntityType() == shmup::game::EntityType::Enemy && entity->isAlive()) {
			int enemyZone = static_cast<int>(entity->getCoordinateX() / sectionWidth());
			if (enemyZone <= zone) {
				return true;
			}
		}
	}
	return false;

}

// Reads the global file that gives the order of the levels.
bool shmup::core::Window::loadLevelList(const std::string& path)
{
	std::ifstream file(path);

	if (!file.is_open()) {
		return false;

	}

	m_levelPaths.clear();

	std::string levelPath;

	while (file >> levelPath) {
		m_levelPaths.push_back("assets/" + levelPath);
	}
	return !m_levelPaths.empty();
}

// Attack 0: fan of 5 straight shots with different vertical speeds.
void Window::spawnBossFan(std::vector<shmup::game::Projectile*>& shots)
{
	float bossScreenX = m_boss->getCoordinateX() - m_offset;
	float bossMiddleY = m_boss->getCoordinateY() + m_boss->getHeight() * 0.5f;

	float speedsY[5] = { -200.0f, -100.0f, 0.0f, 100.0f, 200.0f };

	for (int i = 0; i < 5; i++) {
		shmup::game::Projectile* projectile = new shmup::game::Projectile("Shot", -300.0f, speedsY[i], 12, shmup::game::Team::Enemy);
		projectile->setPosition(bossScreenX, bossMiddleY);
		shots.push_back(projectile);
	}
}

// Attack 1: one shot aimed at the player.
void Window::spawnBossAimedShot(std::vector<shmup::game::Projectile*>& shots)
{
	float bossScreenX = m_boss->getCoordinateX() - m_offset;
	float bossMiddleY = m_boss->getCoordinateY() + m_boss->getHeight() * 0.5f;

	float playerMiddleX = m_player->getCoordinateX() + m_player->getWidth() * 0.5f;
	float playerMiddleY = m_player->getCoordinateY() + m_player->getHeight() * 0.5f;

	float dx = playerMiddleX - bossScreenX;
	float dy = playerMiddleY - bossMiddleY;
	float length = std::sqrt(dx * dx + dy * dy);

	if (length == 0.0f) return;

	float speed = 300.0f;

	shmup::game::Projectile* projectile = new shmup::game::Projectile("Shot", dx / length * speed, dy / length * speed, 12, shmup::game::Team::Enemy);
	projectile->setPosition(bossScreenX, bossMiddleY);
	shots.push_back(projectile);
}

// Attack 2: half circle of shots. The angle is in radians; cos/sin give the velocity
void Window::spawnBossHalfCircle(std::vector<shmup::game::Projectile*>& shots)
{
	float bossScreenX = m_boss->getCoordinateX() - m_offset;
	float bossMiddleY = m_boss->getCoordinateY() + m_boss->getHeight() * 0.5f;

	const float pi = 3.14159265f;
	const int count = 9;
	float speed = 300.0f;

	for (int i = 0; i < count; i++) {
		float angle = pi / 2.0f + i * pi / (count - 1);
		shmup::game::Projectile* projectile = new shmup::game::Projectile("Shot", std::cos(angle) * speed, std::sin(angle) * speed, 12, shmup::game::Team::Enemy);
		projectile->setPosition(bossScreenX, bossMiddleY);
		shots.push_back(projectile);
	}
}

// Attack 3: shots with a vertical acceleration, so they follow curved paths.
void Window::spawnBossCurve(std::vector<shmup::game::Projectile*>& shots)
{
	float bossScreenX = m_boss->getCoordinateX() - m_offset;
	float bossMiddleY = m_boss->getCoordinateY() + m_boss->getHeight() * 0.5f;

	for (int i = 0; i < 6; i++) {
		shmup::game::Projectile* projectile = new shmup::game::Projectile("Shot", -350.0f, 0.0f, 12, shmup::game::Team::Enemy);
		projectile->setAccelerationY((i - 2.5f) * 120.0f);
		projectile->setPosition(bossScreenX, bossMiddleY);
		shots.push_back(projectile);
	}
}

// Attack 4: a wall of shots with a gap of 3 rows at a random place.
void Window::spawnBossWall(std::vector<shmup::game::Projectile*>& shots)
{
	float bossScreenX = m_boss->getCoordinateX() - m_offset;

	const int rows = 18;
	float rowHeight = m_outputH / static_cast<float>(rows);

	std::uniform_int_distribution<int> distribution(1, rows - 5);
	int gapStart = distribution(m_generator);

	for (int i = 0; i < rows; i++) {
		if (i >= gapStart && i < gapStart + 3) continue;

		shmup::game::Projectile* projectile = new shmup::game::Projectile("Shot", -250.0f, 0.0f, 12, shmup::game::Team::Enemy);
		projectile->setPosition(bossScreenX, i * rowHeight + rowHeight * 0.5f);
		shots.push_back(projectile);
	}
}

// Attack 5: two vertical beams, one on the player and one random.
void Window::spawnBossBeams()
{
	float beamWidth = 0.07f * m_outputW;
	float playerMiddleX = m_player->getCoordinateX() + m_player->getWidth() * 0.5f;

	std::uniform_real_distribution<float> distributionX(0.05f * m_outputW, 0.5f * m_outputW);

	shmup::game::Beam* aimed = new shmup::game::Beam(playerMiddleX - beamWidth * 0.5f, 25);
	shmup::game::Beam* random = new shmup::game::Beam(distributionX(m_generator), 25);

	m_entities.push_back(aimed);
	m_entities.push_back(random);
}

// Attack 6: six circles of random size; bigger circles charge longer.
void Window::spawnBossBombs()
{
	std::uniform_real_distribution<float> distributionX(0.08f * m_outputW, 0.6f * m_outputW);
	std::uniform_real_distribution<float> distributionY(0.15f * m_outputH, 0.85f * m_outputH);
	std::uniform_real_distribution<float> distributionRadius(60.0f, 160.0f);

	for (int i = 0; i < 6; i++) {
		float x = distributionX(m_generator);
		float y = distributionY(m_generator);
		float radius = distributionRadius(m_generator);

		m_entities.push_back(new shmup::game::Bomb(x, y, radius, 1.2f + radius * 0.01f, 25));
	}
}

// Attack 8: summons enemies, but never more than 3 living ones at the same time.
void Window::spawnBossSummon()
{
	int livingEnemies = 0;
	for (shmup::game::Entity* entity : m_entities) {
		if (entity->getEntityType() == shmup::game::EntityType::Enemy && entity->isAlive()) {
			livingEnemies++;
		}
	}
	if (livingEnemies >= 3) return;

	float worldX = m_offset + m_outputW * 0.6f;

	for (int i = 0; i < 2; i++) {
		spawnEnemy(worldX, (0.25f + 0.3f * i) * m_outputH);
	}
}

// Attack 7: starts the spiral; its shots are fired one by one in update().
void Window::startBossSpiral()
{
	m_spiralShotsLeft = 30;
	m_spiralAngle = 3.14159265f / 2.0f;
	m_spiralTimer = 0.0f;
}

// Creates the window, renderer, font, menu and HUD, then loads the first level.
Window::Window()
{
	std::random_device device;
	m_generator.seed(device());

	SDL_Window* Window = SDL_CreateWindow("Core Digger", 1920, 900, SDL_WINDOW_FULLSCREEN);

	if (Window == nullptr) {
		std::cout << SDL_GetError();
	}

	m_window = Window;

	if (m_window != nullptr) {
		m_renderer = SDL_CreateRenderer(m_window, nullptr);


		if (m_renderer == nullptr) {
			std::cout << SDL_GetError();
		}
	}

	m_logo = SDL_LoadPNG("assets/logo.png");

	if (m_logo == nullptr) {
		std::cout << SDL_GetError();
	}

	SDL_SetWindowIcon(Window, m_logo);

	m_font = TTF_OpenFont("assets/font/Oxanium-regular.ttf", 48);

	if (m_font == nullptr) {
		std::cout << SDL_GetError();
	}

	m_menu = new shmup::game::Menu(m_renderer);

	shmup::game::HUD* hud = new shmup::game::HUD();

	m_hud = hud;

	if (loadLevelList("assets/levels.txt")) {
		loadLevel(m_levelPaths[0]);
	}

}


// Releases everything this class owns.
Window::~Window()
{
	if (m_menu != nullptr) {
		delete m_menu;
		m_menu = nullptr;
	}
	SAFE_DELETE(m_logo, SDL_DestroySurface);
	for (SDL_Texture* background : m_backgrounds) {
		SAFE_DELETE(background, SDL_DestroyTexture)
	}
	for (SDL_Texture* wall : m_walls) {
		SAFE_DELETE(wall, SDL_DestroyTexture)
	}
	for (shmup::game::Entity* entity : m_entities) {

		delete entity;
		entity = nullptr;
	}
	SAFE_DELETE(m_renderer, SDL_DestroyRenderer);
	SAFE_DELETE(m_window, SDL_DestroyWindow);
	SAFE_DELETE(m_font, TTF_CloseFont);
	delete m_hud;
	m_hud = nullptr;

}

bool Window::isLoaded() const
{
	return m_window != nullptr && m_renderer != nullptr && m_font != nullptr && !m_backgrounds.empty() && !m_walls.empty() && m_backgrounds.size() == m_walls.size() && !m_entities.empty() && m_logo != nullptr;

}

// Draws the current state: menus, or the level (background, entities, walls, HUD, end screen).
void Window::draw() const
{
	if (getGameState() == GameState::MainMenu) {
		SDL_Color White{ 255,255,255,255 };
		SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 255);
		SDL_RenderClear(m_renderer);
		m_menu->drawMainMenu(m_renderer, m_font, static_cast<float>(m_outputW), static_cast<float>(m_outputH));
		SDL_RenderPresent(m_renderer);
		return;
	}

	if (getGameState() == GameState::LevelMenu) {
		SDL_Color White{ 255,255,255,255 };
		SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 255);
		SDL_RenderClear(m_renderer);
		m_menu->drawLevelMenu(m_renderer, m_font, static_cast<float>(m_outputW), static_cast<float>(m_outputH), m_selectedLevel);
		SDL_RenderPresent(m_renderer);
		return;
	}

	SDL_Color White{ 255,255,255,255 };

	SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 255);

	SDL_RenderClear(m_renderer);

	displayBackground(m_backgrounds);

	for (shmup::game::Entity* entity : m_entities) {
		entity->draw(m_renderer, m_offset);

	}

	displayBackground(m_walls);
	if (m_offset == m_backgrounds.size() * sectionWidth() - sectionWidth()) {
		m_hud->draw(m_renderer, m_font, m_boss, m_player);
	}
	else {
		m_hud->draw(m_renderer, m_font, nullptr, m_player);
	}

	if (getGameState() == GameState::Victory) {
		m_menu->drawEndMenu(m_renderer, m_font, static_cast<float>(m_outputW), static_cast<float>(m_outputH), shmup::game::MenuState::Victory);
	}
	else if (getGameState() == GameState::GameOver) {
		m_menu->drawEndMenu(m_renderer, m_font, static_cast<float>(m_outputW), static_cast<float>(m_outputH), shmup::game::MenuState::GameOver);
	}



	SDL_RenderPresent(m_renderer);
}

// Draws the sections side by side, shifted by the camera offset.
void Window::displayBackground(const std::vector<SDL_Texture*>& texture) const
{
	int windowW = 0;
	int windowH = 0;

	float textureW = 0.0f;
	float textureH = 0.0f;

	SDL_GetWindowSize(m_window, &windowW, &windowH);

	for (int i = 0; i < texture.size(); i++) {


		SDL_GetTextureSize(texture[i], &textureW, &textureH);

		float ratio = windowH / textureH;

		float screenW = textureW * ratio;
		float screenH = textureH * ratio;

		SDL_FRect rect{ i * screenW - m_offset, 0.0f, screenW, screenH };

		SDL_RenderTexture(m_renderer, texture[i], nullptr, &rect);

	}
}

// One step of the game loop: scrolling, entity updates, spawns, collisions, clean-up.
void Window::update(float seconds)
{
	SDL_GetRenderOutputSize(m_renderer, &m_outputW, &m_outputH);

	if (getGameState() != GameState::Playing) return;

	// Last camera position: the boss zone.
	float offsetMax = m_backgrounds.size() * sectionWidth() - sectionWidth();
	
	float scrollSpeed;

	bool atBoss = m_offset >= offsetMax;
	bool enemyVisible = hasEnemyOnScreen(nullptr, m_offset, static_cast<float>(m_outputW));
	bool zoneBusy = hasEnemyInZone(m_offset);

	// The camera scrolls slowly while enemies remain in the zone, and fast once it is cleared.
	if (zoneBusy) {
		scrollSpeed = 20.0f;
	}
	else {
		scrollSpeed = 250.0f;
	}

	m_offset = m_offset + scrollSpeed * seconds;

	// Enemy shots disappear when no enemy is visible (except during the boss fight).
	if (!enemyVisible && !atBoss) {
		for (shmup::game::Entity* entity : m_entities) {
			if (entity->getEntityType() == shmup::game::EntityType::Projectile) {
				shmup::game::Projectile* shot = static_cast<shmup::game::Projectile*>(entity);
				if (shot->getTeam() == shmup::game::Team::Enemy) {
					shot->kill();
				}
			}
		}
	}

	if (m_offset > offsetMax) m_offset = offsetMax;

	for (shmup::game::Entity* entity : m_entities) {
		entity->setScreenSize(static_cast<float>(m_outputW), static_cast<float>(m_outputH));
		entity->update(seconds);

	}


	// Automatic player shot, created in screen coordinates.
	if (m_player->consumeShot()) {
		shmup::game::Projectile* projectile = new shmup::game::Projectile("Shot", 600.0f, 0.0f, 13, shmup::game::Team::Player);

		projectile->setPosition(m_player->getCoordinateX() + m_player->getWidth() * 0.75f, m_player->getCoordinateY() + m_player->getHeight() * 0.40f);

		m_entities.push_back(projectile);
	}

	// New shots are collected here and added after the loops (never push_back while iterating).
	std::vector<shmup::game::Projectile*> enemyShots;

	for (shmup::game::Entity* entity : m_entities) {
		if (entity->getEntityType() == shmup::game::EntityType::Enemy && entity->isAlive()) {
			// Visible enemies shoot when their timer is ready.
			shmup::game::Enemy* enemy = static_cast<shmup::game::Enemy*>(entity);

			float screenX = enemy->getCoordinateX() - m_offset;
			bool isOnScreen = screenX + enemy->getWidth() > 0 && screenX < m_outputW;

			if (isOnScreen && enemy->consumeShot()) {
				shmup::game::Projectile* projectile = new shmup::game::Projectile("Shot", -300.0f, 0.0f, 12, shmup::game::Team::Enemy);
				projectile->setPosition(screenX, enemy->getCoordinateY() + enemy->getHeight() * 0.40f);
				enemyShots.push_back(projectile);
			}
		}
	}

	// Boss 1 only fires the fan; from attack level 2 the boss picks a random attack.
	if (m_boss != nullptr && m_boss->consumeShot()) {
		int attack = 0;

		if (m_boss->getAttackLevel() >= 2) {
			std::uniform_int_distribution<int> distribution(0, 8);
			attack = distribution(m_generator);
		}

		// Dispatch to the method of the chosen attack.
		switch (attack) {
		case 0: spawnBossFan(enemyShots); break;
		case 1: spawnBossAimedShot(enemyShots); break;
		case 2: spawnBossHalfCircle(enemyShots); break;
		case 3: spawnBossCurve(enemyShots); break;
		case 4: spawnBossBeams(); break;
		case 5: spawnBossWall(enemyShots); break;
		case 6: spawnBossBombs(); break;
		case 7: startBossSpiral(); break;
		case 8: spawnBossSummon(); break;
		}
	}

	// Spiral attack: one shot every 0.07 s, rotating the angle each time.
	if (m_spiralShotsLeft > 0 && m_boss != nullptr) {
		m_spiralTimer -= seconds;

		if (m_spiralTimer <= 0.0f) {
			float bossScreenX = m_boss->getCoordinateX() - m_offset;
			float bossMiddleY = m_boss->getCoordinateY() + m_boss->getHeight() * 0.5f;
			float speed = 300.0f;

			shmup::game::Projectile* projectile = new shmup::game::Projectile("Shot", std::cos(m_spiralAngle) * speed, std::sin(m_spiralAngle) * speed, 12, shmup::game::Team::Enemy);
			projectile->setPosition(bossScreenX, bossMiddleY);
			enemyShots.push_back(projectile);

			m_spiralAngle += 0.35f;
			m_spiralShotsLeft--;
			m_spiralTimer = 0.07f;
		}
	}

	// Transfer the new shots to the entity list.
	for (shmup::game::Projectile* shot : enemyShots) {
		m_entities.push_back(shot);
	}

	// The boss becomes vulnerable once the camera reaches the boss zone.
	if (m_boss != nullptr && m_offset >= offsetMax) {
		m_boss->setInvincible(false);
	}

	for (shmup::game::Entity* entity : m_entities) {
		if (entity->getEntityType() == shmup::game::EntityType::Projectile && entity->isAlive()) {
			shmup::game::Projectile* shot = static_cast<shmup::game::Projectile*>(entity);
			// Player shots hurt enemies and the boss (the enemy is converted from world to screen by overlaps).
			if (shot->getTeam() == shmup::game::Team::Player) {
				for (shmup::game::Entity* character : m_entities) {
					if (character->getEntityType() == shmup::game::EntityType::Enemy || character->getEntityType() == shmup::game::EntityType::Boss) {
						shmup::game::Enemy* enemy = static_cast<shmup::game::Enemy*>(character);
						if (shot->overlaps(*enemy, m_offset)) {
							enemy->takeDamage(shot->getDamage());
							shot->kill();


							if (enemy->getHealthPoint() == 0) {
								enemy->kill();
								m_hud->addScore();
							}
							break;
						}
					}
				}
			}
			// Enemy shots hurt the player.
			else if (shot->getTeam() == shmup::game::Team::Enemy && m_player != nullptr) {
				if (shot->overlaps(*m_player)) {
					m_player->takeDamage(shot->getDamage());
					shot->kill();

					if (m_player->getHealthPoint() == 0) {
						m_state = GameState::GameOver;
					}
				}
			}
		}
	}

	for (shmup::game::Entity* entity : m_entities) {
		// Game over if an enemy slips behind the camera.
		if (entity->getEntityType() == shmup::game::EntityType::Enemy && entity->isAlive() && entity->isOffScreenLeft(m_offset)) {
			m_state = GameState::GameOver;
		}
	}

	// Damage of beams and bombs; they only hurt during their dangerous phase and only once.
	if (m_player != nullptr) {
		for (shmup::game::Entity* entity : m_entities) {
			if (!entity->isAlive()) continue;

			if (entity->getEntityType() == shmup::game::EntityType::Beam) {
				shmup::game::Beam* beam = static_cast<shmup::game::Beam*>(entity);
				if (beam->isDangerous() && !beam->hasHit() && beam->overlaps(*m_player)) {
					m_player->takeDamage(beam->getDamage());
					beam->markHit();
				}
			}
			else if (entity->getEntityType() == shmup::game::EntityType::Bomb) {
				shmup::game::Bomb* bomb = static_cast<shmup::game::Bomb*>(entity);
				if (bomb->isExploding() && !bomb->hasHit() && bomb->touches(*m_player)) {
					m_player->takeDamage(bomb->getDamage());
					bomb->markHit();
				}
			}
		}

		if (m_player->getHealthPoint() == 0) {
			m_state = GameState::GameOver;
		}
	}

	// Clean-up: delete dead entities, iterating backwards so erase() is safe.
	for (int i = static_cast<int>(m_entities.size()) - 1; i >= 0; i--) {
		if (!m_entities[i]->isAlive()) {
			if (m_entities[i]->getEntityType() == shmup::game::EntityType::Boss) {
				m_boss = nullptr;
				m_state = GameState::Victory;
			}
			delete m_entities[i];
			m_entities.erase(m_entities.begin() + i);
		}
	}
}

// Simple getter on the state machine.
GameState shmup::core::Window::getGameState() const
{
	return m_state;
}

// Mouse clicks, interpreted according to the current state (menus and end screens).
void shmup::core::Window::handleClick(float x, float y)
{
	if (getGameState() == GameState::Playing) return;

	if (SDL_GetTicks() - m_lastClickTime < 200) return;

	shmup::game::MenuState buttonClicked = shmup::game::MenuState::None;

	buttonClicked = m_menu->getButtonAt(x, y, static_cast<float>(m_outputW), static_cast<float>(m_outputH));

	if (m_state == GameState::MainMenu) {
		if (buttonClicked == shmup::game::MenuState::Play) {
			m_lastClickTime = SDL_GetTicks();
			m_state = GameState::LevelMenu;
		}

		else if (buttonClicked == shmup::game::MenuState::Exit) {
			SDL_Event quitEvent;
			quitEvent.type = SDL_EVENT_QUIT;
			SDL_PushEvent(&quitEvent);
		}

	}
	else if (m_state == GameState::Victory || m_state == GameState::GameOver) {
		if (buttonClicked == shmup::game::MenuState::Play) {
			m_lastClickTime = SDL_GetTicks();
			unloadLevel();
			m_state = GameState::MainMenu;
		}

		else if (buttonClicked == shmup::game::MenuState::Exit) {
			SDL_Event quitEvent;
			quitEvent.type = SDL_EVENT_QUIT;
			SDL_PushEvent(&quitEvent);
		}
	}
	else if (m_state == GameState::LevelMenu) {
		buttonClicked = m_menu->getLevelButtonAt(x, y, static_cast<float>(m_outputW), static_cast<float>(m_outputH));
		if (buttonClicked == shmup::game::MenuState::Back) {
			m_lastClickTime = SDL_GetTicks();
			m_state = GameState::MainMenu;
		}
		else if (buttonClicked == shmup::game::MenuState::StartLevel) {
			m_lastClickTime = SDL_GetTicks();
			int index = m_selectedLevel - 1;
			if (index < 0 || index >= static_cast<int>(m_levelPaths.size())) {
				return;
			}
			unloadLevel();
			if (!loadLevel(m_levelPaths[index])) {
				m_state = GameState::LevelMenu;
			}
			else {
				m_state = GameState::Playing;
			}
		}
		else if (buttonClicked == shmup::game::MenuState::SelectLevel1) {
			m_lastClickTime = SDL_GetTicks();
			m_selectedLevel = 1;
		}
		else if (buttonClicked == shmup::game::MenuState::SelectLevel2) {
			m_lastClickTime = SDL_GetTicks();
			m_selectedLevel = 2;
		}
	}

}

// Frees everything that belongs to the current level and resets the camera and the HUD.
void Window::unloadLevel()
{
	for (shmup::game::Entity* entity : m_entities) {
		delete entity;
	}
	m_entities.clear();
	m_player = nullptr;
	m_boss = nullptr;

	for (SDL_Texture* background : m_backgrounds) {
		SDL_DestroyTexture(background);
	}
	m_backgrounds.clear();

	for (SDL_Texture* wall : m_walls) {
		SDL_DestroyTexture(wall);
	}
	m_walls.clear();

	m_enemyNames.clear();
	m_offset = 0.0f;
	m_spiralShotsLeft = 0;

	delete m_hud;
	m_hud = new shmup::game::HUD();
}

// Test shortcut: put the camera in the boss zone and kill all normal enemies.
void shmup::core::Window::skipToBoss()
{
	if (getGameState() != GameState::Playing) return;

	m_offset = m_backgrounds.size() * sectionWidth() - sectionWidth();

	for (shmup::game::Entity* entity : m_entities) {
		if (entity->getEntityType() == shmup::game::EntityType::Enemy) {
			entity->kill();
		}
	}
}

// Builds a level from its text file: backgrounds, player, boss and enemies.
bool Window::loadLevel(const std::string& path)
{
	Level level;

	if (!level.open(path)) {
		return false;
	}

	m_enemyNames = level.getEnemyNames();

	loadBackAsset(level.getBackgroundNames(), m_backgrounds);

	for (SDL_Texture* background : m_backgrounds) {
		SDL_SetTextureColorMod(background, 72, 72, 72);
	}

	loadBackAsset(level.getWallNames(), m_walls);

	shmup::game::Player* player = new shmup::game::Player("Player", 100, 300.0f);

	if (!player->loadAnimation("assets/Entity/" + level.getPlayerName(), m_renderer)) {
		delete player;
		return false;
	}

	m_player = player;
	m_entities.push_back(player);

	shmup::game::Boss* boss = new shmup::game::Boss("The Heart", 1220, 0.0f);

	if (!boss->loadAnimation("assets/Entity/" + level.getBossName(), m_renderer)) {
		delete boss;
		return false;
	}

	// Attack pattern chosen by the "bossattack" keyword of the level file.
	boss->setAttackLevel(level.getBossAttackLevel());
	boss->setPosition((m_backgrounds.size() - 1) * sectionWidth() + sectionWidth() * 0.55f, 0.0f);
	boss->setInvincible(true);
	m_boss = boss;
	m_entities.push_back(boss);

	// Spawns the number of enemies requested for each zone.
	for (int i = 0; i < level.getEnemyPerWave().size(); i++) {
		for (int n = 0; n < level.getEnemyPerWave()[i]; n++) {
			SDL_FPoint position = genEnemyCoord(i);
			if (!spawnEnemy(position.x, position.y)) return false;
		}
	}

	return true;
}

