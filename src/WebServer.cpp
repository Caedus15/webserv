#include <iostream>
#include <vector>
#include "WebServer.hpp"

WebServer::WebServer(const std::string &configPath)
	: _config(configPath)
{
}

WebServer::~WebServer()
{
}

void WebServer::run()
{
	_config.load();

	const std::vector<ServerConfig> &servers = _config.getServers();

	std::cout << "Starting webserv..." << std::endl;
	std::cout << "Using configuration file: " << _config.getPath() << std::endl;
	std::cout << "Loaded " << servers.size() << " server block(s)." << std::endl;

	for (size_t i = 0; i < servers.size(); i++)
	{
		std::cout << "Server " << i + 1 << ":" << std::endl;
		std::cout << "  host = " << servers[i].host << std::endl;
		std::cout << "  port = " << servers[i].port << std::endl;
		std::cout << "  root = " << servers[i].root << std::endl;
	}
}