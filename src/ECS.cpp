#include "ECS.h"
#include <algorithm>
#include <vector>
#include <unordered_map>
#include <functional>
#include "Types.h"

using namespace std;
using namespace myEngine;

unordered_map< int, Entity > entities = {};
int nextID = 1;

int ECS::createEntity() {
	int eID = nextID;
	nextID += 1;

	Sprite sp = {
		.sprite_name = NULL,
		.x = NULL,
		.y = NULL,
		.z = NULL,
		.scale = NULL
	};
	Script sc = {
		.name = NULL
	};
	Entity e = {
		.sprite = sp,
		.script = sc
	};

	entities[eID] = e;

	return eID;
}

void ECS::destroyEntity(int eID) {
	entities.erase(eID);
}

void ECS::setSprite(int eID, const char* name, int x, int y, int z, int scale) {
	Entity e = entities[eID];
	e.sprite.sprite_name = name;
	e.sprite.x = x;
	e.sprite.y = y;
	e.sprite.z = z;
	e.sprite.scale = scale;
	entities[eID] = e;
}

int ECS::getX(int eID) {
	return entities[eID].sprite.x;
}

int ECS::getY(int eID) {
	return entities[eID].sprite.y;
}

void ECS::changePos(int eID, int xmod, int ymod) {
	entities[eID].sprite.x += xmod;
	entities[eID].sprite.y += ymod;
}

void ECS::setScript(int eID, const char* name) {
	Entity e = entities[eID];
	e.script.name = name;
	entities[eID] = e;
}

Entity ECS::getEntity(int eID) {
	return entities[eID];
}

void ECS::setEntity(int eID, Entity e) {
	entities[eID] = e;
}

void ECS::dropComponent(int eID, int code) {
	switch (code) {
	case component_code::sprite:
		entities[eID].sprite = {};
	case component_code::script:
		entities[eID].script = {};
	}
}

void ECS::forEach(component_code components[], std::function<void(Entity e)> Callback) {
	for (auto i = entities.begin(); i != entities.end(); i++) {
		bool stop = false;
		for (int n = 0; n < sizeof(components); n++) {
			switch (components[n]) {
			case component_code::sprite:
				if (i->second.sprite.sprite_name == NULL) { stop == true; }
			case component_code::script:
				if (i->second.script.name == NULL) { stop == true; }
			}
		}
		if (stop) { break; }
		Callback(this->getEntity(i->first));
	}
}