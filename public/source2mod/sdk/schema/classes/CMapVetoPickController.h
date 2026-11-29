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

#ifndef _INCLUDE_CMAPVETOPICKCONTROLLER_H
#define _INCLUDE_CMAPVETOPICKCONTROLLER_H
#ifdef _WIN32
#pragma once
#endif

#include "CBaseEntity.h"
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

class CMapVetoPickController : public CBaseEntity
{
public:
    DECLARE_SCHEMA_CLASS(CMapVetoPickController);

    SCHEMA_FIELD(bool, m_bPlayedIntroVcd);
    SCHEMA_FIELD(bool, m_bNeedToPlayFiveSecondsRemaining);
    SCHEMA_FIELD(double, m_dblPreMatchDraftSequenceTime);
    SCHEMA_FIELD(bool, m_bPreMatchDraftStateChanged);
    SCHEMA_FIELD(int32_t, m_nDraftType);
    SCHEMA_FIELD(int32_t, m_nTeamWinningCoinToss);
    SCHEMA_FIELD_POINTER(int32_t, m_nTeamWithFirstChoice);
    SCHEMA_FIELD_POINTER(int32_t, m_nVoteMapIdsList);
    SCHEMA_FIELD_POINTER(int32_t, m_nAccountIDs);
    SCHEMA_FIELD_POINTER(int32_t, m_nMapId0);
    SCHEMA_FIELD_POINTER(int32_t, m_nMapId1);
    SCHEMA_FIELD_POINTER(int32_t, m_nMapId2);
    SCHEMA_FIELD_POINTER(int32_t, m_nMapId3);
    SCHEMA_FIELD_POINTER(int32_t, m_nMapId4);
    SCHEMA_FIELD_POINTER(int32_t, m_nMapId5);
    SCHEMA_FIELD_POINTER(int32_t, m_nStartingSide0);
    SCHEMA_FIELD(int32_t, m_nCurrentPhase);
    SCHEMA_FIELD(int32_t, m_nPhaseStartTick);
    SCHEMA_FIELD(int32_t, m_nPhaseDurationTicks);

public:
    static CMapVetoPickController* New(const char* pszClassName)
    {
        return CBaseEntity::New<CMapVetoPickController>(pszClassName);
    }

    /// <summary>CBaseEntity::New with key values (origin, angles, fnKeyValues), for this class:
    /// a New of its own hides the base's overloads.</summary>
    static CMapVetoPickController* New(const char* pszClassName, bool bSpawn, const Vector* pOrigin = nullptr, const QAngle* pAngles = nullptr,
                     const std::function<void(CEntityKeyValues*)>& fnKeyValues = nullptr)
    {
        return CBaseEntity::New<CMapVetoPickController>(pszClassName, bSpawn, pOrigin, pAngles, fnKeyValues);
    }

    static CMapVetoPickController* FromIndex(int nIndex)
    {
        return CBaseEntity::FromIndex<CMapVetoPickController>(nIndex);
    }

    static CMapVetoPickController* FromIndex(CEntityIndex index)
    {
        return FromIndex(index.Get());
    }

    CHandle<CMapVetoPickController> GetHandle()
    {
        return CBaseEntity::GetHandle<CMapVetoPickController>();
    }
};

#endif // _INCLUDE_CMAPVETOPICKCONTROLLER_H
