#include <iostream>
#include <exception>
#include "../include/WebServer.hpp"

int main(int argc, char **argv)
{
	try
	{
		std::string configPath = "conf/default.conf";

		if (argc > 2)
		{
			std::cerr << "Usage: ./webserv [configuration file]" << std::endl;
			return 1;
		}
		if (argc == 2)
			configPath = argv[1];

		WebServer server(configPath);
		server.run();
	}
	catch (const std::exception &e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}
	return 0;
}