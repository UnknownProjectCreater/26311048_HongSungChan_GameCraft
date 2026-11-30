#include "TextureManager.h"

static TextureManager* g_textureManager;

TextureManager::TextureManager()
{
	g_textureManager = this;
}

int TextureManager::Init()
{
	//Player Animation
	 if (0 > AddTexture("Player_Idle", "Resource/Character/Player/Idle.png"))
		return -1;
	 if (0 > AddTexture("Player_Death", "Resource/Character/Player/Death.png"))
		 return -1;
	 if (0 > AddTexture("Player_Walk", "Resource/Character/Player/Walk.png"))
		 return -1;
	 if (0 > AddTexture("Player_Shoot", "Resource/Character/Player/Shoot.png"))
		 return -1;

	 //Projectile
	 if (0 > AddTexture("Player_Bullet", "Resource/Character/Player/Bullet.png"))
		 return -1;

	 //Zombie Animation
	 if (0 > AddTexture("Zombie_Idle", "Resource/Character/Zombie/Idle.png"))
		 return -1;
	 if (0 > AddTexture("Zombie_Death", "Resource/Character/Zombie/Death.png"))
		 return -1;
	 if (0 > AddTexture("Zombie_Walk", "Resource/Character/Zombie/Walk.png"))
		 return -1;

	 //Tile
	 if (0 > AddTexture("Tile_Floor", "Resource/Sprites/Tiles/tile_0246.png"))
		 return -1;
	 if (0 > AddTexture("Tile_FloorCracked", "Resource/Sprites/Tiles/tile_0072.png"))
		 return -1;

	 //UI
	 if (0 > AddTexture("UI_BarBackground", "Resource/Sprites/UI/Bar_Background.png"))
		 return -1;
	 if (0 > AddTexture("UI_BarFill_Player", "Resource/Sprites/UI/Bar_Fill_Player.png"))
		 return -1;
	 if (0 > AddTexture("UI_BarFill_Monster", "Resource/Sprites/UI/Bar_Fill_Monster.png"))
		 return -1;
	 if (0 > AddTexture("UI_GameTitle", "Resource/Sprites/UI/Game_Title.png"))
		 return -1;
	 if (0 > AddTexture("UI_GameStart", "Resource/Sprites/UI/Text_Game_Start.png"))
		 return -1;

	return 0;
}

int TextureManager::AddTexture(const std::string& key, const std::string& fileName, const VEC2& scaling)
{
	if (m_textureSaveLocs.find(key) != m_textureSaveLocs.end())
		return 0;

	int texture = g2_TextureLoad(fileName.c_str());
	if (0 > texture)
		return -1;

	m_textures.push_back(Texture{ scaling, texture });
	m_textureSaveLocs[key] = m_textures.size() - 1;

	return 0;
}

Texture TextureManager::GetTexture(const std::string& key) const
{
	auto index = m_textureSaveLocs.find(key);
	if (index == m_textureSaveLocs.end())
		return Texture{ VEC2(1.0f, 1.0f), -1 };

	return m_textures[index->second];
}

TextureManager* GetTextureManager()
{
	return g_textureManager;
}