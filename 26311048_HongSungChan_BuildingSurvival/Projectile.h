#pragma once
#include "Entity.h"

enum class ProjectileType
{
	Bullet
};

class Projectile : public Entity
{
private:
	static constexpr float MAX_DISTANCE = 100.0f;

	ProjectileType m_type = ProjectileType::Bullet;
	VEC2 m_startPosition = { 0.0f, 0.0f };
	VEC2 m_direction = { 0.0f, 0.0f };	// Unit vector of the direction it was fired in
	float m_speed = 0.0f;
	float m_damage = 0.0f;

	std::string GetClipKey() const;

protected:
	int UpdateState(float deltaTime) override;

public:
	// Load the texture/animation of the type and start moving.
	// muzzlePosition is where the center of the projectile appears (world coordinates).
	int Fire(ProjectileType type, const VEC2& muzzlePosition, EntityDir dir, const VEC2& scaling);

	int Update(float deltaTime) override;

	void OnCollisionEnter(const CollisionInfo& info) override;

	ProjectileType GetType() const { return m_type; };
	float GetDamage() const { return m_damage; };
};
