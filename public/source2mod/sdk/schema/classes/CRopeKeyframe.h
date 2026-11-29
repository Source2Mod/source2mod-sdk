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

#ifndef _INCLUDE_CROPEKEYFRAME_H
#define _INCLUDE_CROPEKEYFRAME_H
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
class InfoForResourceTypeIMaterial2;

class CRopeKeyframe : public CBaseModelEntity
{
public:
    DECLARE_SCHEMA_CLASS(CRopeKeyframe);

    SCHEMA_FIELD(uint16_t, m_RopeFlags);
    SCHEMA_FIELD(CUtlSymbolLarge, m_iNextLinkName);
    SCHEMA_FIELD(int16_t, m_Slack);
    SCHEMA_FIELD(float, m_Width);
    SCHEMA_FIELD(float, m_TextureScale);
    SCHEMA_FIELD(uint8_t, m_nSegments);
    SCHEMA_FIELD(bool, m_bConstrainBetweenEndpoints);
    SCHEMA_FIELD(CUtlSymbolLarge, m_strRopeMaterialModel);
    SCHEMA_FIELD(CStrongHandle<InfoForResourceTypeIMaterial2>, m_iRopeMaterialModelIndex);
    SCHEMA_FIELD(uint8_t, m_Subdiv);
    SCHEMA_FIELD(uint8_t, m_nChangeCount);
    SCHEMA_FIELD(int16_t, m_RopeLength);
    SCHEMA_FIELD(uint8_t, m_fLockedPoints);
    SCHEMA_FIELD(bool, m_bCreatedFromMapFile);
    SCHEMA_FIELD(float, m_flScrollSpeed);
    SCHEMA_FIELD(bool, m_bStartPointValid);
    SCHEMA_FIELD(bool, m_bEndPointValid);
    SCHEMA_FIELD(CHandle<CBaseEntity>, m_hStartPoint);
    SCHEMA_FIELD(CHandle<CBaseEntity>, m_hEndPoint);

public:
    static CRopeKeyframe* New(const char* pszClassName)
    {
        return CBaseEntity::New<CRopeKeyframe>(pszClassName);
    }

    /// <summary>CBaseEntity::New with key values (origin, angles, fnKeyValues), for this class:
    /// a New of its own hides the base's overloads.</summary>
    static CRopeKeyframe* New(const char* pszClassName, bool bSpawn, const Vector* pOrigin = nullptr, const QAngle* pAngles = nullptr,
                     const std::function<void(CEntityKeyValues*)>& fnKeyValues = nullptr)
    {
        return CBaseEntity::New<CRopeKeyframe>(pszClassName, bSpawn, pOrigin, pAngles, fnKeyValues);
    }

    static CRopeKeyframe* FromIndex(int nIndex)
    {
        return CBaseEntity::FromIndex<CRopeKeyframe>(nIndex);
    }

    static CRopeKeyframe* FromIndex(CEntityIndex index)
    {
        return FromIndex(index.Get());
    }

    CHandle<CRopeKeyframe> GetHandle()
    {
        return CBaseEntity::GetHandle<CRopeKeyframe>();
    }
};

#endif // _INCLUDE_CROPEKEYFRAME_H
