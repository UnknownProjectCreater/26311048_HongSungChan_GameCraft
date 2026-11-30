#include "Button.h"
#include "Camera.h"
#include "GameInput.h"

static const int MOUSE_LEFT = 0;
static const DWORD HOVER_COLOR = 0xFFCCCCCC;
static const DWORD NORMAL_COLOR = 0xFFFFFFFF;

Button::Button(const std::string& textureKey) : UI(UIType::Button)
{
	SetTexture(textureKey);
	SetHitAreaFromImage();
}

void Button::SetTexture(const std::string& key)
{
	m_image = GetTextureManager()->GetTexture(key);
}

void Button::SetHitAreaFromImage()
{
	if (0 > m_image.m_texture)
		return;

	SetHitArea(VEC2(0.0f, 0.0f),
			   g2_TextureWidth(m_image.m_texture) * m_image.m_scaling.x,
			   g2_TextureHeight(m_image.m_texture) * m_image.m_scaling.y);
}

void Button::SetHitArea(const VEC2& offset, float width, float height)
{
	m_hitOffset = offset;
	m_hitWidth = width;
	m_hitHeight = height;
}

int Button::Update(float deltaTime)
{
	m_isHovered = false;
	m_isClicked = false;

	if (!m_isActive)
		return 0;

	// Hit test in screen coordinates, against the mouse position from GameInput
	const VEC3i mouse = GetGameInput()->MousePosition();
	const VEC2 origin = m_isWorldSpace ? m_screenPosition : m_position;

	const float left = origin.x + m_hitOffset.x;
	const float top = origin.y + m_hitOffset.y;

	m_isHovered = mouse.x >= left && mouse.x < left + m_hitWidth &&
				  mouse.y >= top && mouse.y < top + m_hitHeight;

	if (m_isHovered && GetGameInput()->GetMouseEvent(MOUSE_LEFT) == EINPUT_DOWN)
	{
		m_isClicked = true;
		if (m_onClick)
			m_onClick();
	}

	return 0;
}

int Button::Render(Camera& camera)
{
	m_screenPosition = GetScreenPosition(camera);

	if (!m_isActive || 0 > m_image.m_texture)
		return 0;

	RECT frame{ 0, 0, g2_TextureWidth(m_image.m_texture), g2_TextureHeight(m_image.m_texture) };
	g2_Draw2D(m_image.m_texture, &frame, &m_screenPosition, &m_image.m_scaling,
			  nullptr, 0.0f, m_isHovered ? HOVER_COLOR : NORMAL_COLOR);

	return 0;
}
