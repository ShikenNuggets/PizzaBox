#ifndef CLIENT_H
#define CLIENT_H


 
#include "NetworkComponent.h"

namespace PizzaBox {
	class Client : public NetworkComponent {
	public:
		Client();
		~Client();

		bool Initialize();
		void Destroy();

		bool Send(std::string message_) override;
		std::string Recieve() override;
	private:  
		unsigned int id;
	}; 
} 
#endif //!CLIENT_H