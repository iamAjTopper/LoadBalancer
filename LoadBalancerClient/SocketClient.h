#pragma once

#include<winsock2.h>
#include<ws2tcpip.h>
#include<iostream>
#include<string>

#pragma comment(lib, "Ws2_32.lib")

class SocketClient {
private:
	WSADATA wsaData;
	SOCKET clientSocket;
	sockaddr_in serverAddress;
public:
	SocketClient();

	bool intialize();
	bool createSocket();
	bool connectToServer(const std::string& host, unsigned short port);

	bool sendData(const char* message);
	std::string receiveData();

	void cleanup();
};
