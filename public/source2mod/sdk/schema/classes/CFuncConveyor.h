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

#ifndef _INCLUDE_CFUNCCONVEYOR_H
#define _INCLUDE_CFUNCCONVEYOR_H
#ifdef _WIN32
#pragma once
#endif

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

class CFuncConveyor : public CBaseModelEntity
{
public:
    DECLARE_SCHEMA_CLASS(CFuncConveyor);

    SCHEMA_FIELD(CUtlSymbolLarge, m_szConveyorModels);
    SCHEMA_FIELD(float, m_flTransitionDurationSeconds);
    SCHEMA_FIELD(float, m_flSpeed);
    SCHEMA_FIELD(QAngle, m_angMoveEntitySpace);
    SCHEMA_FIELD(Vector, m_vecMoveDirEntitySpace);
    SCHEMA_FIELD(float, m_flTargetSpeed);
    SCHEMA_FIELD(int32_t, m_nTransitionStartTick);
    SCHEMA_FIELD(int32_t, m_nTransitionDurationTicks);
    SCHEMA_FIELD(float, m_flTransitionStartSpeed);
    SCHEMA_FIELD(float, m_flFrictionScale);
    SCHEMA_FIELD(CUtlVector<CHandle<CBaseEntity>>, m_hConveyorModels);

public:
    static CFuncConveyor* New(const char* pszClassName)
    {
        return CBaseEntity::New<CFuncConveyor>(pszClassName);
    }

    /// <summary>CBaseEntity::New with key values (origin, angles, fnKeyValues), for this class:
    /// a New of its own hides the base's overloads.</summary>
    static CFuncConveyor* New(const char* pszClassName, bool bSpawn, const Vector* pOrigin = nullptr, const QAngle* pAngles = nullptr,
                     const std::function<void(CEntityKeyValues*)>& fnKeyValues = nullptr)
    {
        return CBaseEntity::New<CFuncConveyor>(pszClassName, bSpawn, pOrigin, pAngles, fnKeyValues);
    }

    static CFuncConveyor* FromIndex(int nIndex)
    {
        return CBaseEntity::FromIndex<CFuncConveyor>(nIndex);
    }

    static CFuncConveyor* FromIndex(CEntityIndex index)
    {
        return FromIndex(index.Get());
    }

    CHandle<CFuncConveyor> GetHandle()
    {
        return CBaseEntity::GetHandle<CFuncConveyor>();
    }
};

#endif // _INCLUDE_CFUNCCONVEYOR_H
