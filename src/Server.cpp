#include "../inc/Server.hpp"

Server::Server() : _serverSocket(-1), _isRunning(false) {};

Server::~Server() {
	if (_serverSocket != -1)
		close(_serverSocket);
}

void Server::init(int port) {
	_serverSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (_serverSocket < 0) {
		perror("socket");
		exit(1);
	}
	int opt = 1;
	setsockopt(_serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
	sockaddr_in serverAddr = {AF_INET, htons(port), INADDR_ANY};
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

	std::cout << "Server is running and listening on port " << port << std::endl;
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

// void Server::handleClientData(size_t index) {
// 	char buffer[1024] = {0};
// 	int bytesRead = read(_fds[index].fd, buffer, sizeof(buffer));
// 	if (bytesRead <= 0) {
// 		std::cout << "Client disconnected: " << _fds[index].fd << std::endl;
// 		close(_fds[index].fd);
// 		_fds.erase(_fds.begin() + index);
// 		return ;
// 	}
// 	std::string request(buffer);
// 	std::string first_line = request.substr(0, request.find("\r\n"));
// 	std::string path = first_line.substr(first_line.find(" ") + 1);
// 	path = path.substr(0, path.find(" "));
// 	if (path == "/")
// 		path = "/index.html";
// 	std::string filename = "." + path;
// 	std::ifstream fileToSend(filename.c_str());
// 	std::string fileResponse;
// 	if (fileToSend.is_open()) {
// 		std::string fileContent((std::istreambuf_iterator<char>(fileToSend)), std::istreambuf_iterator<char>());
// 		fileResponse = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n" + fileContent;
// 	} else {
// 		fileResponse = "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<h1>404 Not Found</h1>";
// 	}
// 	send(_fds[index].fd, fileResponse.c_str(), fileResponse.size(), 0);
//     std::cout << "Read from client socket : " << buffer << std::endl;
//     close(_fds[index].fd);
// 	_fds.erase(_fds.begin() + index);
// }

void Server::cleanupClosedClients() {
    // On parcourt _clients ; si closed on supprime client et le pollfd correspondant (_fds[index+1])
    for (size_t i = 0; i < _Clients.size(); ++i) {
        if (_Clients[i].getState() == CLOSED) {
            int fd = _Clients[i].getFd();
            std::cout << "Cleaning client fd " << fd << "." << std::endl;

            // fermer la socket si elle n'est pas déjà fermée
            close(fd);

            // enlever le pollfd correspondant : _fds[ i+1 ] (car _fds[0] = server)
            _fds.erase(_fds.begin() + (i + 1));

            // enlever le client
            _Clients.erase(_Clients.begin() + i);

            // réajuster l'index car on a supprimé un élément
            --i;
        }
    }
}

void Server::stop() {
	_isRunning = false;
}