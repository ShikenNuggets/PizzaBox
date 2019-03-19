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

	in = socket(AF_INET, SOCK_DGRAM, 0);

	sockaddr_in serverHint;
	serverHint.sin_addr.S_un.S_addr = ADDR_ANY;			// Use any ip
	serverHint.sin_family = AF_INET;					// IPv4
	serverHint.sin_port = htons(54000);					// converts from littl to big endian

	if (bind(in, (sockaddr*)&serverHint, sizeof(serverHint)) == SOCKET_ERROR) { 
		Debug::LogError("bind failed with error: " + WSAGetLastError());
		return false;
	}

	clientLength = sizeof(client);

	return true;
}

void Server::Destroy() {
	// Clean up
	closesocket(in);
	WSACleanup();
} 

void Server::Update() {
	ZeroMemory(&client, clientLength);

	// recieve

	// send

	// do stuff
}

void Server::Send(std::string message_) {
	int sendOk = sendto(in, message_.c_str(), message_.size() + 1, 0, (sockaddr*)&client, sizeof(client));

	if (sendOk == SOCKET_ERROR) {
		std::cout << "That didn't work! " << WSAGetLastError() << std::endl;
		Debug::LogError("Socket error in send: " + WSAGetLastError());
	}
}

std::string Server::Recieve() {
	char buff[1024];
	int bytesIn = recvfrom(in, buff, 1024, 0, (sockaddr*)&client, &clientLength);
	if (bytesIn == SOCKET_ERROR) { 
		return "";
	}
	return buff;
}

