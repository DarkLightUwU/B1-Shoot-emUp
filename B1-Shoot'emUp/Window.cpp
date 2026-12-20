// FILE
#include "Window.h"
#include "Level.h"
#include "Entity.h"
#include "HUD.h"
#include "Menu.h"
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



using namespace shmup::core;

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

std::string Window::pickEnemyName()
{
	if (m_enemyNames.empty()) return "";

	std::uniform_int_distribution<size_t> distrubution(0, m_enemyNames.size() - 1);

	size_t index = distrubution(m_generator);

	return m_enemyNames[index];

}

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

SDL_FPoint shmup::core::Window::genEnemyCoord(int section)
{
	int windowW = 0;
	int windowH = 0;

	SDL_GetWindowSize(m_window, &windowW, &windowH);

	std::uniform_real_distribution<float> distributionX(section * sectionWidth() + 0.58f * sectionWidth(), section * sectionWidth() + 0.98f * sectionWidth());
	std::uniform_real_distribution<float> distributionY(0.15f * windowH, 0.75f * windowH);

	return SDL_FPoint{ distributionX(m_generator), distributionY(m_generator) };
}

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

void Window::update(float seconds)
{
	SDL_GetRenderOutputSize(m_renderer, &m_outputW, &m_outputH);

	if (getGameState() != GameState::Playing) return;

	float offsetMax = m_backgrounds.size() * sectionWidth() - sectionWidth();
	

	float scrollSpeed;

	bool enemyVisible = hasEnemyOnScreen(nullptr, m_offset, static_cast<float>(m_outputW));
	bool zoneBusy = hasEnemyInZone(m_offset);

	if (zoneBusy) {
		scrollSpeed = 20.0f;
	}
	else {
		scrollSpeed = 250.0f;
	}

	m_offset = m_offset + scrollSpeed * seconds;

	if (!enemyVisible) {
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


	if (m_player->consumeShot()) {
		shmup::game::Projectile* projectile = new shmup::game::Projectile("Shot", 600.0f, 0.0f, 13, shmup::game::Team::Player);

		projectile->setPosition(m_player->getCoordinateX() + m_player->getWidth() * 0.75f, m_player->getCoordinateY() + m_player->getHeight() * 0.40f);

		m_entities.push_back(projectile);
	}

	std::vector<shmup::game::Projectile*> enemyShots;

	for (shmup::game::Entity* entity : m_entities) {
		if (entity->getEntityType() == shmup::game::EntityType::Enemy && entity->isAlive()) {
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

	for (shmup::game::Projectile* shot : enemyShots) {
		m_entities.push_back(shot);
	}

	if (m_boss != nullptr) {
		if (m_offset == m_backgrounds.size() * sectionWidth() - sectionWidth()) {
			m_boss->setInvincible(false);
		}
	}

	for (shmup::game::Entity* entity : m_entities) {
		if (entity->getEntityType() == shmup::game::EntityType::Projectile && entity->isAlive()) {
			shmup::game::Projectile* shot = static_cast<shmup::game::Projectile*>(entity);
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
		if (entity->getEntityType() == shmup::game::EntityType::Enemy && entity->isAlive() && entity->isOffScreenLeft(m_offset)) {
			m_state = GameState::GameOver;
		}
	}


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

GameState shmup::core::Window::getGameState() const
{
	return m_state;
}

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

	delete m_hud;
	m_hud = new shmup::game::HUD();
}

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

	boss->setPosition((m_backgrounds.size() - 1) * sectionWidth() + sectionWidth() * 0.55f, 0.0f);
	boss->setInvincible(true);
	m_boss = boss;
	m_entities.push_back(boss);

	for (int i = 0; i < level.getEnemyPerWave().size(); i++) {
		for (int n = 0; n < level.getEnemyPerWave()[i]; n++) {
			SDL_FPoint position = genEnemyCoord(i);
			if (!spawnEnemy(position.x, position.y)) return false;
		}
	}

	return true;
}

