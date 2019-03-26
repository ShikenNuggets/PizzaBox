#ifndef NETWORK_COMPONENT_H
#define NETWORK_COMPONENT_H

#include <WinSock2.h>
#include <WS2tcpip.h> 
#pragma comment(lib, "Ws2_32.lib")	// Need to link with Ws2_32.lib

#include <iostream>
#include <string>

namespace PizzaBox {
	class NetworkComponent {
	public:

		virtual bool Send(std::string message_) { return false; }
		virtual std::string Recieve() { return ""; }
	protected:
		SOCKET sock;
		sockaddr_in address; 

	};
}

#endif //!NETWORK_COMPONENT_H