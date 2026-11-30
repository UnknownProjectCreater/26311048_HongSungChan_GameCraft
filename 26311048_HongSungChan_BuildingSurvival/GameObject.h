#pragma once
#include <string>
#include <unordered_map>
#include "glc2d.h"
#include "TextureManager.h"

class GameObject;
class Camera;

enum class CollisionDirection
{
	Left,
	Right,
	Top,
	Bottom
};

enum class Tag
{
	None,
	Player,
	Enemy,
	Ground,
	Obstacle,
	Tile
};

enum class Layer
{
	Tile,
	Player,
	Bullat,
};

struct CollisionInfo
{
	GameObject* m_other = nullptr;
	CollisionDirection m_collisionDir;
};

struct Collider
{
	float x = 0.0f;
	float y = 0.0f;

	operator VEC2() const { return VEC2(x, y); };
	Collider& operator=(const VEC2& size)
	{
		x = size.x;
		y = size.y;

		return *this;
	}
};

class GameObject
{
protected:
	VEC2 m_position;
	Collider m_collider;
	VEC2 m_colliderOffset = { 0.0f, 0.0f };	// Collider top-left relative to m_position

	Tag m_tag;
	Layer m_layer;
	bool m_isActive;
	bool m_isTrigger;
	bool m_isPendingDelete = false;

public:
	virtual ~GameObject() = default;

	std::unordered_map<GameObject*, CollisionInfo> m_currentColliders;
	std::unordered_map<GameObject*, CollisionInfo> m_previousColliders;

	std::string m_name;
	Texture m_image;

	virtual int Init(const std::string& key);
	virtual int Update(float deltaTime) = 0;
	virtual int Render(Camera& camera) = 0;
	virtual int Destroy();

	// Deleting inside Update/collision would invalidate the object list,
	// so mark it here and GameManager removes it at the end of the frame
	void MarkForDelete() { m_isPendingDelete = true; m_isActive = false; };
	bool IsPendingDelete() const { return m_isPendingDelete; };

	virtual void OnCollisionEnter(const CollisionInfo& info) {};
	virtual void OnCollisionStay(const CollisionInfo& info) {};
	virtual void OnCollisionExit(const CollisionInfo& info) {};

	void SetColliderSize(bool useCustomSize, VEC2 size = {0, 0});

	void BeginCollisionUpdate();
	void AddCollider(GameObject* other, CollisionDirection direction);
	void ProcessCollision();

	bool IsColliding() const { return !m_currentColliders.empty(); };

	float GetLeft() const { return m_position.x + m_colliderOffset.x; };
	float GetRight() const { return GetLeft() + m_collider.x; };
	float GetTop() const { return m_position.y + m_colliderOffset.y; };
	float GetBottom() const { return GetTop() + m_collider.y; };

	VEC2 GetColliderOffset() const { return m_colliderOffset; };
	void SetColliderOffset(const VEC2& offset) { m_colliderOffset = offset; };

	VEC2 GetPosition() const { return m_position; };
	void SetPosition(const VEC2& pos) { m_position = pos; };

	Collider GetCollider() const { return m_collider; };
	void SetCollider(const Collider& col) { m_collider = col; };

	bool IsTrigger() const { return m_isTrigger; };
	void SetTrigger(const bool& isTrigger) { m_isTrigger = isTrigger; };

	Tag GetTag() const { return m_tag;; };
	void SetTag(const Tag& tag) { m_tag = tag; };

	Layer GetLayer() const { return m_layer;; };
	void SetLayer(const Layer& layer) { m_layer = layer; };

	bool IsActive() const { return m_isActive; };
	void SetActive(const bool isActive) { m_isActive = isActive; };

	int GetTexture() const { return m_image.m_texture; };
	void SetTexture(const std::string& key);

	VEC2 GetScaling() const { return m_image.m_scaling; };
	void SetScaling(const VEC2& scale) { m_image.m_scaling = scale; };
};