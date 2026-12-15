/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "PetDefines.h"
#include "gtest/gtest.h"

TEST(HunterStable, LegacySlotsCreditExactlyOneBlockEach)
{
    for (uint32 paid = 0; paid <= 4; ++paid)
    {
        PetStable stable;
        stable.MaxStabledPets = paid;
        stable.ApplyStableMode(STABLE_BLOCKS);
        stable.ApplyStableMode(STABLE_BLOCKS);
        EXPECT_EQ(stable.MaxStabledPets, paid * 16);
        stable.ApplyStableMode(STABLE_ORIGINAL);
        EXPECT_EQ(stable.MaxStabledPets, paid * 16);
        stable.ApplyStableMode(STABLE_FREE);
        EXPECT_EQ(stable.MaxStabledPets, 64u);
    }
}

TEST(HunterStable, TierQuotesCannotBeReused)
{
    PetStable stable;
    for (uint32 tier = 1; tier <= 4; ++tier)
    {
        uint32 const quoted = stable.MaxStabledPets;
        EXPECT_EQ(stable.NextStableTier(STABLE_ORIGINAL, quoted), 0u);
        EXPECT_EQ(stable.NextStableTier(STABLE_FREE, quoted), 0u);
        EXPECT_EQ(stable.NextStableTier(STABLE_BLOCKS, quoted), tier);
        stable.MaxStabledPets += PET_STABLE_BLOCK_SIZE;
        EXPECT_EQ(stable.NextStableTier(STABLE_BLOCKS, quoted), 0u);
    }

    EXPECT_EQ(stable.NextStableTier(STABLE_BLOCKS, 64), 0u);
    stable.MaxStabledPets = 15;
    EXPECT_EQ(stable.NextStableTier(STABLE_BLOCKS, 15), 0u);
}

TEST(HunterStable, NativePagesAreBoundToTheirSpeaker)
{
    PetStable stable;
    stable.PageMaster = ObjectGuid::Create<HighGuid::Unit>(100, 7);
    ObjectGuid const other = ObjectGuid::Create<HighGuid::Unit>(100, 8);
    for (uint32 owned = 0; owned <= MAX_PET_STABLES; ++owned)
    {
        stable.MaxStabledPets = owned;
        for (uint32 first = 0; first <= MAX_PET_STABLES; ++first)
        {
            stable.PageStart = first;
            uint32 const expected = first < owned && first % 4 == 0 ? first : 0;
            EXPECT_EQ(stable.FirstSlot(stable.PageMaster), expected);
            EXPECT_EQ(stable.EndSlot(stable.PageMaster), std::min(owned, expected + 4));
            EXPECT_EQ(stable.FirstSlot(other), 0u);
            EXPECT_EQ(stable.EndSlot(other), std::min(owned, 4u));
        }
    }
}
