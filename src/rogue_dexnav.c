#include "global.h"
#include "rogue_dexnav.h"
#include "wild_encounter.h"
#include "constants/wild_encounter.h"
#include "constants/maps.h"

#define DEXNAV_HEADER_NONE 0xFFFF

static u16 GetDexNavWildHeaderId(void)
{
    u16 i;

    for (i = 0; ; ++i)
    {
        const struct WildPokemonHeader *header = &gWildMonHeaders[i];

        if (header->mapGroup == MAP_GROUP(UNDEFINED))
            break;

        if (header->mapGroup == gSaveBlock1Ptr->location.mapGroup
            && header->mapNum == gSaveBlock1Ptr->location.mapNum)
            return i;
    }

    return DEXNAV_HEADER_NONE;
}

static void AddDexNavEncounter(struct RogueDexNavEntry *entries, u8 *count, u8 capacity,
                               const struct WildPokemon *wildMons, u8 slotCount, u8 methodFlag)
{
    u8 i, j;

    if (wildMons == NULL)
        return;

    for (i = 0; i < slotCount; ++i)
    {
        u16 species = wildMons[i].species;
        if (species == SPECIES_NONE)
            continue;

        for (j = 0; j < *count; ++j)
        {
            if (entries[j].species == species)
                break;
        }

        if (j == *count)
        {
            if (*count >= capacity || *count >= ROGUE_DEXNAV_MAX_RESULTS)
                continue;

            entries[j].species = species;
            entries[j].minLevel = wildMons[i].minLevel;
            entries[j].maxLevel = wildMons[i].maxLevel;
            entries[j].methodFlags = methodFlag;
            ++*count;
        }
        else
        {
            if (wildMons[i].minLevel < entries[j].minLevel)
                entries[j].minLevel = wildMons[i].minLevel;
            if (wildMons[i].maxLevel > entries[j].maxLevel)
                entries[j].maxLevel = wildMons[i].maxLevel;
            entries[j].methodFlags |= methodFlag;
        }
    }
}

u8 RogueDexNav_GetCurrentArea(struct RogueDexNavEntry *entries, u8 capacity)
{
    u16 headerId = GetDexNavWildHeaderId();
    const struct WildPokemonHeader *header;
    u8 count = 0;

    if (entries == NULL || capacity == 0 || headerId == DEXNAV_HEADER_NONE)
        return 0;

    header = &gWildMonHeaders[headerId];

    if (header->landMonsInfo != NULL)
        AddDexNavEncounter(entries, &count, capacity, header->landMonsInfo->wildPokemon,
                           LAND_WILD_COUNT, ROGUE_DEXNAV_METHOD_LAND);

    if (header->waterMonsInfo != NULL)
        AddDexNavEncounter(entries, &count, capacity, header->waterMonsInfo->wildPokemon,
                           WATER_WILD_COUNT, ROGUE_DEXNAV_METHOD_WATER);

    if (header->rockSmashMonsInfo != NULL)
        AddDexNavEncounter(entries, &count, capacity, header->rockSmashMonsInfo->wildPokemon,
                           ROCK_WILD_COUNT, ROGUE_DEXNAV_METHOD_ROCK_SMASH);

    if (header->fishingMonsInfo != NULL)
        AddDexNavEncounter(entries, &count, capacity, header->fishingMonsInfo->wildPokemon,
                           FISH_WILD_COUNT, ROGUE_DEXNAV_METHOD_FISHING);

    return count;
}

bool8 RogueDexNav_FindSpecies(u16 species, struct RogueDexNavEntry *entry)
{
    struct RogueDexNavEntry entries[ROGUE_DEXNAV_MAX_RESULTS];
    u8 count = RogueDexNav_GetCurrentArea(entries, ARRAY_COUNT(entries));
    u8 i;

    if (entry == NULL || species == SPECIES_NONE)
        return FALSE;

    for (i = 0; i < count; ++i)
    {
        if (entries[i].species == species)
        {
            *entry = entries[i];
            return TRUE;
        }
    }

    return FALSE;
}
