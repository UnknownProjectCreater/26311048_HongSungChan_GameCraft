#include <unordered_map>
#include "Text.h"
#include "Camera.h"

static int GetOrCreateFont(const std::string& fontName, long size)
{
	static std::unordered_map<std::string, int> s_fonts;

	const std::string key = fontName + "#" + std::to_string(size);
	auto found = s_fonts.find(key);
	if (found != s_fonts.end())
		return found->second;

	int font = g2_FontCreate(fontName.c_str(), size);
	if (0 <= font)
		s_fonts[key] = font;

	return font;
}

Text::Text(const std::string& fontName, long size, const std::string& text)
	: UI(UIType::Text), m_fontName(fontName), m_size(size), m_text(text)
{
	RebuildFont();
}

void Text::RebuildFont()
{
	if (m_fontName.empty() || m_size <= 0)
		return;

	m_font = GetOrCreateFont(m_fontName, m_size);
}

void Text::SetFont(const std::string& fontName)
{
	m_fontName = fontName;
	RebuildFont();
}

void Text::SetSize(long size)
{
	m_size = size;
	RebuildFont();
}

int Text::Render(Camera& camera)
{
	if (!m_isActive || 0 > m_font || m_text.empty())
		return 0;

	const VEC2 screen = GetScreenPosition(camera);
	const VEC2i pos{ static_cast<int>(screen.x), static_cast<int>(screen.y) };

	g2_FontDrawText(m_font, pos, m_color, "%s", m_text.c_str());

	return 0;
}