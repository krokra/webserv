#include "../inc/Request.hpp"

Request::Request() : _headersDone(false) {}

Request::~Request() {}

bool Request::hasFullHeader() const {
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

// Parsing and storing the request line and headers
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
			for (size_t i = 0; i < key.size(); i++)
           		key[i] = std::tolower(static_cast<unsigned char>(key[i]));
			_headers.insert(std::make_pair(key,value));
		}
	}
	_headersDone = true;
	size_t bodyStart = headerEnd + 4;
	if (bodyStart < _rawString.size()) {
		_body = _rawString.substr(bodyStart);
	}
	return true;
}

// Check if the request has a body
bool Request::hasBody() const {
	if (_headers.find("content-length") != _headers.end()) {
		return true;
	}
	if (_headers.find("transfer-encoding") != _headers.end() &&
	    _headers.find("transfer-encoding")->second == "chunked") {
		return true;
	}
	return false;
}

void Request::printRequest() const {
	std::cout << "Method: " << _method << std::endl;
	std::cout << "Path: " << _path << std::endl;
	std::cout << "HTTP Version: " << _httpVersion << std::endl;
	std::cout << "Headers:" << std::endl;
	for (std::multimap<std::string, std::string>::const_iterator it = _headers.begin(); it != _headers.end(); ++it) {
		std::cout << it->first << ": " << it->second << std::endl;
	}
	std::cout << "Body: " << _body << std::endl;
}

// Check if the body is complete based on Content-Length
bool Request::isBodyComplete() const {
	std::multimap<std::string, std::string>::const_iterator it = _headers.find("content-length");
	if (it == _headers.end())
		return true;
	int contentLength = std::atoi(it->second.c_str());
	return _body.size() >= static_cast<size_t>(contentLength);
}

// Extract the body from the raw request string
void Request::extractBody() {
	size_t headerEnd = _rawString.find("\r\n\r\n");
	if (headerEnd == std::string::npos) {
		return;
	}
	size_t bodyStart = headerEnd + 4;
	if (bodyStart < _rawString.size()) {
		_body = _rawString.substr(bodyStart);
	}
}

// Verify the presence of the Host header
bool Request::verifyHostHeader() const {
	return _headers.find("host") != _headers.end();
}

// Verify that the HTTP version is valid
bool Request::validateHTTPVersion() const {
    return _httpVersion == "HTTP/1.1";
}

// Check for errors in headers (both Content-Length and Transfer-Encoding present/multiple Content-Length)
bool Request::headerConflicts() const {
	bool hasCL = _headers.find("content-length") != _headers.end();
	bool hasTE = _headers.find("transfer-encoding") != _headers.end();
	if (hasCL && hasTE) {
		return true;
	}
	if (_headers.count("content-length") > 1) {
		return true;
	}
	return false;
}

// Determine the body type based on headers (chunked body to be supported later, for CGIs)
BodyType Request::getBodyType() const {
	if (_headers.find("content-length") != _headers.end()) {
		return CONTENT_LENGTH;
	}
	if (_headers.find("transfer-encoding") != _headers.end() &&
	    _headers.find("transfer-encoding")->second == "chunked") {
		return CHUNKED;
	}
	return NO_BODY;
}

// Validate that Content-Length is a valid number
bool Request::validContentLength() const {
	std::multimap<std::string, std::string>::const_iterator it = _headers.find("content-length");
	if (it == _headers.end())
		return true;
	const std::string &value = it->second;
	for (size_t i = 0; i < value.size(); i++) {
		if (!std::isdigit((unsigned char)value[i]))
			return false;
	}
	return true;
}

// Merge all validation checks
bool Request::requestValidation() const {
	if (_method.empty() || _path.empty() || _httpVersion.empty())
		return false;
	if (!verifyHostHeader())
		return false;
	if (headerConflicts())
		return false;
	if (!validContentLength())
		return false;
	if (!validateHTTPVersion())
		return false;
	return true;
}