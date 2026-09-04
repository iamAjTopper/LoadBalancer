#include <iostream>
#include <thread>

#include "ServerManager.h"
#include "SocketServer.h"
#include "LoadBalancers.h"
#include "SocketClient.h"

int main()
{
    // ---------------------------------------------------------
    // Create the objects used by our load balancer.
    // ---------------------------------------------------------

    // SocketServer:
    // Accepts connections from clients.
    SocketServer server;

    // LoadBalancer:
    // Stores backend servers and decides which
    // backend should receive each request.
    LoadBalancer lb;

    // SocketClient:
    // Used by the load balancer to connect
    // to a selected backend server.
    SocketClient backendClient;


    // ---------------------------------------------------------
    // Register backend servers.
    // ---------------------------------------------------------

    lb.addBackend(Server("127.0.0.1", 9001));
    lb.addBackend(Server("127.0.0.1", 9002));
    lb.addBackend(Server("127.0.0.1", 9003));


    // ---------------------------------------------------------
    // Initialize the client-facing server.
    // ---------------------------------------------------------

    if (!server.intialize())
        return 1;

    if (!server.createSocket())
        return 1;

    if (!server.bindSocket())
        return 1;

    if (!server.startListening())
        return 1;


    // ---------------------------------------------------------
    // Main request-processing loop.
    // ---------------------------------------------------------

    while (true)
    {
        // Wait for a client to connect.
        if (!server.acceptClient())
            continue;


        // -----------------------------------------------------
        // Receive request from client.
        // -----------------------------------------------------

        std::string request = server.receiveData();

        // Ignore empty/invalid requests.
        if (request.empty())
            continue;

        std::cout << "Client says: "
            << request
            << "\n";


        // -----------------------------------------------------
        // Select backend.
        // -----------------------------------------------------

        // Ask the LoadBalancer for the backend
        // with the fewest active connections.
        //
        // '&' means this is a reference to the actual
        // Server object stored inside the LoadBalancer.
        Server& backend =
            lb.getLeastConnectionBackend();


        // This backend is now handling one more request.
        backend.incrementActiveConnections();


        std::cout << "Forwarding request to backend server: "
            << backend.getHost()
            << ":"
            << backend.getPort()
            << "\n";


        // -----------------------------------------------------
        // Initialize backend client.
        // -----------------------------------------------------

        if (!backendClient.intialize())
        {
            // The request could not be sent,
            // so undo the connection count.
            backend.decrementActiveConnections();

            continue;
        }


        // -----------------------------------------------------
        // Create socket for backend connection.
        // -----------------------------------------------------

        if (!backendClient.createSocket())
        {
            backend.decrementActiveConnections();

            continue;
        }


        // -----------------------------------------------------
        // Connect to selected backend.
        // -----------------------------------------------------

        if (!backendClient.connectToServer(
            backend.getHost(),
            backend.getPort()))
        {
            backend.decrementActiveConnections();

            backendClient.cleanup();

            continue;
        }


        // -----------------------------------------------------
        // Forward client request to backend.
        // -----------------------------------------------------

        if (!backendClient.sendData(request.c_str()))
        {
            backend.decrementActiveConnections();

            backendClient.cleanup();

            continue;
        }


        // -----------------------------------------------------
        // Receive response from backend.
        // -----------------------------------------------------

        std::string response =
            backendClient.receiveData();


        // The backend has finished processing
        // this request.
        backend.decrementActiveConnections();


        std::cout << "Backend server response: "
            << response
            << "\n";


        // -----------------------------------------------------
        // Send backend response back to client.
        // -----------------------------------------------------

        server.sendData(response.c_str());


        // -----------------------------------------------------
        // Clean up backend connection.
        // -----------------------------------------------------

        backendClient.cleanup();
    }


    return 0;
}