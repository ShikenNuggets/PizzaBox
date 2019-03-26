#ifndef SERVER_H
#define SERVER_H

#include "NetworkComponent.h"

namespace PizzaBox {
	class Server : public NetworkComponent {
	public:
		Server(); 
		~Server();

		bool Initialize();
		void Destroy();

		void Update();

		bool Send(std::string message_) override;
		std::string Recieve() override;
	private: 
		int clientLength;
	};
} 
#endif //!SERVER_H