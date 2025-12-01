#include "../inc/Server.hpp"

Server::Server() : _serverSocket(-1), _isRunning(false) {};

Server::~Server() {
	if (_serverSocket != -1)
		close(_serverSocket);
}

void Server::init() {
	_serverSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (_serverSocket < 0) {
		perror("socket");
		exit(1);
	}
	int opt = 1;
	setsockopt(_serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
	sockaddr_in serverAddr = {AF_INET, htons(getServerPort()), INADDR_ANY};
	if (bind(_serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
		perror("bind");
		exit(1);
	}
	if (listen(_serverSocket, 5) < 0) {
		perror("listen");
		exit(1);
	}
	struct pollfd pfd;
	pfd.fd = _serverSocket;
	pfd.events = POLLIN;
	pfd.revents = 0;
	_fds.push_back(pfd);
	_isRunning = true;
	std::cout << "Server is running and listening on port " << getServerPort() << std::endl;
}

void Server::run() {
	while (_isRunning) {
		int activity = poll(_fds.data(), _fds.size(), -1);
		if (activity < 0) {
			perror("poll");
			exit(1);
		}
		for (size_t i = 0; i < _fds.size(); ++i) {
			if (_fds[i].revents & POLLIN) {
				if (_fds[i].fd == _serverSocket)
					handleNewConnection();
				else
					_Clients[i - 1].readData();
			}
		}
		cleanupClosedClients();
	}
}

void Server::handleNewConnection() {
	int clientSocket = accept(_serverSocket, NULL, NULL);
	if (clientSocket < 0) {
		perror("accept");
		return ;
	}
	std::cout << "New client connected: " << clientSocket << std::endl;

	struct pollfd client_pfd;
	client_pfd.fd = clientSocket;
	client_pfd.events = POLLIN;
	client_pfd.revents = 0;
	_fds.push_back(client_pfd);

	Client newClient(clientSocket);
	_Clients.push_back(newClient);

}

void Server::cleanupClosedClients() {
    for (size_t i = 0; i < _Clients.size(); ++i) {
        if (_Clients[i].getState() == CLOSED) {
            int fd = _Clients[i].getFd();
            std::cout << "Cleaning client fd " << fd << "." << std::endl;
            close(fd);
            _fds.erase(_fds.begin() + (i + 1));
            _Clients.erase(_Clients.begin() + i);
            --i;
        }
    }
}

void Server::stop() {
	_isRunning = false;
}