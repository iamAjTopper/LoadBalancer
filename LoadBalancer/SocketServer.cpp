#include"SocketServer.h"


SocketServer::SocketServer()
{
	serverSocket = INVALID_SOCKET;
	clientSocket = INVALID_SOCKET;

	memset(&serverAddress, 0, sizeof(serverAddress));
}

bool SocketServer::intialize() {
	int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (result != 0) {
		std::cout << "WSAStartup Failed\n";
		return false;
	}
	std::cout << "Winsock Initialized\n";
	return true;
}

bool SocketServer::createSocket()
{
	serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (serverSocket == INVALID_SOCKET)
	{
		std::cout << "Failed to create socket\n";
		return false;
	}

	// Allow the server to reuse the local address/port
	// when Windows permits it
	BOOL reuse = TRUE;

	if (setsockopt(
		serverSocket,
		SOL_SOCKET,
		SO_REUSEADDR,
		(const char*)&reuse,
		sizeof(reuse)) == SOCKET_ERROR)
	{
		std::cout << "setsockopt failed. Error Code: "
			<< WSAGetLastError()
			<< "\n";

		closesocket(serverSocket);
		serverSocket = INVALID_SOCKET;

		return false;
	}

	std::cout << "🔥 I AM RUNNING THE NEW SOCKETSERVER CODE 🔥\n";
	return true;
}

bool SocketServer::bindSocket() {
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_port = htons(PORT);
	if (inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr) != 1)
	{
		std::cout << "Invalid IP Address\n";
		return false;
	}
	if (bind(serverSocket, (sockaddr*)&serverAddress, sizeof(serverAddress)) == SOCKET_ERROR)
	{
		std::cout << "Bind Failed. Error Code: "
			<< WSAGetLastError()
			<< "\n";

		return false;
	}
	std::cout << "Socket Bound Successfullly\n";
	return true;
}

bool SocketServer::startListening() {
	if(listen(serverSocket,SOMAXCONN)==SOCKET_ERROR){
		std::cout << "Listen Failed\n";
		return false;
	}
	std::cout << "Listening for incoming connections...\n";
	return true;
}

bool SocketServer::acceptClient() {
	std::cout<<"Waiting for client connection...\n";

	clientSocket = accept(serverSocket, nullptr, nullptr);
	if(clientSocket == INVALID_SOCKET){
		std::cout << "Accept Failed\n";
		return false;
	}
	std::cout << " Client connected successfully\n";
	return true;
}

std::string SocketServer::receiveData() {
	char buffer[1024] = { 0 };

	int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
	if (bytesReceived == SOCKET_ERROR) {
		std::cout << "Receive Failed\n";
		return "";;
	}

	if (bytesReceived == 0) {
		std::cout << " Client disconnected\n";
		return "";;
	}
	std::cout << "Received Data: " << buffer << "\n";
	return std::string(buffer, bytesReceived);
}

bool SocketServer::sendData(const char* message) {
	int bytesSent = send(clientSocket, message, strlen(message), 0);
	if (bytesSent == SOCKET_ERROR) {
		std::cout << "Send Failed\n";
		return false;
	}

	std::cout << "Sent " << bytesSent << " bytes to server.\n";
	return true;
}

void SocketServer::cleanup() {
	closesocket(clientSocket);
	WSACleanup();
}