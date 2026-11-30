#include "Projectile.h"
#include "Monster.h"

// Per-type settings
struct ProjectileData
{
	const char* m_textureKey;
	int m_frameCount;
	float m_frameTime;
	float m_speed;
	float m_damage;
	RECT m_hitBox;			// Inside a 32x32 cell, in sprite pixels
	int m_rowOfDir[4];		// Sheet row for each EntityDir (FRONT, BACK, RIGHT, LEFT)
};

static const int FRAME_SIZE = 32;

static ProjectileData GetProjectileData(ProjectileType type)
{
	switch (type)
	{
	case ProjectileType::Bullet:
	default:
		// Bullet.png: 4 frames + 1 label column (not drawn).
		// Rows are Up, Down, Right, Left, so FRONT (down) is row 1 and BACK (up) is row 0.
		// The bullet is drawn around the cell center (pixels 11~21).
		return ProjectileData{ "Player_Bullet", 4, 0.05f, 400.0f, 10.0f,
							   RECT{ 11, 11, 22, 22 }, { 1, 0, 2, 3 } };
	}
}

int Projectile::Fire(ProjectileType type, const VEC2& muzzlePosition, EntityDir dir, const VEC2& scaling)
{
	const ProjectileData data = GetProjectileData(type);

	if (0 > GameObject::Init(data.m_textureKey))
		return -1;

	m_type = type;
	m_speed = data.m_speed;
	m_damage = data.m_damage;

	// One looping flight animation per direction, using the row that matches it on the sheet
	for (int dirIndex = 0; dirIndex <= (int)EntityDir::LEFT; dirIndex++)
	{
		const int row = data.m_rowOfDir[dirIndex];
		const std::string suffix = "_" + std::to_string(dirIndex);
		if (0 > m_animator.Add("Fly" + suffix,
			GetAnimationManager()->LoadClip(data.m_textureKey + suffix, FRAME_SIZE, FRAME_SIZE, data.m_frameCount, data.m_frameTime, true, row)))
			return -1;
	}

	SetScaling(scaling);
	SetEntityDir(dir);

	const VEC2 halfCell(FRAME_SIZE * scaling.x / 2.0f, FRAME_SIZE * scaling.y / 2.0f);
	SetPosition(muzzlePosition - halfCell);
	m_startPosition = m_position;

	m_direction = Normalize(DirToVector(dir));
	SetVelocity(VEC2(0.0f, 0.0f));

	m_animator.Play(GetClipKey());
	SetHitBox(data.m_hitBox);

	return 0;
}

std::string Projectile::GetClipKey() const
{
	return "Fly_" + std::to_string((int)GetEntityDir());
}

int Projectile::UpdateState(float deltaTime)
{
	m_animator.Play(GetClipKey());

	return 0;
}

int Projectile::Update(float deltaTime)
{
	if (IsPendingDelete())
		return 0;

	m_position += m_direction * (m_speed * deltaTime);

	Entity::Update(deltaTime);

	const VEC2 travelled = m_position - m_startPosition;
	if (Length(travelled) >= MAX_DISTANCE)
	{
		m_position = m_startPosition + m_direction * MAX_DISTANCE;
		MarkForDelete();
	}

	return 0;
}

void Projectile::OnCollisionEnter(const CollisionInfo& info)
{
	if (IsPendingDelete())
		return;

	// Only Monsters stop the projectile
	Monster* monster = dynamic_cast<Monster*>(info.m_other);
	if (monster == nullptr)
		return;

	monster->SetHP(monster->GetHP() - m_damage);
	MarkForDelete();
}
