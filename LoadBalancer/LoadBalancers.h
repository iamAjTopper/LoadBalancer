#pragma once

#include <vector>
#include "Server.h"

class LoadBalancer {
private:
	std::vector<Server> backends;
	size_t currentIndex = 0;

public:
	void addBackend(const Server& server);

	void listBackend() const;

	Server& getNextBackend();

	Server& getLeastConnectionBackend();
};