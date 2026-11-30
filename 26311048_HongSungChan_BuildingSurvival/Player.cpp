#include <cmath>
#include "Player.h"
#include "TileManager.h"
#include "Projectile.h"
#include "App.h"
#include <iostream>

extern App* g_pApp;

static const float PLAYER_SPEED = 200.0f;
static const float FRAME_SIZE = 32.0f;
// Shoot.png: 4 frames + 1 label column (FRONT/BACK/RIGHT/LEFT text), so only the first 4 are used
static const int SHOOT_FRAME_COUNT = 4;
// Distance from the sprite center to the gun tip, in sprite pixels
static const float MUZZLE_DISTANCE = 12.0f;

int Player::Init(const std::string& key)
{
	if (0 > GameObject::Init(key))
		return -1;

	for (int row = 0; row <= (int)EntityDir::LEFT; row++)
	{
		std::string suffix = "_" + std::to_string(row);

		if (0 > m_animator.Add("Idle" + suffix, GetAnimationManager()->LoadClip("Player_Idle" + suffix, 32, 32, 2, 0.3f, true, row)))
			return -1;
		if (0 > m_animator.Add("Run" + suffix, GetAnimationManager()->LoadClip("Player_Walk" + suffix, 32, 32, 4, 0.1f, true, row)))
			return -1;
		if (0 > m_animator.Add("Shoot" + suffix, GetAnimationManager()->LoadClip("Player_Shoot" + suffix, 32, 32, SHOOT_FRAME_COUNT, 0.06f, false, row)))
			return -1;
	}

	if (0 > CreateHPBar("UI_BarFill_Player"))
		return -1;

	return 0;
}

int Player::Update(float deltaTime)
{
	UpdateTileMove(deltaTime);

	return Entity::Update(deltaTime);
}

void Player::SetStartTile(int tile)
{
	nowTile = tile;
	nextTile = tile;
	SetPosition(GetStandPosition(tile));
}

void Player::UpdateTileMove(float deltaTime)
{
	if (nextTile != nowTile)
	{
		VEC2 target = GetStandPosition(nextTile);
		float remaining = fabsf(target.x - m_position.x) + fabsf(target.y - m_position.y);
		if (remaining > PLAYER_SPEED * deltaTime)
			return;

		SetPosition(target);
		SetVelocity(VEC2(0.0f, 0.0f));
		nowTile = nextTile;
	}

	if (direction[0] > 0)
		SetEntityDir(EntityDir::RIGHT);
	else if (direction[0] < 0)
		SetEntityDir(EntityDir::LEFT);
	else if (direction[1] < 0)
		SetEntityDir(EntityDir::BACK);
	else if (direction[1] > 0)
		SetEntityDir(EntityDir::FRONT);
	else
		return;

	int width = GetTileManager()->GetWidth();
	int tile = GetTileManager()->GetTileIndex(nowTile % width + direction[0], nowTile / width + direction[1]);
	if (0 > tile || GetTileManager()->IsInLimit(GetTileManager()->GetTileCenter(tile)))
		return;

	nextTile = tile;
	SetVelocity(VEC2(direction[0] * PLAYER_SPEED, direction[1] * PLAYER_SPEED));
}

VEC2 Player::GetStandPosition(int tile) const
{
	VEC2 center = GetTileManager()->GetTileCenter(tile);
	VEC2 scaling = GetScaling();

	return VEC2(center.x - FRAME_SIZE * scaling.x / 2.0f, center.y - FRAME_SIZE * scaling.y);
}

std::string Player::GetClipKey(const std::string& name) const
{
	return name + "_" + std::to_string((int)GetEntityDir());
}

void Player::ChangeState(State state)
{
	m_state = state;
}

bool Player::Shoot()
{
	if (m_state == State::Attack || m_state == State::Death)
		return false;

	ChangeState(State::Attack);
	m_image.m_texture = GetTextureManager()->GetTexture("Player_Shoot").m_texture;
	m_animator.Play(GetClipKey("Shoot"));

	// Muzzle = sprite center + facing direction x MUZZLE_DISTANCE (sprite pixels x scaling)
	const VEC2 scaling = GetScaling();
	const VEC2 center(m_position.x + FRAME_SIZE * scaling.x / 2.0f, m_position.y + FRAME_SIZE * scaling.y / 2.0f);
	const VEC2 dir = DirToVector(GetEntityDir());
	const VEC2 muzzle(center.x + dir.x * MUZZLE_DISTANCE * scaling.x, center.y + dir.y * MUZZLE_DISTANCE * scaling.y);

	Projectile* projectile = g_pApp->GetGameManager()->CreateSceneObject<Projectile>();
	if (0 > projectile->Fire(ProjectileType::Bullet, muzzle, GetEntityDir(), scaling))
	{
		projectile->MarkForDelete();
		return false;
	}

	return true;
}

void Player::UpdateMoveState()
{
	VEC2 velocity = GetVelocity();
	bool isMoving = velocity.x != 0.0f || velocity.y != 0.0f;

	ChangeState(isMoving ? State::Run : State::Idle);

	m_image.m_texture = GetTextureManager()->GetTexture(isMoving ? "Player_Walk" : "Player_Idle").m_texture;
	m_animator.Play(GetClipKey(isMoving ? "Run" : "Idle"));
}

int Player::UpdateState(float deltaTime)
{
	switch (m_state)
	{
	case State::Idle:
	case State::Run:
		UpdateMoveState();
		break;
	case State::Attack:
		m_animator.Play(GetClipKey("Shoot"));
		if (m_animator.IsFinished())
			UpdateMoveState();
		break;
	case State::Death:
		m_animator.Play("Death");
		break;
	}

	return 0;
}
