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

#include "source2mod/sdk/schema/classes/CBaseModelEntity.h"

#include "source2mod/ISource2ModApi.h"
#include "source2mod/ISource2ModPlugin.h"
#include "source2mod/sdk/schema/classes/CBodyComponent.h"
#include "source2mod/sdk/schema/classes/CCSPlayerPawn.h"
#include "source2mod/sdk/schema/classes/CGameSceneNode.h"
#include "source2mod/sdk/schema/classes/CPlayer_CameraServices.h"
#include "source2mod/sdk/schema/classes/CModelState.h"
#include "source2mod/sdk/schema/classes/CSkeletonInstance.h"
SOURCE2MOD_GLOBALVARS();

CUtlSymbolLarge CBaseModelEntity::GetModelName()
{
    CBodyComponent* bodyComponent = m_CBodyComponent();
    if (bodyComponent && bodyComponent->m_pSceneNode() && bodyComponent->m_pSceneNode()->GetSkeletonInstance())
    {
        return bodyComponent->m_pSceneNode()->GetSkeletonInstance()->m_modelState().m_ModelName();
    }

    return CUtlSymbolLarge();
}

// As the engine's EyePosition (it returns by value, which a gamedata call
// cannot take on both ABIs): a player looking through another entity
// (camera services' m_hViewEntity) has that one's eyes; anything else its
// origin plus its view offset.
Vector CBaseModelEntity::GetEyePosition()
{
    if (CCSPlayerPawn* pPawn = IsPlayerPawn())
    {
        CPlayer_CameraServices* pCamera = pPawn->m_pCameraServices();
        CBaseEntity* pView = pCamera ? pCamera->m_hViewEntity().Get() : nullptr;
        if (pView && pView != this)
        {
            if (auto* pModel = dynamic_cast<CBaseModelEntity*>(pView))
                return pModel->GetEyePosition();
            return pView->GetAbsOrigin();
        }
    }

    const Vector vecOffset(m_vecViewOffset().m_vecX, m_vecViewOffset().m_vecY, m_vecViewOffset().m_vecZ);
    const Vector vecOrigin = GetAbsOrigin();
    return { vecOrigin.x + vecOffset.x, vecOrigin.y + vecOffset.y, vecOrigin.z + vecOffset.z };
}

void CBaseModelEntity::SetModel(const char* pszModel, HookChain eChain)
{
    SOURCE2MOD_CALL_FUNCTION(void(CBaseModelEntity*, const char*), "CBaseModelEntity::SetModel", eChain, this, pszModel);
}

// The engine's own setter, the one its "SetBodyGroup" input ends in -- without
// going through the input system and a "name,value" string.
void CBaseModelEntity::SetBodyGroup(const char* pszName, int iValue)
{
    SOURCE2MOD_CALL_FUNCTION(void(CBaseModelEntity*, const char*, int), "CBaseModelEntity::SetBodygroupByName", HookChain::Run, this,
                             pszName, iValue);
}

// As the game's CBaseEntity::GetModel: the skeleton's model state
static CModelState* ModelStateOf(CBaseModelEntity* pEntity)
{
    CBodyComponent* bodyComponent = pEntity->m_CBodyComponent();
    CGameSceneNode* sceneNode = bodyComponent ? bodyComponent->m_pSceneNode() : nullptr;
    CSkeletonInstance* skeleton = sceneNode ? sceneNode->GetSkeletonInstance() : nullptr;
    return skeleton ? &skeleton->m_modelState() : nullptr;
}

void* CBaseModelEntity::GetModel()
{
    CModelState* modelState = ModelStateOf(this);
    if (!modelState)
        return nullptr;

    // m_hModel's CStrongHandle points at the resource binding, whose first member is the CModel
    void** binding = reinterpret_cast<void**>(modelState->m_hModel().Get());
    return binding ? *binding : nullptr;
}

int CBaseModelEntity::GetBodygroupByName(const char* pszGroupName)
{
    void* model = GetModel();
    if (!model || !pszGroupName)
        return -1;

    // The group's index in the model; the value is the entity's choice for it. SetBodyGroup only
    // queues a request that the game applies later in the tick, so this reads the value before it.
    const int iGroup = SOURCE2MOD_CALL_FUNCTION(int(void*, const char*), "CModel::FindBodygroupByName", HookChain::Run, model, pszGroupName);

    CUtlVector<int32_t>& choices = ModelStateOf(this)->m_nBodyGroupChoices();
    return (iGroup >= 0 && iGroup < choices.Count()) ? choices[iGroup] : -1;
}
