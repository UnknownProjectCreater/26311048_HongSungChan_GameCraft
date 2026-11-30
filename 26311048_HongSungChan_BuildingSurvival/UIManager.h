#pragma once
#include <memory>
#include <vector>

class UI;
class Camera;

class UIManager
{
private:
	std::vector<std::weak_ptr<UI>> m_uis;

	void RemoveExpired();

public:
	UIManager();

	int Init();
	int Update(float deltaTime);
	int Render(Camera& camera);

	void AddUI(const std::shared_ptr<UI>& ui);
};

extern UIManager* GetUIManager();
