#ifndef CLIENT_H
#define CLIENT_H

#include <iostream>
#include <string>

#include <Windows.h>
#include <WinSock2.h>
#include <WS2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")	// Need to link with Ws2_32.lib

namespace PizzaBox {
	class Client {
	public:
		Client();
		~Client();

		bool Initialize();
		void Destroy();

		bool Send(std::string message_);
		std::string Recieve();
	private: 
		SOCKET out;
		sockaddr_in server;
	}; 
} 
#endif //!CLIENT_H