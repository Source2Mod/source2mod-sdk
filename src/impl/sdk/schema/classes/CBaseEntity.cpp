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

#include "source2mod/sdk/schema/classes/CBaseEntity.h"

#include "source2mod/ISource2ModApi.h"
#include "source2mod/ISource2ModEntities.h"
#include "source2mod/ISource2ModGameConfig.h"
#include "source2mod/ISource2ModPlugin.h"
#include "source2mod/sdk/schema/classes/CBodyComponent.h"
#include "source2mod/sdk/schema/classes/CCSPlayerController.h"
#include "source2mod/sdk/schema/classes/CCSPlayerPawn.h"
#include "source2mod/sdk/schema/classes/CCollisionProperty.h"
#include "source2mod/sdk/schema/classes/CEntitySubclassVDataBase.h"
#include "source2mod/sdk/schema/classes/CGameSceneNode.h"
#include "source2mod/utils/virtual.h"

#include <bspflags.h>
SOURCE2MOD_GLOBALVARS();

CBaseEntity* CBaseEntity::CreateEntityByName(const char* pszClassName)
{
    return g_pSource2ModEntities->CreateEntityByName(pszClassName);
}

// Called here rather than through ISource2ModEntities, which has no way to say
// which chain to take; the gamedata functions (ISource2ModFunctions) are the
// same ones that interface calls.
void CBaseEntity::AcceptInput(const char* pszInput, CEntityInstance* pActivator, CEntityInstance* pCaller, const char* pszValue, HookChain eChain)
{
    SOURCE2MOD_CALL_FUNCTION(bool(CEntityInstance*, const char*, CEntityInstance*, CEntityInstance*, const variant_t&),
                             "CEntityInstance::AcceptInput", eChain, this, pszInput, pActivator, pCaller, variant_t(pszValue));
}

void CBaseEntity::AddEntityIOEvent(const char* pszInput, CEntityInstance* pActivator, CEntityInstance* pCaller, const char* pszValue, float flDelay, HookChain eChain)
{
    CGameEntitySystem* pEntitySystem = GameEntitySystem();
    if (!pEntitySystem)
        return;

    SOURCE2MOD_CALL_FUNCTION(void(CEntitySystem*, CEntityInstance*, const char*, CEntityInstance*, CEntityInstance*, const variant_t&, float,
                                  void*, void*),
                             "CEntitySystem::AddEntityIOEvent", eChain, reinterpret_cast<CEntitySystem*>(pEntitySystem), this,
                             pszInput, pActivator, pCaller, variant_t(pszValue), flDelay, nullptr, nullptr);
}

Vector CBaseEntity::GetAbsOrigin()
{
    return m_CBodyComponent->m_pSceneNode->m_vecAbsOrigin();
}

QAngle CBaseEntity::GetAngRotation()
{
    return m_CBodyComponent->m_pSceneNode->m_angRotation();
}

QAngle CBaseEntity::GetAbsRotation()
{
    return m_CBodyComponent->m_pSceneNode->m_angAbsRotation();
}

Vector CBaseEntity::GetAbsVelocity()
{
    // What the engine's GetAbsVelocity does short of a VPhysics body: that
    // one returns by value, which a call through the gamedata cannot take on
    // both ABIs, and m_vecAbsVelocity is what the body last left there. An
    // abs velocity marked dirty (it no longer matches the local one and the
    // parent's) is recomputed first, as there.
    if (m_iEFlags() & EFL_DIRTY_ABSVELOCITY)
        SOURCE2MOD_CALL_FUNCTION(void(CBaseEntity*), "CBaseEntity::CalcAbsoluteVelocity", HookChain::Run, this);
    return m_vecAbsVelocity;
}

// The engine's own: the scene node derives the local origin from the parent,
// marks the transform dirty for the children, and a VPhysics body is moved
// with it -- writing m_vecAbsOrigin did none of that.
void CBaseEntity::SetAbsOrigin(Vector vecOrigin)
{
    SOURCE2MOD_CALL_FUNCTION(void(CBaseEntity*, const Vector*), "CBaseEntity::SetAbsOrigin", HookChain::Run, this, &vecOrigin);
}

// The engine's SetAbsAngles cannot be told apart from SetLocalAngles by a
// signature (same code, another callee), and Linux has the scene node's
// setter inlined; Teleport with only angles is the engine's own way there,
// VPhysics body included.
void CBaseEntity::SetAbsRotation(QAngle angAbsRotation)
{
    Teleport(nullptr, &angAbsRotation, nullptr, HookChain::Run);
}

// Without a parent local and abs are the same: the engine's way above. With
// one, the scene node's local rotation is written as before.
void CBaseEntity::SetAngRotation(QAngle angRotation)
{
    CGameSceneNode* pNode = m_CBodyComponent->m_pSceneNode();
    if (!pNode->m_pParent())
    {
        Teleport(nullptr, &angRotation, nullptr, HookChain::Run);
        return;
    }
    pNode->m_angRotation = angRotation;
}

// The engine's own: a VPhysics body gets the velocity, otherwise the local
// velocity (m_vecVelocity, the networked one) is derived from the parent's.
void CBaseEntity::SetAbsVelocity(Vector vecVelocity)
{
    SOURCE2MOD_CALL_FUNCTION(void(CBaseEntity*, const Vector*), "CBaseEntity::SetAbsVelocity", HookChain::Run, this, &vecVelocity);
}

void CBaseEntity::SetBaseVelocity(Vector vecVelocity)
{
    m_vecBaseVelocity = vecVelocity;
}

CEntitySubclassVDataBase* CBaseEntity::GetVData()
{
    return *reinterpret_cast<CEntitySubclassVDataBase**>(reinterpret_cast<uint8*>(m_nSubclassID()) + 4);
}

void CBaseEntity::DispatchSpawn(CEntityKeyValues* pEntityKeyValues, HookChain eChain)
{
    SOURCE2MOD_CALL_FUNCTION(void(CBaseEntity*, CEntityKeyValues*), "CBaseEntity::DispatchSpawn", eChain, this, pEntityKeyValues);
}

void CBaseEntity::Teleport(const Vector* pPosition, const QAngle* pAngles, const Vector* pVelocity, HookChain eChain)
{
    SOURCE2MOD_CALL_FUNCTION(void(CBaseEntity*, const Vector*, const QAngle*, const Vector*), "CBaseEntity::Teleport", eChain, this,
                             pPosition, pAngles, pVelocity);
}

// As the engine's SetMoveType (inlined on Linux): m_MoveType with its network
// notification, then UpdateActualMoveType derives m_nActualMoveType and does
// what follows from it -- collision rules, the physics motion type, the
// think requeue. Writing m_nActualMoveType directly skipped all of that.
void CBaseEntity::SetMoveType(MoveType_t eMoveType)
{
    if (m_MoveType() == eMoveType)
        return;
    m_MoveType = eMoveType;
    SOURCE2MOD_CALL_FUNCTION(void(CBaseEntity*), "CBaseEntity::UpdateActualMoveType", HookChain::Run, this);
}

uint8 CBaseEntity::GetCollisionGroup()
{
    if (!m_pCollision())
        return 0;

    return m_pCollision->m_collisionAttribute().m_nCollisionGroup();
}

// As the engine's CCollisionProperty::SetCollisionGroup (on Linux only its
// second half is a function): nothing when the group is the one set; else the
// group in both places, and what the entity interacts as follows it -- debris
// is CONTENTS_DEBRIS, triggers and weapons keep theirs, anything else is
// CONTENTS_TOUCH_ALL. Then the collision rules are rebuilt.
void CBaseEntity::SetCollisionGroup(uint8 uCollisionGroup)
{
    CCollisionProperty* pCollision = m_pCollision();
    if (!pCollision || pCollision->m_CollisionGroup() == uCollisionGroup)
        return;

    pCollision->m_CollisionGroup = uCollisionGroup;
    VPhysicsCollisionAttribute_t& attr = pCollision->m_collisionAttribute();
    attr.m_nCollisionGroup = uCollisionGroup;

    uint64 uInteractsAs = attr.m_nInteractsAs();
    if (uCollisionGroup == COLLISION_GROUP_DEBRIS)
        uInteractsAs = (uInteractsAs & ~(CONTENTS_TOUCH_ALL | CONTENTS_DEBRIS)) | CONTENTS_DEBRIS;
    else if (uCollisionGroup != COLLISION_GROUP_TRIGGER && uCollisionGroup != COLLISION_GROUP_WEAPON)
        uInteractsAs = (uInteractsAs & ~(CONTENTS_TOUCH_ALL | CONTENTS_DEBRIS)) | CONTENTS_TOUCH_ALL;
    if (uInteractsAs != attr.m_nInteractsAs())
        attr.m_nInteractsAs = uInteractsAs;

    CollisionRulesChanged();
}

void CBaseEntity::CollisionRulesChanged()
{
    SOURCE2MOD_CALL_FUNCTION(void(CBaseEntity*), "CBaseEntity::CollisionRulesChanged", HookChain::Run, this);
}

int CBaseEntity::GetIndex()
{
    return GetEntityIndex().Get();
}

const char* CBaseEntity::GetName() const
{
    return m_pEntity->m_name.String();
}

void CBaseEntity::Remove(HookChain eChain)
{
    SOURCE2MOD_CALL_FUNCTION(void(CEntityInstance*), "UTIL::Remove", eChain, this);
}

void CBaseEntity::DispatchParticleEffect(const char* pszParticleName, ParticleAttachment_t eAttachType, uint8 uAttachmentPoint,
                                         bool bResetAllParticlesOnEntity, IRecipientFilter* pFilter, HookChain eChain)
{
    // No attachment name token and the default split-screen slot, as the
    // game's own entity-attached calls pass them.
    SOURCE2MOD_CALL_FUNCTION(void(const char*, int, CBaseEntity*, uint8, uint32, bool, int, IRecipientFilter*, uint8), "DispatchParticleEffect",
                             eChain, pszParticleName, static_cast<int>(eAttachType), this, uAttachmentPoint, 0u,
                             bResetAllParticlesOnEntity, -1, pFilter, static_cast<uint8>(0));
}

// A checked cast is exactly what these ask ("this, as a controller/pawn, else
// null"), so they go through dynamic_cast -- the SDK's cast walks the object's
// real RTTI, so it is right for any subclass and does not lean on the designer
// name staying "cs_player_controller" / "player". CCSPlayerController has no
// subclasses; CCSPlayerPawn stays narrower than CBasePlayerPawn, so observer
// pawns read as not-a-player-pawn, same as the old name check.
CCSPlayerController* CBaseEntity::IsPlayerController()
{
    return dynamic_cast<CCSPlayerController*>(this);
}

CCSPlayerPawn* CBaseEntity::IsPlayerPawn()
{
    return dynamic_cast<CCSPlayerPawn*>(this);
}

SharedTeams_t CBaseEntity::GetTeam()
{
    const uint8_t nTeam = m_iTeamNum();
    return nTeam <= CS_TEAM_CT ? static_cast<SharedTeams_t>(nTeam) : CS_TEAM_NONE;
}

bool CBaseEntity::IsAlive()
{
    return m_lifeState() == LIFE_ALIVE;
}

// The engine's AddFlag / RemoveFlag also keep the aim-assist target list for
// FL_AIMTARGET (1 << 16); every other flag is the field and its network
// notification, sent only on a change as there.
void CBaseEntity::AddFlags(uint32_t uMask)
{
    const uint32_t uFlags = m_fFlags();
    if ((uFlags | uMask) != uFlags)
        m_fFlags(uFlags | uMask);
}

void CBaseEntity::ClearFlags(uint32_t uMask)
{
    const uint32_t uFlags = m_fFlags();
    if ((uFlags & ~uMask) != uFlags)
        m_fFlags(uFlags & ~uMask);
}

bool CBaseEntity::HasFlags(uint32_t uMask)
{
    return (m_fFlags() & uMask) == uMask;
}
