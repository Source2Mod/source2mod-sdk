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

#ifndef _INCLUDE_CPATHMOVERENTITYSPAWNER_H
#define _INCLUDE_CPATHMOVERENTITYSPAWNER_H
#ifdef _WIN32
#pragma once
#endif

#include "../enums/CPathMoverEntitySpawner__TemplateChoiceStrategy_t.h"
#include "CBaseEntity.h"
#include "CLogicalEntity.h"
#include "source2mod/ISource2ModPlugin.h"
#include "source2mod/sdk/game/server/entityio.h"
#include "source2mod/sdk/schemasystem_helper.h"

#include <ehandle.h>
#include <entity2/ientity2_entityio.h>
#include <entityhandle.h>
#include <igameevents.h>
#include <utlbinaryblock.h>
#include <utlstring.h>
#include <utlstringtoken.h>
#include <utlsymbol.h>
#include <utlsymbollarge.h>
#include <vector.h>

#include <cstdint>

class CFuncMover;
class CPathMover;

class CPathMoverEntitySpawner : public CLogicalEntity
{
public:
    DECLARE_SCHEMA_CLASS(CPathMoverEntitySpawner);

    SCHEMA_FIELD(CPathMoverEntitySpawner__TemplateChoiceStrategy_t, m_eTemplateChoiceStrategy);
    SCHEMA_FIELD_POINTER(CUtlSymbolLarge, m_szSpawnTemplates);
    SCHEMA_FIELD_POINTER(int32_t, m_szSpawnTemplateParams);
    SCHEMA_FIELD_POINTER(int32_t, m_szSpawnTemplateCount);
    SCHEMA_FIELD(int32_t, m_nSpawnIndex);
    SCHEMA_FIELD(CHandle<CPathMover>, m_hPathMover);
    SCHEMA_FIELD(float, m_flSpawnFrequencySeconds);
    SCHEMA_FIELD(float, m_flSpawnFrequencyDistToNearestMover);
    SCHEMA_FIELD(int32_t, m_nMaxActive);
    SCHEMA_FIELD(int32_t, m_nSpawnNum);
    SCHEMA_FIELD(float, m_flLastSpawnTime);
    SCHEMA_FIELD(bool, m_bEnabled);
    SCHEMA_FIELD(bool, m_bDestroyMoverOnArrivedAtEnd);
    SCHEMA_FIELD(CUtlVector<CHandle<CFuncMover>>, m_vecQueuedRemovals);
    SCHEMA_FIELD(CEntityIOOutput, m_OnTemplateSpawned);
    SCHEMA_FIELD(CEntityIOOutput, m_OnTemplateGroupSpawned);
    SCHEMA_FIELD(CUtlSymbolLarge, m_iszPathMoverName);
    SCHEMA_FIELD(bool, m_bPrepopulateOnSpawn);
    SCHEMA_FIELD(CUtlSymbolLarge, m_iszPathNodeStartName);
    SCHEMA_FIELD(Vector, m_vMoverSpawnPos);
    SCHEMA_FIELD(bool, m_bRunningDebugThink);

public:
    static CPathMoverEntitySpawner* New(const char* pszClassName)
    {
        return CBaseEntity::New<CPathMoverEntitySpawner>(pszClassName);
    }

    /// <summary>CBaseEntity::New with key values (origin, angles, fnKeyValues), for this class:
    /// a New of its own hides the base's overloads.</summary>
    static CPathMoverEntitySpawner* New(const char* pszClassName, bool bSpawn, const Vector* pOrigin = nullptr, const QAngle* pAngles = nullptr,
                     const std::function<void(CEntityKeyValues*)>& fnKeyValues = nullptr)
    {
        return CBaseEntity::New<CPathMoverEntitySpawner>(pszClassName, bSpawn, pOrigin, pAngles, fnKeyValues);
    }

    static CPathMoverEntitySpawner* FromIndex(int nIndex)
    {
        return CBaseEntity::FromIndex<CPathMoverEntitySpawner>(nIndex);
    }

    static CPathMoverEntitySpawner* FromIndex(CEntityIndex index)
    {
        return FromIndex(index.Get());
    }

    CHandle<CPathMoverEntitySpawner> GetHandle()
    {
        return CBaseEntity::GetHandle<CPathMoverEntitySpawner>();
    }
};

#endif // _INCLUDE_CPATHMOVERENTITYSPAWNER_H
