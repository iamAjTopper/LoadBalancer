#include "LoadBalancers.h"
#include<iostream>
#include<stdexcept>

void LoadBalancer::addBackend(const Server& server) {
	backends.push_back(server);
}

void LoadBalancer::listBackend()const {
	std::cout << "\n ===== Registered Backends =====\n\n";
	
	for (const auto& server : backends) {
		std::cout << server.getHost() << ":" << server.getPort() << "\n";
	}

	std::cout << "\nTotal: " << backends.size() << "\n";
}

Server& LoadBalancer::getNextBackend()
{
	if (backends.empty())
	{
		throw std::runtime_error("No backend servers available.");
	}

	// Save the index before advancing it
	size_t selectedIndex = currentIndex;

	// Advance to the next backend
	currentIndex =
		(currentIndex + 1) % backends.size();

	// Return the actual Server object stored in the vector
	return backends[selectedIndex];
}

Server& LoadBalancer::getLeastConnectionBackend()
{
	if (backends.empty())
	{
		throw std::runtime_error("No backend servers available.");
	}

	size_t leastIndex = 0;

	for (size_t i = 1; i < backends.size(); i++)
	{
		if (backends[i].getActiveConnections() <
			backends[leastIndex].getActiveConnections())
		{
			leastIndex = i;
		}
	}

	return backends[leastIndex];
}