#pragma once
#include <string>
#include "UI.h"

class Text : public UI
{
private:
	int m_font = -1;			// Index returned by g2_FontCreate
	std::string m_fontName;
	long m_size = 24;			// Font height in pixels
	std::string m_text;
	DWORD m_color = 0xFFFFFFFF;

	void RebuildFont();

public:
	Text() : UI(UIType::Text) {}
	Text(const std::string& fontName, long size, const std::string& text = "");

	int Render(Camera& camera) override;

	// Font face name (a system font, or one registered with g2_FontRegisterFile)
	void SetFont(const std::string& fontName);
	int GetFont() const { return m_font; };
	const std::string& GetFontName() const { return m_fontName; };

	void SetSize(long size);
	long GetSize() const { return m_size; };

	void SetText(const std::string& text) { m_text = text; };
	const std::string& GetText() const { return m_text; };

	void SetColor(DWORD color) { m_color = color; };
	DWORD GetColor() const { return m_color; };
};
