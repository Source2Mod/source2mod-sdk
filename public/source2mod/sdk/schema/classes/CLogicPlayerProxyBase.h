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

#ifndef _INCLUDE_CLOGICPLAYERPROXYBASE_H
#define _INCLUDE_CLOGICPLAYERPROXYBASE_H
#ifdef _WIN32
#pragma once
#endif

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

class CBaseEntity;

class CLogicPlayerProxyBase : public CLogicalEntity
{
public:
    DECLARE_SCHEMA_CLASS(CLogicPlayerProxyBase);

    SCHEMA_FIELD(CEntityIOOutput, m_PlayerHasAmmo);
    SCHEMA_FIELD(CEntityIOOutput, m_PlayerHasNoAmmo);
    SCHEMA_FIELD(CEntityIOOutput, m_PlayerDied);
    SCHEMA_FIELD(CHandle<CBaseEntity>, m_hPlayer);

public:
    static CLogicPlayerProxyBase* New(const char* pszClassName)
    {
        return CBaseEntity::New<CLogicPlayerProxyBase>(pszClassName);
    }

    /// <summary>CBaseEntity::New with key values (origin, angles, fnKeyValues), for this class:
    /// a New of its own hides the base's overloads.</summary>
    static CLogicPlayerProxyBase* New(const char* pszClassName, bool bSpawn, const Vector* pOrigin = nullptr, const QAngle* pAngles = nullptr,
                     const std::function<void(CEntityKeyValues*)>& fnKeyValues = nullptr)
    {
        return CBaseEntity::New<CLogicPlayerProxyBase>(pszClassName, bSpawn, pOrigin, pAngles, fnKeyValues);
    }

    static CLogicPlayerProxyBase* FromIndex(int nIndex)
    {
        return CBaseEntity::FromIndex<CLogicPlayerProxyBase>(nIndex);
    }

    static CLogicPlayerProxyBase* FromIndex(CEntityIndex index)
    {
        return FromIndex(index.Get());
    }

    CHandle<CLogicPlayerProxyBase> GetHandle()
    {
        return CBaseEntity::GetHandle<CLogicPlayerProxyBase>();
    }
};

#endif // _INCLUDE_CLOGICPLAYERPROXYBASE_H
