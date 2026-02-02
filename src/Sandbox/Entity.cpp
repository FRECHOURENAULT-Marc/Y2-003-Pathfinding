#include "Entity.h"

#include "GameManager.h"
#include "Utils.h"
#include "Debug.h"

void Entity::Initialize(gce::Vector3f32 scale, gce::Vector3f32 color)
{
	mDirection = gce::Vector3f32(0.0f, 0.0f, 0.0f);

	mShape = new sr::Sphere();

	mShape->SetScale(scale);
	mShape->SetColor(color);
	
	mTarget.isSet = false;

	OnInitialize();
}

void Entity::Repulse(Entity* other) 
{
	gce::Vector3f32 distance = GetPosition(0.5f, 0.5f) - other->GetPosition(0.5f, 0.5f);
	
	float sqrLength = (distance.x * distance.x) + (distance.y * distance.y);
	float length = std::sqrt(sqrLength);

	float radius1 = GetRadius();
	float radius2 = other->GetRadius();

	float overlap = (length - (radius1 + radius2)) * 0.5f;

	gce::Vector3f32 normal = distance / length;

	gce::Vector3f32 translation = gce::Vector3f32( overlap, overlap, overlap ) * normal;

	gce::Vector3f32 position1 = GetPosition(0.5f, 0.5f) - translation;
	gce::Vector3f32 position2 = other->GetPosition(0.5f, 0.5f) + translation;

	SetPosition(position1);
	other->SetPosition(position2);
}

bool Entity::IsColliding(Entity* other) const
{
	//sf::Vector2f distance = GetPosition(0.5f, 0.5f) - other->GetPosition(0.5f, 0.5f);

	//float sqrLength = (distance.x * distance.x) + (distance.y * distance.y);

	//float radius1 = mShape.getRadius();
	//float radius2 = other->mShape.getRadius();

	//float sqrRadius = (radius1 + radius2) * (radius1 + radius2);

	//return sqrLength < sqrRadius;

	return false;
}

bool Entity::IsInside(gce::Vector3f32 point) const
{
	gce::Vector3f32 position = GetPosition();

	float dx = point.x - position.x;
	float dy = point.y - position.y;
	float dz = point.z - position.z;

	float radius = GetRadius() / 2.0f;

	return (dx * dx + dy * dy + dz * dz) < (radius * radius);
}

//void Entity::Destroy()
//{
//	mToDestroy = true;
//
//	OnDestroy();
//}

void Entity::SetPosition(gce::Vector3f32 pos, gce::Vector3f32 ratio)
{
	float size = GetRadius();

	pos.x -= size * ratio.x;
	pos.y -= size * ratio.y;
	pos.z -= size * ratio.z;

	mShape->SetPosition(pos);

	//#TODO Optimise
	if (mTarget.isSet) 
	{
		gce::Vector3f32 position = GetPosition(0.5f, 0.5f);

		mTarget.distance = Utils::GetDistance(position, mTarget.position);
		GoToDirection(mTarget.position);

		mTarget.isSet = true;
		return;
	}
}

gce::Vector3f32 Entity::GetPosition(float ratioX, float ratioY, float ratioZ) const
{
	float sizeX = GetRadius();
	gce::Vector3f32 position = mShape->GetPosition();

	position.x += sizeX * ratioX;
	position.y += sizeX * ratioY;
	position.z += sizeX * ratioY;

	return position;
}

bool Entity::GoToDirection(gce::Vector3f32 dir, float speed)
{
	gce::Vector3f32 position = GetPosition(0.5f, 0.5f);
	gce::Vector3f32 direction = gce::Vector3f32(dir.x - position.x, dir.y - position.y, dir.z - position.z);
	
	bool success = Utils::Normalize(direction);
	if (success == false)
		return false;

	SetDirection(direction, speed);

	return true;
}

bool Entity::GoToPosition(gce::Vector3f32 pos, float speed, std::function<void()> callback)
{
	if (GoToDirection(pos, speed) == false)
		return false;

	mTarget.callback = callback;

	gce::Vector3f32 position = GetPosition(0.5f, 0.5f);

	mTarget.position = pos;
	mTarget.distance = Utils::GetDistance(position, pos);
	mTarget.isSet = true;

	return true;

}

void Entity::SetDirection(gce::Vector3f32 dir, float speed)
{
	if (speed > 0)
		mSpeed = speed;

	mDirection = dir;
	mTarget.isSet = false;
}

float Entity::GetRadius() const
{
	return mShape->GetScale().x;
}

void Entity::Update()
{
	float dt = GetDeltaTime();
	float distance = dt * mSpeed;
	gce::Vector3f32 translation = gce::Vector3f32(distance, distance, distance) * mDirection;
	mShape->Translate(translation);

	if (mTarget.isSet) 
	{
		gce::Vector3f32 position1 = GetPosition();

		gce::Vector3f32 position2 = position1 + mDirection + gce::Vector3f32(mTarget.distance, mTarget.distance, mTarget.distance);

		//Debug::DrawLine(x1, y1, x2, y2, sf::Color::Cyan);
		//Debug::DrawCircle(mTarget.position.x, mTarget.position.y, 5.f, sf::Color::Magenta);
		mTarget.distance -= distance;

		if (mTarget.distance <= 0.f)
		{
			SetPosition(mTarget.position);
			mDirection = gce::Vector3f32(0.f, 0.f, 0.f);
			mTarget.isSet = false;

			if (mTarget.callback != nullptr) {

				mTarget.callback();
			}
		}
	}

	OnUpdate();
}

Scene* Entity::GetScene() const
{
	return GameManager::Get()->GetScene();
}

float Entity::GetDeltaTime() const
{
	return GameManager::Get()->GetDeltaTime();
}