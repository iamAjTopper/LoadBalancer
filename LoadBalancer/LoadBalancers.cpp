#include "LoadBalancers.h"

#include <iostream>
#include <stdexcept>

// Add a backend server to the load balancer.
void LoadBalancer::addBackend(const Server& server)
{
    // Store the Server object inside our vector.
    backends.push_back(server);
}



// Display all registered backend servers.
void LoadBalancer::listBackend() const
{
    std::cout << "\n===== Registered Backends =====\n\n";

    // Iterate through every backend.
    //
    // const auto& means:
    // 1. We don't create a copy of Server.
    // 2. We promise not to modify the Server.
    for (const auto& server : backends)
    {
        std::cout << server.getHost()
            << ":"
            << server.getPort()
            << "\n";
    }

    std::cout << "\nTotal: "
        << backends.size()
        << "\n";
}



// Round Robin backend selection.
Server& LoadBalancer::getNextBackend()
{
    // We cannot select a backend if the vector is empty.
    if (backends.empty())
    {
        throw std::runtime_error(
            "No backend servers available.");
    }

    // Remember which backend we are selecting.
    size_t selectedIndex = currentIndex;

    // Move to the next backend for the next request.
    //
    // Example:
    //
    // currentIndex = 0
    // (0 + 1) % 3 = 1
    //
    // currentIndex = 1
    // (1 + 1) % 3 = 2
    //
    // currentIndex = 2
    // (2 + 1) % 3 = 0
    //
    // Therefore:
    //
    // Backend1 -> Backend2 -> Backend3 -> Backend1
    currentIndex =
        (currentIndex + 1) % backends.size();

    // Return the actual Server object
    // stored inside the vector
    return backends[selectedIndex];
}



// Least Connections backend selection
Server& LoadBalancer::getLeastConnectionBackend()
{
    // There is no backend to select
    if (backends.empty())
    {
        throw std::runtime_error(
            "No backend servers available.");
    }

    // Start by assuming the first backend
    // has the fewest active connections
    size_t leastIndex = 0;

    // Start at index 1 because index 0
    // is already our initial candidate
    for (size_t i = 1; i < backends.size(); i++)
    {
        // Compare the current backend's
        // connection count with our current
        // least-busy backend
        if (backends[i].getActiveConnections()
            <
            backends[leastIndex].getActiveConnections())
        {
            // We found a backend with fewer
            // active connections
            leastIndex = i;
        }
    }

    // Return the actual backend object
    return backends[leastIndex];
}