#include <iostream>
#include "ServerManager.h"
#include"SocketServer.h"
#include "LoadBalancers.h"
#include "SocketClient.h"

int main()
{
    SocketServer server;
    LoadBalancer lb;
    SocketClient backendClient;

    lb.addBackend(Server("127.0.0.1", 9001));
    lb.addBackend(Server("127.0.0.1", 9002));
    lb.addBackend(Server("127.0.0.1", 9003));

	

    if (!server.intialize())
        return 1;

    if (!server.createSocket())
        return 1;

    if (!server.bindSocket())
        return 1;

    if (!server.startListening())
        return 1;

    while (true) {
        if (!server.acceptClient())
            continue;

		std::string request = server.receiveData();

        if (request.empty())
            continue;
        std::cout << " Client says: " << request << "\n";

		 Server& backend = lb.getLeastConnectionBackend();
		 backend.incrementActiveConnections();

		std::cout << "Forwarding request to backend server: " << backend.getHost() << ":" << backend.getPort() << "\n";

        if (!backendClient.intialize())
            continue;

		if (!backendClient.createSocket())
			continue;

		if (!backendClient.connectToServer(backend.getHost(), backend.getPort()))
			continue;

		backendClient.sendData(request.c_str());

		std::string response = backendClient.receiveData();

        backend.decrementActiveConnections();

		std::cout << "Backend server response: " << response << "\n";

		server.sendData(response.c_str());

        backendClient.cleanup();

    }
    return 0;
}