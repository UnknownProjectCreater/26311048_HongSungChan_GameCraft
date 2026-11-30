#pragma once
#include <string>
#include <functional>
#include "UI.h"
#include "TextureManager.h"

// Clickable image. The detection range (hit area) is a rectangle relative to the
// Button position, given as offset + width/height.
class Button : public UI
{
private:
	Texture m_image = { VEC2(1.0f, 1.0f), -1 };

	// Hit area relative to m_position
	VEC2 m_hitOffset = { 0.0f, 0.0f };
	float m_hitWidth = 0.0f;
	float m_hitHeight = 0.0f;

	// Screen position from the last Render(), used for hit tests of world-space buttons
	VEC2 m_screenPosition = { 0.0f, 0.0f };

	bool m_isHovered = false;
	bool m_isClicked = false;

	std::function<void()> m_onClick;

public:
	Button() : UI(UIType::Button) {}
	// Load the texture and fit the hit area to the image size
	explicit Button(const std::string& textureKey);

	int Update(float deltaTime) override;
	int Render(Camera& camera) override;

	void SetTexture(const std::string& key);
	int GetTexture() const { return m_image.m_texture; };

	VEC2 GetScaling() const { return m_image.m_scaling; };
	void SetScaling(const VEC2& scale) { m_image.m_scaling = scale; };

	// Hit area = image size x scaling, starting at the Button position
	void SetHitAreaFromImage();
	// Hit area set manually: offset from the Button position, and its size
	void SetHitArea(const VEC2& offset, float width, float height);

	VEC2 GetHitOffset() const { return m_hitOffset; };
	float GetHitWidth() const { return m_hitWidth; };
	float GetHitHeight() const { return m_hitHeight; };

	bool IsHovered() const { return m_isHovered; };
	// true only on the frame the left mouse button was pressed over the hit area
	bool IsClicked() const { return m_isClicked; };

	void SetOnClick(std::function<void()> onClick) { m_onClick = std::move(onClick); };
};
