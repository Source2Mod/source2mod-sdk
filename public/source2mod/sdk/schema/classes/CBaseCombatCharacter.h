/**
* vim: set ts=4 sw=4 tw=99 noet:
 * =============================================================================
 * Source2Mod
 * Copyright (C) 2025-2026 Michal "Slynx (˙·٠● S l y n x ●٠·˙)" Přikryl.
 * All rights reserved.
 * =============================================================================
 *
 * This program is free software; you can redistribute it and/or modify it under
 * the terms of the GNU General Public License, version 3.0, as published by the
 * Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU General Public License for more
 * details.
 *
 * You should have received a copy of the GNU General Public License along with
 * this program. If not, see <http://www.gnu.org/licenses/>.
 *
 * As a special exception, Michal "Slynx (˙·٠● S l y n x ●٠·˙)" Přikryl
 * gives you permission to link the code of this program
 * (as well as its derivative works) to "Counter-Strike 2," "Source 2,"
 * "Steam," and any Game MODs or server software running on software by
 * Valve Corporation. You must obey the GNU General Public License in all
 * respects for all other code used.
 *
 * Additionally, this exception applies to all derivative works unless
 * otherwise stated in LICENSE.txt.
 *
 * Authors:
 *   - Michal "Slynx (˙·٠● S l y n x ●٠·˙)" Přikryl
 *
 * Project: Source2Mod
 */

#ifndef _INCLUDE_CBASECOMBATCHARACTER_H
#define _INCLUDE_CBASECOMBATCHARACTER_H
#ifdef _WIN32
#pragma once
#endif

#include "../enums/Hull_t.h"
#include "CBaseAnimGraph.h"
#include "CBaseEntity.h"
#include "CMovementStatsProperty.h"
#include "RelationshipOverride_t.h"
#include "source2mod/ISource2ModPlugin.h"
#include "source2mod/sdk/game/server/entityio.h"
#include "source2mod/sdk/schemasystem_helper.h"

#include <ehandle.h>
#include <entityhandle.h>
#include <igameevents.h>
#include <utlbinaryblock.h>
#include <utlstring.h>
#include <utlstringtoken.h>
#include <utlsymbol.h>
#include <utlsymbollarge.h>
#include <vector.h>

#include <cstdint>

class CEconWearable;

class CBaseCombatCharacter : public CBaseAnimGraph
{
public:
    DECLARE_SCHEMA_CLASS(CBaseCombatCharacter);

    SCHEMA_FIELD(bool, m_bForceServerRagdoll);
    SCHEMA_FIELD(CUtlVector<CHandle<CEconWearable>>, m_hMyWearables);
    SCHEMA_FIELD(float, m_impactEnergyScale);
    SCHEMA_FIELD(bool, m_bApplyStressDamage);
    SCHEMA_FIELD(bool, m_bDeathEventsDispatched);
    SCHEMA_FIELD(CUtlVector<RelationshipOverride_t>, m_vecRelationships);
    SCHEMA_FIELD(CUtlSymbolLarge, m_strRelationships);
    SCHEMA_FIELD(Hull_t, m_eHull);
    SCHEMA_FIELD(uint32_t, m_nNavHullIdx);
    SCHEMA_FIELD(CMovementStatsProperty, m_movementStats);

public:
    static CBaseCombatCharacter* New(const char* pszClassName)
    {
        return CBaseEntity::New<CBaseCombatCharacter>(pszClassName);
    }

    /// <summary>CBaseEntity::New with key values (origin, angles, fnKeyValues), for this class:
    /// a New of its own hides the base's overloads.</summary>
    static CBaseCombatCharacter* New(const char* pszClassName, bool bSpawn, const Vector* pOrigin = nullptr, const QAngle* pAngles = nullptr,
                     const std::function<void(CEntityKeyValues*)>& fnKeyValues = nullptr)
    {
        return CBaseEntity::New<CBaseCombatCharacter>(pszClassName, bSpawn, pOrigin, pAngles, fnKeyValues);
    }

    static CBaseCombatCharacter* FromIndex(int nIndex)
    {
        return CBaseEntity::FromIndex<CBaseCombatCharacter>(nIndex);
    }

    static CBaseCombatCharacter* FromIndex(CEntityIndex index)
    {
        return FromIndex(index.Get());
    }

    CHandle<CBaseCombatCharacter> GetHandle()
    {
        return CBaseEntity::GetHandle<CBaseCombatCharacter>();
    }
};

#endif // _INCLUDE_CBASECOMBATCHARACTER_H
