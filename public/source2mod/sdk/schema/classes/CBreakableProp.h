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

#ifndef _INCLUDE_CBREAKABLEPROP_H
#define _INCLUDE_CBREAKABLEPROP_H
#ifdef _WIN32
#pragma once
#endif

#include "../enums/BreakableContentsType_t.h"
#include "../enums/PerformanceMode_t.h"
#include "CBaseEntity.h"
#include "CBaseProp.h"
#include "CPropDataComponent.h"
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
class CBasePlayerPawn;

class CBreakableProp : public CBaseProp
{
public:
    DECLARE_SCHEMA_CLASS(CBreakableProp);

    SCHEMA_FIELD(CPropDataComponent, m_CPropDataComponent);
    SCHEMA_FIELD(CEntityIOOutput, m_OnStartDeath);
    SCHEMA_FIELD(CEntityIOOutput, m_OnBreak);
    SCHEMA_FIELD(CEntityIOOutput, m_OnTakeDamage);
    SCHEMA_FIELD(float, m_impactEnergyScale);
    SCHEMA_FIELD(int32_t, m_iMinHealthDmg);
    SCHEMA_FIELD(QAngle, m_preferredCarryAngles);
    SCHEMA_FIELD(float, m_flPressureDelay);
    SCHEMA_FIELD(float, m_flDefBurstScale);
    SCHEMA_FIELD(Vector, m_vDefBurstOffset);
    SCHEMA_FIELD(CHandle<CBaseEntity>, m_hBreaker);
    SCHEMA_FIELD(PerformanceMode_t, m_PerformanceMode);
    SCHEMA_FIELD(float, m_flPreventDamageBeforeTime);
    SCHEMA_FIELD(BreakableContentsType_t, m_BreakableContentsType);
    SCHEMA_FIELD(CUtlString, m_strBreakableContentsPropGroupOverride);
    SCHEMA_FIELD(CUtlString, m_strBreakableContentsParticleOverride);
    SCHEMA_FIELD(bool, m_bHasBreakPiecesOrCommands);
    SCHEMA_FIELD(float, m_explodeDamage);
    SCHEMA_FIELD(float, m_explodeRadius);
    SCHEMA_FIELD(CGlobalSymbol, m_sExplosionType);
    SCHEMA_FIELD(float, m_explosionDelay);
    SCHEMA_FIELD(CUtlSymbolLarge, m_explosionBuildupSound);
    SCHEMA_FIELD(CUtlSymbolLarge, m_explosionCustomEffect);
    SCHEMA_FIELD(CUtlSymbolLarge, m_explosionCustomSound);
    SCHEMA_FIELD(CUtlSymbolLarge, m_explosionModifier);
    SCHEMA_FIELD(CHandle<CBasePlayerPawn>, m_hPhysicsAttacker);
    SCHEMA_FIELD(float, m_flLastPhysicsInfluenceTime);
    SCHEMA_FIELD(float, m_flDefaultFadeScale);
    SCHEMA_FIELD(CHandle<CBaseEntity>, m_hLastAttacker);
    SCHEMA_FIELD(CUtlSymbolLarge, m_iszPuntSound);
    SCHEMA_FIELD(bool, m_bUsePuntSound);
    SCHEMA_FIELD(bool, m_bOriginalBlockLOS);

public:
    static CBreakableProp* New(const char* pszClassName)
    {
        return CBaseEntity::New<CBreakableProp>(pszClassName);
    }

    /// <summary>CBaseEntity::New with key values (origin, angles, fnKeyValues), for this class:
    /// a New of its own hides the base's overloads.</summary>
    static CBreakableProp* New(const char* pszClassName, bool bSpawn, const Vector* pOrigin = nullptr, const QAngle* pAngles = nullptr,
                     const std::function<void(CEntityKeyValues*)>& fnKeyValues = nullptr)
    {
        return CBaseEntity::New<CBreakableProp>(pszClassName, bSpawn, pOrigin, pAngles, fnKeyValues);
    }

    static CBreakableProp* FromIndex(int nIndex)
    {
        return CBaseEntity::FromIndex<CBreakableProp>(nIndex);
    }

    static CBreakableProp* FromIndex(CEntityIndex index)
    {
        return FromIndex(index.Get());
    }

    CHandle<CBreakableProp> GetHandle()
    {
        return CBaseEntity::GetHandle<CBreakableProp>();
    }
};

#endif // _INCLUDE_CBREAKABLEPROP_H
