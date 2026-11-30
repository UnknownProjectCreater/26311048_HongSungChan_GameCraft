#include "SceneBegin.h"
#include "GameInput.h"
#include "UIManager.h"
#include "Button.h"
#include "App.h"

extern App* g_pApp;

static const DWORD BEGIN_CLEAR_COLOR = 0xFF000000;		// Black (ARGB)
static const VEC2 TITLE_SCALE = { 2.0f, 2.0f };
static const float TITLE_OFFSET_Y = 20.0f;			// Title center = screen center + (0, 20)
static const float TITLE_MOVE_UP = 24.0f;			// Then moved up by 24
static const VEC2 START_BUTTON_SCALE = { 8.0f, 8.0f };
static const float START_BUTTON_GAP = 40.0f;		// Gap between the title and the button

SceneBegin::SceneBegin()
{

}

int SceneBegin::Init()
{
	m_sceneType = GamePhase::BEGIN;

	m_currentBGM = GetSoundManager()->GetSound("Bgm_Intro");
	g2_SoundPlay(m_currentBGM, true);

	m_font1 = g2_FontCreate("깍두기 도면체", 100);

	m_prevClearColor = g2_GetClearColor();
	g2_SetClearColor(BEGIN_CLEAR_COLOR);

	const float screenWidth = static_cast<float>(g2_GetScnW());
	const float screenHeight = static_cast<float>(g2_GetScnH());

	// Title: centered on the screen, moved down by 20
	m_titleImage = GetTextureManager()->GetTexture("UI_GameTitle");
	if (0 > m_titleImage.m_texture)
		return -1;
	m_titleImage.m_scaling = TITLE_SCALE;

	const float titleWidth = g2_TextureWidth(m_titleImage.m_texture) * m_titleImage.m_scaling.x;
	const float titleHeight = g2_TextureHeight(m_titleImage.m_texture) * m_titleImage.m_scaling.y;
	m_titlePosition = VEC2((screenWidth - titleWidth) / 2.0f,
						   (screenHeight - titleHeight) / 2.0f + TITLE_OFFSET_Y - TITLE_MOVE_UP);

	// Start button: centered horizontally, below the title
	m_startButton = std::make_shared<Button>("UI_GameStart");
	if (0 > m_startButton->GetTexture())
		return -1;

	m_startButton->SetScaling(START_BUTTON_SCALE);
	m_startButton->SetHitAreaFromImage();	// Refit the hit area to the scaled image

	m_startButton->SetPosition(VEC2((screenWidth - m_startButton->GetHitWidth()) / 2.0f,
									m_titlePosition.y + titleHeight + START_BUTTON_GAP));
	m_startButton->SetOnClick([this]() { OnStartButtonClicked(); });

	GetUIManager()->AddUI(m_startButton);

	return 0;
}

void SceneBegin::OnStartButtonClicked()
{
	g_pApp->ChageScene(GamePhase::PLAY);
}

void SceneBegin::Destroy()
{
	g2_SoundStop(m_currentBGM);
	g2_SetClearColor(m_prevClearColor);

	// Releasing the only owner removes the button from UIManager
	m_startButton.reset();
}

int SceneBegin::Render(Camera& camera)
{
	if (0 <= m_titleImage.m_texture)
	{
		RECT frame{ 0, 0, g2_TextureWidth(m_titleImage.m_texture), g2_TextureHeight(m_titleImage.m_texture) };
		g2_Draw2D(m_titleImage.m_texture, &frame, &m_titlePosition, &m_titleImage.m_scaling);
	}

	return 0;
}

int SceneBegin::Update(float deltaTime)
{
	return 0;
}
