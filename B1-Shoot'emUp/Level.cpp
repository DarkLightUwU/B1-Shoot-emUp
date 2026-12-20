#include "Level.h"
#include <fstream>


using namespace shmup::core;


// Keywords: background, player, boss, enemy, bossattack.
bool Level::open(const std::string& path)
{
	std::ifstream file(path);

	if (!file.is_open()) {
		return false;

	}

	m_backgroundNames.clear();
	m_wallNames.clear();
	m_enemyPerWave.clear();
	m_playerName.clear();
	m_bossName.clear();
	m_enemyNames.clear();

	std::string background;
	std::string wall;
	int enemies = 0;

	std::string enemy;

	std::string keyword;

	// Read keyword by keyword, then its arguments with operator>>.
	while (file >> keyword) {
		if (keyword == "background") {
			file >> background >> wall >> enemies;
			m_backgroundNames.push_back(background);
			m_wallNames.push_back(wall);
			m_enemyPerWave.push_back(enemies);

		}
		else if (keyword == "player") {
			file >> m_playerName;
		}
		else if (keyword == "boss") {
			file >> m_bossName;
		}
		else if (keyword == "enemy") {
			file >> enemy;
			m_enemyNames.push_back(enemy);
		}
		else if (keyword == "bossattack") { 
			file >> m_bossAttackLevel; 
		}

	}
	return true;
}

const std::vector<std::string>& Level::getBackgroundNames() const
{
	return m_backgroundNames;
}

const std::vector<std::string>& Level::getWallNames() const
{
	return m_wallNames;
}

const std::string& Level::getPlayerName() const
{
	return m_playerName;
}

const std::string& Level::getBossName() const
{
	return m_bossName;
}

const std::vector<std::string>& Level::getEnemyNames() const
{
	return m_enemyNames;
}

const std::vector<int>& shmup::core::Level::getEnemyPerWave() const
{
	return m_enemyPerWave;
}

int Level::getBossAttackLevel() const
{
	return m_bossAttackLevel;
}

