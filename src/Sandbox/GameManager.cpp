#include "GameManager.h"

#include "Entity.h"
#include "Debug.h"

#include <iostream>

//GameManager::GameManager()
//{
//	//mpWindow = nullptr;
//	mDeltaTime = 0.0f;
//	mpScene = nullptr;
//	mWindowWidth = -1;
//	mWindowHeight = -1;
//}

GameManager* GameManager::Get()
{
	static GameManager mInstance;

	return &mInstance;
}

GameManager::~GameManager()
{
	//delete mWin;
	delete mpScene;

	for (Entity* entity : mEntities)
	{
		delete entity;
	}
}

bool GameManager::Init()
{
	//Création de la fenêtre
	mWin = new sr::Window(L"MY PathFinding 3D", 1920, 1080, sr::Window::FLAG_ENABLE_SHADOWPASS | sr::Window::FLAG_MSAA_X4);

	//Création de la caméra
	mCam = new Camera(sr::CameraType::PERSPECTIVE);
	mCam->SetRot({ 0.0f, 0.0f, 0.0f });
	mCam->SetPos({ 0.0f, 0.0f, -5.0f });

	if (mWin == nullptr || mCam == nullptr)
		return false;

	std::cout << "GM Initialized" << std::endl;
	return true;
}

void GameManager::Run()
{
	if (mWin == nullptr)
		Init();

	std::cout << "Starting Game Loop" << std::endl;
	GameLoop();
}

void GameManager::GameLoop()
{
	mDeltaTime = 0.016f;
	int fps = 1.0f / mDeltaTime;

	//Text pour l'UI
	sr::Text infosText(L"INFO: CONSULTEZ LE README A LA RACINE");
	infosText.SetPosition({ 10.0f, 1000.0f });
	sr::Text fpsText(L"FPS: " + std::to_wstring(fps));
	fpsText.SetPosition({ 10.0f, 10.0f });

	//Lancement d'une boucle de jeu
	while (mWin->IsOpen())
	{
		//**[EVENT]**
		HandleInput();

		//**[UPDATES]**
		UpdateEntities();

		//Camera
		mCam->Update(mDeltaTime);
		//FPS
		UpdateFPS(mDeltaTime, fpsText);
		//delta time dernière frame
		mDeltaTime = mWin->GetDeltaTime();
		if (mDeltaTime > 0.25f) {
			mDeltaTime = 0.25f;
		}

		//**[DRAWS]**
		//premier = Begin(Camera)
		mWin->Begin(*mCam->GetSRCam());
		DrawEntities();
		//UI
		mWin->DrawText(infosText);
		mWin->DrawText(fpsText);

		//Debug ?
		//Debug::DrawText(0, 0, std::to_string(int(1/mDeltaTime)), sf::Color::Black);

		//fin = Display()
		mWin->End();
		mWin->Display();

	}
	std::cout << "Window closed" << std::endl;
}

void GameManager::HandleInput()
{
	mpScene->OnEvent();
}

//////////////////
//UPDATES
//////////////////

void GameManager::UpdateFPS(float& dt, sr::Text& fpsText)
{
	//Calcule FPS + Affichage
	int fps = 1.0f / dt;
	fpsText.SetText(L"FPS: " + std::to_wstring(fps));
}

void GameManager::UpdateEntities()
{
	mpScene->OnUpdate();

    //Update
    for (auto it = mEntities.begin(); it != mEntities.end(); )
    {
		Entity* entity = *it;

        entity->Update();

		++it;
		continue;

		//Delete not allowed by GC Simple Render
        /*if (entity->ToDestroy() == false)
        {
            ++it;
            continue;
        }

        mEntitiesToDestroy.push_back(entity);
        it = mEntities.erase(it);*/

    }

    //Collision
   /* for (auto it1 = mEntities.begin(); it1 != mEntities.end(); ++it1)
    {
        auto it2 = it1;
        ++it2;
        for (; it2 != mEntities.end(); ++it2)
        {
            Entity* entity = *it1;
            Entity* otherEntity = *it2;

            if (entity->IsColliding(otherEntity))
            {
				if (entity->IsRigidBody() && otherEntity->IsRigidBody())
					entity->Repulse(otherEntity);

                entity->OnCollision(otherEntity);
                otherEntity->OnCollision(entity);
            }
        }
    }*/

	for (auto it = mEntitiesToDestroy.begin(); it != mEntitiesToDestroy.end(); ++it) 
	{
		delete *it;
	}

    mEntitiesToDestroy.clear();

	for (auto it = mEntitiesToAdd.begin(); it != mEntitiesToAdd.end(); ++it)
	{
		mEntities.push_back(*it);
	}

	mEntitiesToAdd.clear();
}

void GameManager::DrawEntities()
{
	//Entities
	for (Entity* entity : mEntities)
	{
		mWin->Draw(*entity->GetShape());
	}
	for (sr::Geometry* geo : mGeometries)
	{
		mWin->Draw(*geo);
	}

}
