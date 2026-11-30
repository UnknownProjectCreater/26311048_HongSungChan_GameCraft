#include "UI.h"
#include "Camera.h"

VEC2 UI::GetScreenPosition(const Camera& camera) const
{
	return m_isWorldSpace ? camera.WorldToScreen(m_position) : m_position;
}
