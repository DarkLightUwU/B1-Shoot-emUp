#include "Level.h"
#include <fstream>


using namespace shmup::core;

shmup::core::Level::Level()
{
}

bool Level::open(const std::string& path)
{
	std::ifstream file(path);

	if (!file.is_open()) {
		return false;
		
	}

	m_backgroundNames.clear();
	m_wallNames.clear();

	std::string background;
	std::string wall;

	while (file >> background >> wall) {
		m_backgroundNames.push_back(background);
		m_wallNames.push_back(wall);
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
