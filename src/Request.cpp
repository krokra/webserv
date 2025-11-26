#include "../inc/Request.hpp"

Request::Request() {}

Request::~Request() {}

bool Request::hasFullHeader() {
	return _rawString.find("\r\n\r\n") != std::string::npos;
}

bool Request::readRequest(int fd, char* buffer) {
	int bytesRead = read(fd, buffer, 1024);
	if (bytesRead > 0) {
		_rawString.append(buffer, bytesRead);
	} else if (bytesRead == 0) {
		std::cerr << "Client disconnected." << std::endl;
		return false;
	} else if (bytesRead < 0) {
		std::cerr << "Error reading request from fd: " << fd << std::endl;
		return false;
	}
	return true;
}

bool Request::parseRequest() {
	size_t methodEnd = _rawString.find(' ');
	if (methodEnd == std::string::npos) return false;
	_method = _rawString.substr(0, methodEnd);

	size_t pathEnd = _rawString.find(' ', methodEnd + 1);
	if (pathEnd == std::string::npos) return false;
	_path = _rawString.substr(methodEnd + 1, pathEnd - methodEnd - 1);
	if (_path == "/")
		_path = "/index.html";
	
	size_t versionEnd = _rawString.find("\r\n", pathEnd + 1);
	if (versionEnd == std::string::npos) return false;
	_httpVersion = _rawString.substr(pathEnd + 1, versionEnd - pathEnd - 1);
	
	size_t headerEnd = _rawString.find("\r\n\r\n", versionEnd + 2);
	if (headerEnd == std::string::npos) return false;

	std::string headersPart = _rawString.substr(versionEnd + 2, headerEnd - versionEnd - 2);
	std::stringstream ss(headersPart);
	std::string line;
	while (std::getline(ss, line)) {
		if (!line.empty() && line[line.size() - 1] == '\r')
			line.erase(line.size() - 1);
		size_t colonPos = line.find(':');
		if (colonPos != std::string::npos) {
			std::string key = line.substr(0, colonPos);
			std::string value = line.substr(colonPos + 1);
			while (!value.empty() && value[0] == ' ')
				value.erase(0, 1);
			_headers[key] = value;
		}
	}
	size_t bodyStart = headerEnd + 4;
	if (bodyStart < _rawString.size()) {
		_body = _rawString.substr(bodyStart);
	}
	return true;
}

void Request::printRequest() const {
	std::cout << "Method: " << _method << std::endl;
	std::cout << "Path: " << _path << std::endl;
	std::cout << "HTTP Version: " << _httpVersion << std::endl;
	std::cout << "Headers:" << std::endl;
	for (std::map<std::string, std::string>::const_iterator it = _headers.begin(); it != _headers.end(); ++it) {
		std::cout << it->first << ": " << it->second << std::endl;
	}
	std::cout << "Body: " << _body << std::endl;
}