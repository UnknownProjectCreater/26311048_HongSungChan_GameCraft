#include <cmath>
#include "Entity.h"
#include "UIManager.h"

static const VEC2 HP_BAR_SIZE = { 100.0f, 14.0f };
static const VEC2 HP_BAR_PADDING = { 2.0f, 2.0f };
static const float HP_BAR_MARGIN = 4.0f;	// Gap between the top of the sprite and the bar
static const float DEFAULT_FRAME_SIZE = 32.0f;

int Entity::Update(float deltaTime)
{
	m_position += m_velocity * deltaTime;

	UpdateState(deltaTime);
	m_animator.Update(deltaTime);

	FitColliderToFrame();
	UpdateHPBar();

	return 0;
}

void Entity::FitColliderToFrame()
{
	const VEC2 scaling = m_image.m_scaling;

	if (!IsRectEmpty(&m_hitBox))
	{
		m_colliderOffset = VEC2(m_hitBox.left * scaling.x, m_hitBox.top * scaling.y);
		m_collider = VEC2((m_hitBox.right - m_hitBox.left) * scaling.x,
						  (m_hitBox.bottom - m_hitBox.top) * scaling.y);
		return;
	}

	const RECT& frame = m_animator.CurrentFrame();
	if (IsRectEmpty(&frame))
		return;

	m_colliderOffset = VEC2(0.0f, 0.0f);
	m_collider = VEC2((frame.right - frame.left) * scaling.x,
					  (frame.bottom - frame.top) * scaling.y);
}

float Entity::Length(const VEC2& v)
{
	return sqrtf(v.x * v.x + v.y * v.y);
}

VEC2 Entity::Normalize(const VEC2& v)
{
	const float length = Length(v);
	if (length <= 0.0f)
		return VEC2(0.0f, 0.0f);

	return VEC2(v.x / length, v.y / length);
}

float Entity::Distance(const VEC2& a, const VEC2& b)
{
	return Length(b - a);
}

VEC2 Entity::DirToVector(EntityDir dir)
{
	switch (dir)
	{
	case EntityDir::FRONT: return VEC2(0.0f, 1.0f);		// Screen y grows downward
	case EntityDir::BACK:  return VEC2(0.0f, -1.0f);
	case EntityDir::RIGHT: return VEC2(1.0f, 0.0f);
	case EntityDir::LEFT:  return VEC2(-1.0f, 0.0f);
	}

	return VEC2(0.0f, 0.0f);
}

int Entity::CreateHPBar(const std::string& fillTextureKey)
{
	m_hpBar = std::make_shared<Bar>();
	m_hpBar->SetbackGroundTexture("UI_BarBackground");
	m_hpBar->SetFillAreaTexture(fillTextureKey);
	if (0 > m_hpBar->GetbackGroundTexture() || 0 > m_hpBar->GetFillAreaTexture())
		return -1;

	m_hpBar->SetWorldSpace(true);
	m_hpBar->SetSize(HP_BAR_SIZE);
	m_hpBar->SetPadding(HP_BAR_PADDING);

	GetUIManager()->AddUI(m_hpBar);
	UpdateHPBar();

	return 0;
}

void Entity::UpdateHPBar()
{
	if (!m_hpBar)
		return;

	m_hpBar->SetFillAmount(m_maxHP > 0.0f ? m_hp / m_maxHP : 0.0f);

	const RECT& frame = m_animator.CurrentFrame();
	float frameWidth = IsRectEmpty(&frame) ? DEFAULT_FRAME_SIZE : static_cast<float>(frame.right - frame.left);
	float spriteWidth = frameWidth * m_image.m_scaling.x;

	VEC2 barSize = m_hpBar->GetSize();
	m_hpBar->SetPosition(VEC2(m_position.x + (spriteWidth - barSize.x) / 2.0f,
							  m_position.y - barSize.y - HP_BAR_MARGIN));
}

int Entity::Render(Camera& camera)
{
	const RECT& frame = m_animator.CurrentFrame();
	if (IsRectEmpty(&frame))
		return -1;

	VEC2 screen = camera.WorldToScreen(this->GetPosition());

	g2_Draw2D(m_image.m_texture, &frame, &screen, &m_image.m_scaling);

	return 0;
}
