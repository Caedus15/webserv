#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cstdlib>
#include "Config.hpp"

ServerConfig::ServerConfig() : host("0.0.0.0"), port(80), root(".")
{
}

Config::Config() : _path("conf/default.conf")
{
}

Config::Config(const std::string &path) : _path(path)
{
}

Config::~Config()
{
}

void Config::setPath(const std::string &path)
{
	_path = path;
}

const std::string &Config::getPath() const
{
	return _path;
}

const std::vector<ServerConfig> &Config::getServers() const
{
	return _servers;
}

std::string Config::trim(const std::string &str) const
{
	size_t start = 0;
	size_t end = str.length();

	while (start < end && (str[start] == ' ' || str[start] == '\t' || str[start] == '\n' || str[start] == '\r'))
		start++;
	while (end > start && (str[end - 1] == ' ' || str[end - 1] == '\t' || str[end - 1] == '\n' || str[end - 1] == '\r'))
		end--;

	return str.substr(start, end - start);
}

bool Config::startsWith(const std::string &str, const std::string &prefix) const
{
	return str.compare(0, prefix.length(), prefix) == 0;
}

void Config::parseListen(const std::string &line, ServerConfig &server) const
{
	std::string value = trim(line.substr(6));

	if (value.empty() || value[value.length() - 1] != ';')
		throw std::runtime_error("invalid listen directive");

	value.erase(value.length() - 1);
	value = trim(value);

	size_t colonPos = value.find(':');

	if (colonPos == std::string::npos)
	{
		server.host = "0.0.0.0";
		server.port = std::atoi(value.c_str());
	}
	else
	{
		server.host = trim(value.substr(0, colonPos));
		server.port = std::atoi(trim(value.substr(colonPos + 1)).c_str());
	}

	if (server.port <= 0 || server.port > 65535)
		throw std::runtime_error("invalid port in listen directive");
}

void Config::parseRoot(const std::string &line, ServerConfig &server) const
{
	std::string value = trim(line.substr(4));

	if (value.empty() || value[value.length() - 1] != ';')
		throw std::runtime_error("invalid root directive");

	value.erase(value.length() - 1);
	value = trim(value);

	if (value.empty())
		throw std::runtime_error("empty root directive");

	server.root = value;
}

void Config::load()
{
	std::ifstream file(_path.c_str());
	std::string line;
	bool inServerBlock = false;
	ServerConfig currentServer;

	if (!file.is_open())
		throw std::runtime_error("could not open configuration file: " + _path);

	_servers.clear();

	while (std::getline(file, line))
	{
		line = trim(line);

		if (line.empty())
			continue;
		if (line[0] == '#')
			continue;

		if (!inServerBlock)
		{
			if (line == "server{")
			{
				inServerBlock = true;
				currentServer = ServerConfig();
			}
			else if (line == "server {")
			{
				inServerBlock = true;
				currentServer = ServerConfig();
			}
			else
			{
				throw std::runtime_error("expected 'server {'");
			}
		}
		else
		{
			if (line == "}")
			{
				_servers.push_back(currentServer);
				inServerBlock = false;
			}
			else if (startsWith(line, "listen"))
			{
				parseListen(line, currentServer);
			}
			else if (startsWith(line, "root"))
			{
				parseRoot(line, currentServer);
			}
			else
			{
				throw std::runtime_error("unknown directive inside server block: " + line);
			}
		}
	}

	if (inServerBlock)
		throw std::runtime_error("unclosed server block");

	if (_servers.empty())
		throw std::runtime_error("no server block found in configuration file");
}