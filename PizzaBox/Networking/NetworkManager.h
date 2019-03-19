#ifndef CLIENT_H
#define CLIENT_H

namespace PizzaBox {
	class NetworkManager {
	public:
		NetworkManager();
		~NetworkManager();

		bool Initialize();
		void Destroy();

		void Update();
	private:

	}; 
}
#endif //!CLIENT_H