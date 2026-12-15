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

#ifndef ACORE_EQUIPMENT_ATTRIBUTES_H
#define ACORE_EQUIPMENT_ATTRIBUTES_H
#include "Define.h"
#include <array>
#include <optional>

#define ACORE_HAS_EQUIPMENT_ATTRIBUTE_HOOK 1

class Player;
struct ItemTemplate;

namespace Acore::EquipmentAttributes
{
    struct Stat
    {
        uint32 Type = 0;
        int32 Value = 0;
    };

    using Stats = std::array<Stat, 10>;
    using Provider = std::optional<Stats> (*)(Player const&, ItemTemplate const&, uint8);
    inline Provider Resolve = nullptr;

    // Register once at startup. Return nullopt to retain native stat rows.
    inline bool RegisterProvider(Provider provider)
    {
        if (!provider || Resolve)
            return false;

        Resolve = provider;
        return true;
    }
}

#endif
