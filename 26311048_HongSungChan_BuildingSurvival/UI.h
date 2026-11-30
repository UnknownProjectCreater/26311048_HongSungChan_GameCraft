#pragma once
#include "glc2d.h"

class Camera;

enum class UIType
{
	Bar,
	Text,
	Button
};

class UI
{
protected:
	UIType m_uiType;
	VEC2 m_position = { 0.0f, 0.0f };	// Top-left
	bool m_isActive = true;
	bool m_isWorldSpace = false;

	VEC2 GetScreenPosition(const Camera& camera) const;

public:
	UI(const UIType& uiType) : m_uiType(uiType) {}
	virtual ~UI() = default;

	virtual int Update(float deltaTime) { return 0; };
	virtual int Render(Camera& camera) = 0;

	UIType GetUIType() const { return m_uiType; };

	VEC2 GetPosition() const { return m_position; };
	void SetPosition(const VEC2& pos) { m_position = pos; };

	bool IsActive() const { return m_isActive; };
	void SetActive(const bool isActive) { m_isActive = isActive; };

	bool IsWorldSpace() const { return m_isWorldSpace; };
	void SetWorldSpace(const bool isWorldSpace) { m_isWorldSpace = isWorldSpace; };
};
