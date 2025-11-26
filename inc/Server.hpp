#ifndef SERVER_HPP
#define SERVER_HPP

#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <signal.h>
#include <fstream>
#include <poll.h>
#include <vector>
#include <stdlib.h>

#include "Client.hpp"
#include "Request.hpp"
#include "ServerConfig.hpp"

class Server {
	private:
		ServerConfig _sConfig;
		int _serverSocket;
		std::vector<pollfd> _fds;
		std::vector<Client> _Clients;
		bool _isRunning;
		void handleNewConnection();
		void handleClientData(size_t index);
	public:
		Server();
		~Server();
		void init();
		void run();
		void stop();
		void cleanupClosedClients();
		int getServerPort() const { return _sConfig.port;}
		std::string getServerHost() const { return _sConfig.host; }
};

#endif