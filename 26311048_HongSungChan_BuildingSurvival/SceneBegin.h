#pragma once
#include <memory>
#include "Scene.h"
#include "TextureManager.h"

class Button;

class SceneBegin : public Scene
{
private:
	Texture m_titleImage;
	VEC2 m_titlePosition = { 0.0f, 0.0f };

	// The scene is the only owner; UIManager keeps a weak_ptr
	std::shared_ptr<Button> m_startButton;

	DWORD m_prevClearColor = 0;

	void OnStartButtonClicked();

public:
	SceneBegin();
	virtual ~SceneBegin() = default;

	int Init() override;
	void Destroy() override;
	int Render(Camera& camera) override;
	int Update(float deltaTime) override;
};
