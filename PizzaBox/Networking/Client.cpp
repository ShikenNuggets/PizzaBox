#include "Client.h"

#include "Tools/Debug.h"
 
using namespace PizzaBox;

Client::Client() {

}
 
Client::~Client() {

}

bool Client::Initialize() {
	WSADATA wsaData; 
	// Initialize Winsock
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		Debug::LogError("WSAStartup failed with error:" + std::to_string(iResult));
		return false;
	}

	// Creates UDP socket
	out = socket(AF_INET, SOCK_DGRAM, 0);

	server.sin_family = AF_INET;					// IPv4
	server.sin_port = htons(54000);					// converts from little to big endian
	inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

	return true;
}

void Client::Destroy() {
	closesocket(out);
	WSACleanup();
}

bool Client::Send(std::string message_) {
	int sendOk = sendto(out, message_.c_str(), message_.size() + 1, 0, (sockaddr*)&server, sizeof(server));

	if (sendOk == SOCKET_ERROR) { 
		Debug::LogError("Message couldnt be sent:" + WSAGetLastError());
		return false;
	}
	return true;
}

std::string Client::Recieve() {
	char buf[1024];
	int serverLen = sizeof(server);
	int bytesIn = recvfrom(out, buf, 1024, 0, (sockaddr*)&server, &serverLen);
	
	if (bytesIn == SOCKET_ERROR) { 
		return "";
	}

	return buf;
}
