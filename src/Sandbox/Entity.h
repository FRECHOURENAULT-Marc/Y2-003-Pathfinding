#pragma once

#include "GCSR.h"

#include <functional>

class Agent;
class Scene;

class Entity
{
    struct Target 
    {
		gce::Vector3f32 position;
        float distance;
		bool isSet;

		std::function<void()> callback;
    };

protected:
    //sf::CircleShape mShape;
    gce::Vector3f32 mDirection;
	sr::Geometry* mShape;
	Target mTarget;
    float mSpeed = 0.f;
    bool mToDestroy = false;
    int mTag = -1;
	bool mRigidBody = false;

public:

	bool GoToDirection(gce::Vector3f32 dir, float speed = -1.f);
    bool GoToPosition(gce::Vector3f32 pos, float speed = -1.f, std::function<void()> callback = nullptr);
    void SetPosition(gce::Vector3f32 pos, gce::Vector3f32 ratio = gce::Vector3f32(0.0f, 0.0f, 0.0f));
	void SetDirection(gce::Vector3f32 dir, float speed = -1.f);
	void SetSpeed(float speed) { mSpeed = speed; }
	void SetTag(int tag) { mTag = tag; }
	float GetRadius() const;
	void SetRigidBody(bool isRigitBody) { mRigidBody = isRigitBody; }
	bool IsRigidBody() const { return mRigidBody; }

    gce::Vector3f32 GetPosition(float ratioX = 0.5f, float ratioY = 0.5f, float ratioZ = 0.5f) const;
	sr::Geometry* GetShape() { return mShape; }

	bool IsTag(int tag) const { return mTag == tag; }
    bool IsColliding(Entity* other) const;
	bool IsInside(gce::Vector3f32 point) const;

	//Delete not allowed by GC Simple Render
    void Destroy() = delete;
	bool ToDestroy() const { return mToDestroy; }
	
	template<typename T>
	T* GetScene() const;

    Scene* GetScene() const;
	float GetDeltaTime() const;

    //template<typename T>
    //T* CreateEntity(float radius, const sf::Color& color);

protected:
    Entity() = default;
    ~Entity() = default;

    virtual void OnUpdate() {};
    virtual void OnCollision(Entity* collidedWith) {};
	virtual void OnInitialize() {};
	virtual void OnDestroy() {};
	
private:
    void Update();
	void Initialize(gce::Vector3f32 scale, gce::Vector3f32 color);
	void Repulse(Entity* other);

    friend class GameManager;
    friend Scene;
};

#include "Entity.inl"