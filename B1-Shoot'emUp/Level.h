#pragma once
#include <string>
#include <vector>

namespace shmup::core {

	class Level
	{

		std::vector<std::string> m_backgroundNames;
		std::vector<std::string> m_wallNames;


	public:

		Level();

		bool open(const std::string& path);

		const std::vector<std::string>& getBackgroundNames() const;

		const std::vector<std::string>& getWallNames() const;
	};
}
