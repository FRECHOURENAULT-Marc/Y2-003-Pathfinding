#pragma once
#include "GCSR.h"

class Entity;

class Camera {
private:
	sr::Camera* mCam = nullptr;

	Entity* mEntityToFollow = nullptr;
	float mSpeed = 0.0f;
public:
	Camera(sr::CameraType camType = sr::CameraType::PERSPECTIVE, Entity* entity = nullptr);

	/// <summary>
	/// Récupère le composant sr::Camera de cette surcouche Camera
	/// </summary>
	/// <returns></returns>
	sr::Camera* GetSRCam() { return mCam; };

	void SetRot(gce::Vector3f32 rot);
	void SetPos(gce::Vector3f32 pos);
	void SetSpeed(float speed) { mSpeed = speed; };
	void SetEntityToFollow(Entity* entity) { mEntityToFollow = entity; };

	/// <summary>
	/// Update la position de la caméra. Glisse vers posToFollow selon la speed de la caméra.
	/// </summary>
	/// <param name="posToFollow">Position à atteindre</param>
	/// <param name="dt">Delta time</param>
	void Update(float dt);
};
