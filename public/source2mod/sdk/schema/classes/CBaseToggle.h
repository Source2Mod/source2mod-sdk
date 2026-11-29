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

#ifndef _INCLUDE_CBASETOGGLE_H
#define _INCLUDE_CBASETOGGLE_H
#ifdef _WIN32
#pragma once
#endif

#include "../enums/TOGGLE_STATE.h"
#include "CBaseEntity.h"
#include "CBaseModelEntity.h"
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

class CBaseEntity;

class CBaseToggle : public CBaseModelEntity
{
public:
    DECLARE_SCHEMA_CLASS(CBaseToggle);

    SCHEMA_FIELD(TOGGLE_STATE, m_toggle_state);
    SCHEMA_FIELD(float, m_flMoveDistance);
    SCHEMA_FIELD(float, m_flWait);
    SCHEMA_FIELD(float, m_flLip);
    SCHEMA_FIELD(bool, m_bAlwaysFireBlockedOutputs);
    SCHEMA_FIELD(Vector, m_vecPosition1);
    SCHEMA_FIELD(Vector, m_vecPosition2);
    SCHEMA_FIELD(QAngle, m_vecMoveAng);
    SCHEMA_FIELD(QAngle, m_vecAngle1);
    SCHEMA_FIELD(QAngle, m_vecAngle2);
    SCHEMA_FIELD(float, m_flHeight);
    SCHEMA_FIELD(CHandle<CBaseEntity>, m_hActivator);
    SCHEMA_FIELD(Vector, m_vecFinalDest);
    SCHEMA_FIELD(QAngle, m_vecFinalAngle);
    SCHEMA_FIELD(int32_t, m_movementType);
    SCHEMA_FIELD(CUtlSymbolLarge, m_sMaster);

public:
    static CBaseToggle* New(const char* pszClassName)
    {
        return CBaseEntity::New<CBaseToggle>(pszClassName);
    }

    /// <summary>CBaseEntity::New with key values (origin, angles, fnKeyValues), for this class:
    /// a New of its own hides the base's overloads.</summary>
    static CBaseToggle* New(const char* pszClassName, bool bSpawn, const Vector* pOrigin = nullptr, const QAngle* pAngles = nullptr,
                     const std::function<void(CEntityKeyValues*)>& fnKeyValues = nullptr)
    {
        return CBaseEntity::New<CBaseToggle>(pszClassName, bSpawn, pOrigin, pAngles, fnKeyValues);
    }

    static CBaseToggle* FromIndex(int iIndex)
    {
        return CBaseEntity::FromIndex<CBaseToggle>(iIndex);
    }

    static CBaseToggle* FromIndex(CEntityIndex index)
    {
        return FromIndex(index.Get());
    }

    CHandle<CBaseToggle> GetHandle()
    {
        return CBaseEntity::GetHandle<CBaseToggle>();
    }
};

#endif // _INCLUDE_CBASETOGGLE_H
