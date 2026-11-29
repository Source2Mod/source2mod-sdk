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

#ifndef _INCLUDE_CRAGDOLLPROP_H
#define _INCLUDE_CRAGDOLLPROP_H
#ifdef _WIN32
#pragma once
#endif

#include "../enums/INavObstacle__NavObstacleType_t.h"
#include "CBaseAnimGraph.h"
#include "CBaseEntity.h"
#include "CPropDataComponent.h"
#include "ragdoll_t.h"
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
class CBasePlayerPawn;
class INavObstacle;

class CRagdollProp : public CBaseAnimGraph
{
public:
    DECLARE_SCHEMA_CLASS(CRagdollProp);

    SCHEMA_FIELD(CPropDataComponent, m_CPropDataComponent);
    SCHEMA_FIELD(ragdoll_t, m_ragdoll);
    SCHEMA_FIELD(bool, m_bStartDisabled);
    SCHEMA_FIELD(float, m_massScale);
    SCHEMA_FIELD(float, m_buoyancyScale);
    SCHEMA_FIELD(CUtlVector<bool>, m_ragEnabled);
    SCHEMA_FIELD(CUtlVector<Vector>, m_ragPos);
    SCHEMA_FIELD(CUtlVector<QAngle>, m_ragAngles);
    SCHEMA_FIELD(uint32_t, m_lastUpdateTickCount);
    SCHEMA_FIELD(bool, m_allAsleep);
    SCHEMA_FIELD(bool, m_bFirstCollisionAfterLaunch);
    SCHEMA_FIELD(INavObstacle__NavObstacleType_t, m_nNavObstacleType);
    SCHEMA_FIELD(bool, m_bUpdateNavWhenMoving);
    SCHEMA_FIELD(bool, m_bForceNavObstacleCut);
    SCHEMA_FIELD(bool, m_bAttachedToReferenceFrame);
    SCHEMA_FIELD(CHandle<CBaseEntity>, m_hDamageEntity);
    SCHEMA_FIELD(CHandle<CBaseEntity>, m_hKiller);
    SCHEMA_FIELD(CHandle<CBasePlayerPawn>, m_hPhysicsAttacker);
    SCHEMA_FIELD(float, m_flLastPhysicsInfluenceTime);
    SCHEMA_FIELD(float, m_flFadeOutStartTime);
    SCHEMA_FIELD(float, m_flFadeTime);
    SCHEMA_FIELD(Vector, m_vecLastOrigin);
    SCHEMA_FIELD(float, m_flAwakeTime);
    SCHEMA_FIELD(float, m_flLastOriginChangeTime);
    SCHEMA_FIELD(CUtlSymbolLarge, m_strOriginClassName);
    SCHEMA_FIELD(CUtlSymbolLarge, m_strSourceClassName);
    SCHEMA_FIELD(bool, m_bHasBeenPhysgunned);
    SCHEMA_FIELD(bool, m_bAllowStretch);
    SCHEMA_FIELD(float, m_flBlendWeight);
    SCHEMA_FIELD(float, m_flDefaultFadeScale);
    SCHEMA_FIELD(CUtlVector<Vector>, m_ragdollMins);
    SCHEMA_FIELD(CUtlVector<Vector>, m_ragdollMaxs);
    SCHEMA_FIELD(bool, m_bShouldDeleteActivationRecord);
    SCHEMA_FIELD(CUtlVector<INavObstacle*>, m_vecNavObstacles);

public:
    static CRagdollProp* New(const char* pszClassName)
    {
        return CBaseEntity::New<CRagdollProp>(pszClassName);
    }

    /// <summary>CBaseEntity::New with key values (origin, angles, fnKeyValues), for this class:
    /// a New of its own hides the base's overloads.</summary>
    static CRagdollProp* New(const char* pszClassName, bool bSpawn, const Vector* pOrigin = nullptr, const QAngle* pAngles = nullptr,
                     const std::function<void(CEntityKeyValues*)>& fnKeyValues = nullptr)
    {
        return CBaseEntity::New<CRagdollProp>(pszClassName, bSpawn, pOrigin, pAngles, fnKeyValues);
    }

    static CRagdollProp* FromIndex(int nIndex)
    {
        return CBaseEntity::FromIndex<CRagdollProp>(nIndex);
    }

    static CRagdollProp* FromIndex(CEntityIndex index)
    {
        return FromIndex(index.Get());
    }

    CHandle<CRagdollProp> GetHandle()
    {
        return CBaseEntity::GetHandle<CRagdollProp>();
    }
};

#endif // _INCLUDE_CRAGDOLLPROP_H
