#include "Camera.h"

Camera::Camera(sr::CameraType camType, Entity* entity) {

	mCam = new sr::Camera(camType);
	mCam->SetPosition({ 0.0f, 0.0f, 0.0f });
	mCam->SetFOV(gce::PI / 2.5f);
	mCam->SetFarPlane(1000.0f);
	mCam->SetNearPlane(0.001f);

	mEntityToFollow = entity;
}

void Camera::SetRot(gce::Vector3f32 rot)
{
	mCam->SetRotation(rot);
}

void Camera::SetPos(gce::Vector3f32 pos)
{
	mCam->SetPosition(pos);
}

void Camera::Update(float dt)
{

	int dirY = sr::GetKey(sr::Keyboard::Z) - sr::GetKey(sr::Keyboard::S);
	if (dirY != 0) {
		gce::Vector3f32 pos = mCam->GetPosition();
		pos.y += dirY * 10.f * dt;
		SetPos(pos);
	}

	int dirX = sr::GetKey(sr::Keyboard::D) - sr::GetKey(sr::Keyboard::Q);
	if (dirX != 0) {
		gce::Vector3f32 pos = mCam->GetPosition();
		pos.x += dirX * 10.f * dt;
		SetPos(pos);
	}
}
