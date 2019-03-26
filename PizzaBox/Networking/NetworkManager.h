#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#include <memory>
 
namespace PizzaBox {
	class NetworkComponent;

	class NetworkManager {
	public: 
		static NetworkManager* GetInstance();
		 
		//Destroy unwanted compiler generated constructors, destructor and assignment operators 
		NetworkManager(const NetworkManager&) = delete;
		NetworkManager(NetworkManager&&) = delete;
		NetworkManager& operator=(const NetworkManager&) = delete;
		NetworkManager& operator=(NetworkManager&&) = delete;
	private:
		NetworkComponent* network;

		NetworkManager();
		~NetworkManager();

		friend class GameManager; 
		static std::unique_ptr<NetworkManager> instance;
		friend std::default_delete<NetworkManager>;

		bool Initialize();
		void Destroy();

		void Update();

		void CreateServer();  
		void CreateClient(); 
	}; 
}
#endif //!NETWORK_MANAGER_H