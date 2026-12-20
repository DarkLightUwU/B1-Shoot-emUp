#pragma once
#include <string>
#include <vector>

namespace shmup::core {

	// Data of one level, read from a .txt file (one keyword per entry).
	class Level
	{

		// One entry per zone: background, wall and number of enemies.
		std::vector<std::string> m_backgroundNames;
		std::vector<std::string> m_wallNames;
		std::vector<int> m_enemyPerWave;

		std::string m_playerName;

		std::string m_bossName;

		std::vector<std::string> m_enemyNames;

		// 1 = fan only; 2 or more = all boss attacks.
		int m_bossAttackLevel = 1;


	public:

		// Parses the file; returns false if it cannot be opened.
		bool open(const std::string& path);

		const std::vector<std::string>& getBackgroundNames() const;
		const std::vector<std::string>& getWallNames() const;
			
		const std::string& getPlayerName() const;

		const std::string& getBossName() const;

		const std::vector<std::string>& getEnemyNames() const;

		const std::vector<int>& getEnemyPerWave() const;

		int getBossAttackLevel() const;
	};
}
