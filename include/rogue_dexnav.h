#ifndef GUARD_ROGUE_DEXNAV_H
#define GUARD_ROGUE_DEXNAV_H

#include "global.h"

#define ROGUE_DEXNAV_MAX_RESULTS 32

#define ROGUE_DEXNAV_METHOD_LAND      (1 << 0)
#define ROGUE_DEXNAV_METHOD_WATER     (1 << 1)
#define ROGUE_DEXNAV_METHOD_ROCK_SMASH (1 << 2)
#define ROGUE_DEXNAV_METHOD_FISHING   (1 << 3)

struct RogueDexNavEntry
{
    u16 species;
    u8 minLevel;
    u8 maxLevel;
    u8 methodFlags;
};

// Returns the distinct species listed for the player's current map.
// Each entry includes the level range and encounter methods in the map data.
u8 RogueDexNav_GetCurrentArea(struct RogueDexNavEntry *entries, u8 capacity);

// Finds a species in the current area's encounter list. Returns FALSE if absent.
bool8 RogueDexNav_FindSpecies(u16 species, struct RogueDexNavEntry *entry);

#endif // GUARD_ROGUE_DEXNAV_H
