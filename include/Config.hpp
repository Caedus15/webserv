#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <string>
#include <vector>

struct ServerConfig
{
	std::string host;
	int port;
	std::string root;

	ServerConfig();
};

class Config
{
	private:
		std::string _path;
		std::vector<ServerConfig> _servers;

		std::string trim(const std::string &str) const;
		bool startsWith(const std::string &str, const std::string &prefix) const;
		void parseListen(const std::string &line, ServerConfig &server) const;
		void parseRoot(const std::string &line, ServerConfig &server) const;

	public:
		Config();
		Config(const std::string &path);
		~Config();

		void setPath(const std::string &path);
		const std::string &getPath() const;
		const std::vector<ServerConfig> &getServers() const;

		void load();
};

#endif