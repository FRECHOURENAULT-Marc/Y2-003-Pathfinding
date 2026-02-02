#pragma once
#include "GCSR.h"
#include "Utils.h"
#include "Entity.h"
#include "Camera.h"

#include <list>

class Entity;
class Scene;
class Debug;

class GameManager
{
private:

	std::vector<Entity*> mEntities;
	std::list<Entity*> mEntitiesToDestroy;
	std::list<Entity*> mEntitiesToAdd;
	std::list<sr::Geometry*> mGeometries;

	Scene* mpScene;

	float mDeltaTime;
	int mWindowWidth;
	int mWindowHeight;

	sr::Window* mWin = nullptr;
	Camera* mCam = nullptr;

	void UpdateFPS(float& dt, sr::Text& fpsText);
	
	void HandleInput();
	void UpdateEntities();
	void DrawEntities();

	
	void GameLoop();

public:
	GameManager() = default;
	~GameManager();

	static GameManager* Get();
	sr::Window* GetWindow() const { return mWin; }
	float GetDeltaTime() const { return mDeltaTime; }
	Scene* GetScene() const { return mpScene; }
	void SetDeltaTime(float deltaTime) { mDeltaTime = deltaTime; }
	void DrawGeometry(sr::Geometry* pGeo) { mGeometries.push_back(pGeo); };

	bool Init();
	void Run();

	template<typename T>
	void LaunchScene();


	friend Debug;
	friend Scene;
};

#include "GameManager.inl"