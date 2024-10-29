#pragma once

#ifndef ECS_H
#define ECS_H

#include "Types.h"
#include <functional>
#include <vector>

using namespace myEngine;

class ECS {
public:
	int createEntity();
	void destroyEntity(int eID);
	void setSprite(int eID, const char* name, int x, int y, int z, int scale);
	void setScript(int eID, const char* name);
	Entity getEntity(int eID);
	void setEntity(int eID, Entity e);
	void forEach(component_code components[], std::function<void(Entity e)> Callback);
};

#endif