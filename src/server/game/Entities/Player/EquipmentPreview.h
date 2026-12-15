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

#ifndef ACORE_EQUIPMENT_PREVIEW_H
#define ACORE_EQUIPMENT_PREVIEW_H

#include "DBCStructure.h"
#include <iterator>
#include <optional>
#include <utility>

namespace Acore::EquipmentPreview
{
    inline int32 NativeStat(ScalingStatValuesEntry const& values, uint32 mask,
        ScalingStatDistributionEntry const& distribution, uint8 slot)
    {
        if (slot >= std::size(distribution.Modifier))
            return 0;

        return (values.getssdMultiplier(mask) * distribution.Modifier[slot]) / 10000;
    }

    inline std::optional<std::pair<float, float>> NativeWeaponDamage(ScalingStatValuesEntry const& values,
        uint32 mask, uint32 templateMask, uint32 delay)
    {
        int32 const dps = values.getDPSMod(mask);
        if (!dps)
            return std::nullopt;

        float const average = dps * delay / 1000.0f;
        float const spread = values.IsTwoHand(templateMask) ? 0.2f : 0.3f;
        return std::pair{(1.0f - spread) * average, (1.0f + spread) * average};
    }
}

#endif
