#include "../inc/Client.hpp"

Client::Client(int fd) : _fd(fd), _state(READING), _request() {
	std::memset(readBuffer, 0, sizeof(readBuffer));
}

Client::~Client() {};

void Client::readData() {
	//reading and storing request
	if (!_request.readRequest(_fd, readBuffer)) {
		_state = CLOSED;
		close(_fd);
		return ;
	}
	//wait for full request header before parsing
	if (!_request.hasFullHeader()) {
		return ;
	}
	//parsing request
	if (_request.getHeadersDone() == false) {
		if (!_request.parseRequest()) {
			_state = CLOSED;
			close(_fd);
			return ;
		}
		//making sure request is valid
		if (!_request.requestValidation()) {
    	std::cerr << "requestValidation FAILED for fd " << _fd << std::endl;
    	std::cerr << "  method: " << _request.getMethod() << std::endl;
    	std::cerr << "  path: " << _request.getPath() << std::endl;
    	std::cerr << "  version: " << _request.getHttpVersion() << std::endl;
    	std::cerr << "  headers:\n";
    	for (std::multimap<std::string, std::string>::const_iterator it = _request.getHeaders().begin();
         	it != _request.getHeaders().end(); ++it)
    	{
        	std::cerr << "    " << it->first << ": " << it->second << std::endl;
    	}
    	_state = CLOSED;
    	close(_fd);
    	return;
		}
	}
	//storing body if present
	if (_request.hasBody()) {
		_request.extractBody();
		if (!_request.isBodyComplete()) {
			return ;
		}
	}
	// respond to client, to be moved to a Response class later
	_state = READY;
	std::cout << "----- Received Request -----" << std::endl;
	_request.printRequest();
	std::string filename = "." + _request.getPath();
	std::ifstream fileToSend(filename.c_str());
	std::string fileResponse;
	if (fileToSend.is_open()) {
		std::string fileContent((std::istreambuf_iterator<char>(fileToSend)), std::istreambuf_iterator<char>());
		fileResponse = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n" + fileContent;
	} else {
		fileResponse = "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<h1>404 Not Found</h1>";
	}
	send(_fd, fileResponse.c_str(), fileResponse.size(), 0);
	std::cout << "Read from client socket : " << readBuffer << std::endl;
	_state = CLOSED;
}

int Client::getFd() const {
	return _fd;
}

ClientState Client::getState() const {
	return _state;
}

void Client::setState(ClientState newState) {
	this->_state = newState;
}
