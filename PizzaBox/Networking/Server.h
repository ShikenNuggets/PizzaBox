#ifndef SERVER_H
#define SERVER_H

#include <iostream>
#include <string>

#include <Windows.h>
#include <WinSock2.h>
#include <WS2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")	// Need to link with Ws2_32.lib

namespace PizzaBox {
	class Server {
	public:
		Server(); 
		~Server();

		bool Initialize();
		void Destroy();

		void Update();

		void Send(std::string message_);
		std::string Recieve();
	private:
		SOCKET in;
		sockaddr_in client;
		int clientLength;
	};
} 
#endif //!SERVER_H