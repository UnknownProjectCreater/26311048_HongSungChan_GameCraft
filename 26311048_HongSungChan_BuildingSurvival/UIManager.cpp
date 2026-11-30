#include <algorithm>
#include "UIManager.h"
#include "UI.h"
#include "Camera.h"

static UIManager* g_uiManager;

UIManager::UIManager()
{
    g_uiManager = this;
}

int UIManager::Init()
{
    return 0;
}

void UIManager::AddUI(const std::shared_ptr<UI>& ui)
{
    if (ui)
        m_uis.push_back(ui);
}

int UIManager::Update(float deltaTime)
{
    // Index loop: a UI callback (e.g. Button click) may call AddUI during the loop
    for (size_t i = 0; i < m_uis.size(); i++)
    {
        std::shared_ptr<UI> ui = m_uis[i].lock();
        if (ui && ui->IsActive())
            ui->Update(deltaTime);
    }

    RemoveExpired();

    return 0;
}

int UIManager::Render(Camera& camera)
{
    for (size_t i = 0; i < m_uis.size(); i++)
    {
        std::shared_ptr<UI> ui = m_uis[i].lock();
        if (ui && ui->IsActive())
            ui->Render(camera);
    }

    return 0;
}

void UIManager::RemoveExpired()
{
    m_uis.erase(std::remove_if(m_uis.begin(), m_uis.end(),
        [](const std::weak_ptr<UI>& ui) { return ui.expired(); }), m_uis.end());
}

UIManager* GetUIManager()
{
    return g_uiManager;
}
