#include "Server.h"

#include "Tools/Debug.h"

using namespace PizzaBox;

Server::Server() {

}
 
Server::~Server() {

}

bool Server::Initialize() {
	WSADATA wsaData;
	// Initialize Winsock
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) { 
		Debug::LogError("WSAStartup failed with error:" + std::to_string(iResult));
		return false;
	}

	sock = socket(AF_INET, SOCK_DGRAM, 0);

	sockaddr_in serverHint;
	serverHint.sin_addr.S_un.S_addr = ADDR_ANY;			// Use any ip
	serverHint.sin_family = AF_INET;					// IPv4
	serverHint.sin_port = htons(54000);					// converts from littl to big endian

	if (bind(sock, (sockaddr*)&serverHint, sizeof(serverHint)) == SOCKET_ERROR) {
		Debug::LogError("bind failed with error: " + WSAGetLastError());
		return false;
	}

	clientLength = sizeof(address);

	return true;
}

void Server::Destroy() {
	// Clean up
	closesocket(sock);
	WSACleanup();
} 

void Server::Update() {
	ZeroMemory(&address, clientLength);

	// recieve

	// send

	// do stuff
}

bool Server::Send(std::string message_) {
	int sendOk = sendto(sock, message_.c_str(), message_.size() + 1, 0, (sockaddr*)&address, sizeof(address));

	if (sendOk == SOCKET_ERROR) { 
		Debug::LogError("Send has failed: " + WSAGetLastError());
		return false;
	}
	return true;
}

std::string Server::Recieve() {
	char buff[1024];
	int bytesIn = recvfrom(sock, buff, 1024, 0, (sockaddr*)&address, &clientLength);
	if (bytesIn == SOCKET_ERROR) { 
		return "";
	}
	return buff;
}

