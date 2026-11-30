#pragma once
#include "Camera.h"
#include "GameObject.h"
#include "AnimationManager.h"
#include "SoundManager.h"
#include "glc2d.h"
#include <memory>
#include "Bar.h"

enum class EntityDir
{
	FRONT = 0,
	BACK,
	RIGHT,
	LEFT
};

class Entity : public GameObject
{
private:
	VEC2 m_velocity;
	float m_hp = 100.0f;
	float m_maxHP = 100.0f;

	EntityDir m_dir = EntityDir::FRONT;

protected:
	Animator m_animator;

	std::shared_ptr<Bar> m_hpBar;

	int CreateHPBar(const std::string& fillTextureKey);
	void UpdateHPBar();

	RECT m_hitBox = { 0, 0, 0, 0 };

	void FitColliderToFrame();

	virtual int UpdateState(float deltaTime) = 0;

public:
	int Update(float deltaTime) override;
	int Render(Camera& camera) override;

	VEC2 GetVelocity() const { return m_velocity; };
	void SetVelocity(const VEC2& vel) { m_velocity = vel; };

	float GetHP() const { return m_hp; };
	void SetHP(const float hp) { m_hp = hp; };

	float GetMaxHP() const { return m_maxHP; };
	void SetMaxHP(const float maxHP) { m_maxHP = maxHP; };

	EntityDir GetEntityDir() const { return m_dir; };
	void SetEntityDir(const EntityDir& dir) { m_dir = dir; };

	RECT GetHitBox() const { return m_hitBox; };
	void SetHitBox(const RECT& hitBox) { m_hitBox = hitBox; FitColliderToFrame(); };

	// Vector math
	static float Length(const VEC2& v);						// |v|
	static VEC2 Normalize(const VEC2& v);					// v / |v|, (0, 0) for a zero vector
	static float Distance(const VEC2& a, const VEC2& b);	// |b - a|
	static VEC2 DirToVector(EntityDir dir);					// Unit vector the direction faces
};