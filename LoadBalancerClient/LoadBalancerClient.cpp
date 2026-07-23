#include "SocketClient.h"

int main() {
	SocketClient client;

	if(!client.intialize()){
		return 1;
	}

	if(!client.createSocket()){
		return 1;
	}

	if (!client.connectToServer("127.0.0.1", 8080)) {
		return 1;
	}

	client.sendData("Hello Server");
	std::string response = client.receiveData();
	std::cout << response << "\n";

	system("pause");

	client.cleanup();

	return 0;
}