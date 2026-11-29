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

#ifndef _INCLUDE_CENTITYDISSOLVE_H
#define _INCLUDE_CENTITYDISSOLVE_H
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
#include <shareddefs.h>
#include <utlbinaryblock.h>
#include <utlstring.h>
#include <utlstringtoken.h>
#include <utlsymbol.h>
#include <utlsymbollarge.h>
#include <vector.h>

#include <cstdint>

class CEntityDissolve : public CBaseModelEntity
{
public:
    DECLARE_SCHEMA_CLASS(CEntityDissolve);

    SCHEMA_FIELD(float, m_flFadeInStart);
    SCHEMA_FIELD(float, m_flFadeInLength);
    SCHEMA_FIELD(float, m_flFadeOutModelStart);
    SCHEMA_FIELD(float, m_flFadeOutModelLength);
    SCHEMA_FIELD(float, m_flFadeOutStart);
    SCHEMA_FIELD(float, m_flFadeOutLength);
    SCHEMA_FIELD(float, m_flStartTime);
    SCHEMA_FIELD(EntityDissolveType_t, m_nDissolveType);
    SCHEMA_FIELD(Vector, m_vDissolverOrigin);
    SCHEMA_FIELD(uint32_t, m_nMagnitude);

public:
    static CEntityDissolve* New(const char* pszClassName)
    {
        return CBaseEntity::New<CEntityDissolve>(pszClassName);
    }

    /// <summary>CBaseEntity::New with key values (origin, angles, fnKeyValues), for this class:
    /// a New of its own hides the base's overloads.</summary>
    static CEntityDissolve* New(const char* pszClassName, bool bSpawn, const Vector* pOrigin = nullptr, const QAngle* pAngles = nullptr,
                     const std::function<void(CEntityKeyValues*)>& fnKeyValues = nullptr)
    {
        return CBaseEntity::New<CEntityDissolve>(pszClassName, bSpawn, pOrigin, pAngles, fnKeyValues);
    }

    static CEntityDissolve* FromIndex(int nIndex)
    {
        return CBaseEntity::FromIndex<CEntityDissolve>(nIndex);
    }

    static CEntityDissolve* FromIndex(CEntityIndex index)
    {
        return FromIndex(index.Get());
    }

    CHandle<CEntityDissolve> GetHandle()
    {
        return CBaseEntity::GetHandle<CEntityDissolve>();
    }
};

#endif // _INCLUDE_CENTITYDISSOLVE_H
