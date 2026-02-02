#pragma once

#include "Scene.h"
#include "GameManager.h"
#include "Entity.h"

template<typename T>
T* Scene::CreateEntity(float size, gce::Vector3f32 color)
{
	static_assert(std::is_base_of<Entity, T>::value, "T must be derived from Entity");

	T* newEntity = new T();

	Entity* entity = newEntity;
	entity->Initialize(gce::Vector3f32(size, size, size), color);
	
	mpGameManager->mEntitiesToAdd.push_back(newEntity);

	return newEntity;
}
