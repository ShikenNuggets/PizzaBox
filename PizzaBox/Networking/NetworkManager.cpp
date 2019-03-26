#include "NetworkManager.h"

#include "NetworkComponent.h"
#include "Client.h"
#include "Server.h"

using namespace PizzaBox;

std::unique_ptr<NetworkManager> NetworkManager::instance = nullptr;

NetworkManager::NetworkManager() {

}

NetworkManager::~NetworkManager() {

}

NetworkManager* NetworkManager::GetInstance() {
	if (instance.get() == nullptr) {
		instance.reset(new NetworkManager);
		instance->Initialize();
	} 
	return instance.get();
}

bool NetworkManager::Initialize(){
	return true;
}

void NetworkManager::Destroy(){

}

void NetworkManager::Update(){
	
}

void NetworkManager::CreateServer() {
	network = new Server();
}

void NetworkManager::CreateClient() {
	network = new Client();
}