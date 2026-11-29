//====== Copyright © 1996-2005, Valve Corporation, All rights reserved. =======
//
// Purpose: CModel, the loaded model a model entity's skeleton points at.
//
//=============================================================================

#ifndef MODEL_H
#define MODEL_H
#ifdef _WIN32
#pragma once
#endif

#include <buffer_string.h>
#include <mathlib/vector.h>
#include <utlstring.h>
#include <utlstringtoken.h>
#include <utlvector.h>

// CModel is not a schema class (PermModelData_t, its source data, is laid out
// differently), so only what was checked against both platforms' code and a
// live model is named; the stretches between are unknown. Nothing constructs
// one: it is read through CBaseModelEntity::GetModel.

// One value a body group takes ("firstperson_default", ...).
struct ModelBodyGroupChoice_t
{
    CUtlStringToken m_nameToken;  // the name's token, what lookups by name compare
    CBufferString m_name;
};

// One body group of the model ("first_or_third_person", ...); the entity's
// value for it (m_nBodyGroupChoices) is an index into its choices.
struct ModelBodyGroup_t
{
    CUtlStringToken m_nameToken;                    // the name's token, what lookups by name compare
    const char* m_pszName;
    CUtlVector<uint64> m_choiceMeshGroupMasks;      // per choice, the mesh groups it shows
    CUtlVector<ModelBodyGroupChoice_t> m_choices;
    uint64 m_nMeshGroupMask;                        // every choice's mesh groups together
    uint64 m_unk001;
};

class CModel
{
public:
    int GetBodyGroupCount() const { return m_bodyGroups.Count(); }

    /// The body group at an index, nullptr when there is none.
    const ModelBodyGroup_t* GetBodyGroup(int iGroup) const
    {
        return (iGroup >= 0 && iGroup < m_bodyGroups.Count()) ? &m_bodyGroups[iGroup] : nullptr;
    }

    const char* GetBodyGroupName(int iGroup) const
    {
        const ModelBodyGroup_t* pGroup = GetBodyGroup(iGroup);
        return pGroup && pGroup->m_pszName ? pGroup->m_pszName : "";
    }

    /// The body group's index, -1 when the model has none of that name. Case does not matter.
    int FindBodyGroupByName(const char* pszName) const
    {
        const CUtlStringToken token(pszName ? pszName : "");
        for (int i = 0; i < m_bodyGroups.Count(); i++)
            if (m_bodyGroups[i].m_nameToken == token)
                return i;
        return -1;
    }

    /// How many values the body group takes, 0 for no such group.
    int GetBodyGroupChoiceCount(int iGroup) const
    {
        const ModelBodyGroup_t* pGroup = GetBodyGroup(iGroup);
        return pGroup ? pGroup->m_choices.Count() : 0;
    }

    /// The name of one value of the body group, "" for none.
    const char* GetBodyGroupChoiceName(int iGroup, int iChoice) const
    {
        const ModelBodyGroup_t* pGroup = GetBodyGroup(iGroup);
        if (!pGroup || iChoice < 0 || iChoice >= pGroup->m_choices.Count())
            return "";
        return pGroup->m_choices[iChoice].m_name.Get();
    }

    /// The value of the body group with this name, -1 for none. Case does not matter.
    int FindBodyGroupChoiceByName(int iGroup, const char* pszChoice) const
    {
        const ModelBodyGroup_t* pGroup = GetBodyGroup(iGroup);
        if (!pGroup || !pszChoice || !*pszChoice)
            return -1;
        const CUtlStringToken token(pszChoice);
        for (int i = 0; i < pGroup->m_choices.Count(); i++)
            if (pGroup->m_choices[i].m_nameToken == token)
                return i;
        return -1;
    }

    /// The mesh groups one value of the body group shows, 0 for none.
    uint64 GetBodyGroupChoiceMeshGroupMask(int iGroup, int iChoice) const
    {
        const ModelBodyGroup_t* pGroup = GetBodyGroup(iGroup);
        if (!pGroup || iChoice < 0 || iChoice >= pGroup->m_choiceMeshGroupMasks.Count())
            return 0;
        return pGroup->m_choiceMeshGroupMasks[iChoice];
    }

public:
    void* m_pVTable;
    CUtlString m_name;                          // "agents/models/tm_phoenix/tm_phoenix.vmdl"
    uint32 m_unk001;
    uint32 m_unk002;
    Vector m_vHullMin;
    Vector m_vHullMax;
    Vector m_vViewMin;
    Vector m_vViewMax;
    uint8 m_unk003[0xb0];
    CUtlVector<CUtlString> m_meshGroups;        // "<body group>_@<choice>_#&<choice name>", one per mesh group
    uint8 m_unk004[0x170];
    CUtlVector<ModelBodyGroup_t> m_bodyGroups;
    CUtlVector<int> m_unk005;
};

#endif // MODEL_H
