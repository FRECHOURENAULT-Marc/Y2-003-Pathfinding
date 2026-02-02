#include "Scene.h"
#include "GameManager.h"
#include "RenderShape.h"

int Scene::GetWindowWidth() const
{
	return mpGameManager->mWindowWidth;
}

int Scene::GetWindowHeight() const
{
	return mpGameManager->mWindowHeight;
}

RenderShape* Scene::CreateShape()
{
	RenderShape* renderShape = new RenderShape();
	mpGameManager->m_aShapes.push_back(renderShape);

	return renderShape;
}


float Scene::GetDeltaTime() const
{
	return mpGameManager->mDeltaTime;
}
