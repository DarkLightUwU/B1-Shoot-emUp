#pragma once
#include <string>
#include <vector>

namespace shmup::core {

	class Level
	{

		std::vector<std::string> m_backgroundNames;
		std::vector<std::string> m_wallNames;

		std::string m_playerName;

		std::string m_bossName;

	public:

		bool open(const std::string& path);

		const std::vector<std::string>& getBackgroundNames() const;
		const std::vector<std::string>& getWallNames() const;

		const std::string& getPlayerName() const;

		const std::string& getBossName() const;
	};
}
