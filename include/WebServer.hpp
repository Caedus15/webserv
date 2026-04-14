#ifndef WEBSERVER_HPP
#define WEBSERVER_HPP

#include <string>
#include "Config.hpp"

class WebServer
{
	private:
		Config _config;

	public:
		WebServer(const std::string &configPath);
		~WebServer();

		void run();
};

#endif