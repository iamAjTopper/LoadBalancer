#pragma once

#include <vector>
#include "Server.h"

class LoadBalancer
{
private:

    // Stores all backend servers registered
    // with this load balancer
    std::vector<Server> backends;

    // Used by the Round Robin algorithm
    // to remember which backend comes next
    size_t currentIndex = 0;

public:

    // Add a backend server to the load balancer
    void addBackend(const Server& server);

    // Display all registered backend servers
    void listBackend() const;

    // Round Robin:
    // Select the next backend in sequence
    Server& getNextBackend();

    // Least Connections:
    // Select the backend with the fewest
    // active connections
    Server& getLeastConnectionBackend();
};