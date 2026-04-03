#pragma once

#include "Array.h"

struct NodeID
{
	int ID = 0;
	int level = 0;
};

struct HeroPrefab
{
	int Level = 0;
	float CurrentEXP = 0.0f;

	Array<NodeID, 128> AllocatedNodes;
};

struct WeightedItem
{
	ubyte ItemID = 0;
	int Idx = -1;
	int Weight = 0;
	ubyte Locked = 0;
};

struct SavedLevel
{
	uint64_t levelID = 0;
	int challengeFlags = 0;
};

struct SaveState
{
	int Version = 0;
	int UnlockedHeroesMask = 0;

	HeroPrefab Heroes[ 120 ];

	ubyte BagSpace = 0;
	int ScriptingEvents = 0;
	float Exp = 0.0f;
	uint32_t Level = 0;

	ubyte UnlockedItems[ 1000 ]{};

	Array<WeightedItem, 20> ShopItems;

	uint32_t EarnedStars = 0;
	sbyte Upgrades[ 4 ]{};
	sbyte Encyclopedia[ 1000 ]{};
	int Free = 0;

	Array<SavedLevel, 1000> SavedLevels;
};

static_assert( sizeof( SaveState ) == 0x22d60, "SaveState size does not match size saved in game.dll" );
