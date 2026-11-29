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

/**

* @file ISource2ModConVars.h
* @brief Interface for managing and interacting with console variables (ConVars).
*
* Provides functionality for:
* * Querying ConVars by name
* * Reading and writing values
* * Accessing metadata (type, flags, help text)
* * Creating and deleting ConVars
*
* @note ConVars are identified by an internal access index.
  */

#ifndef _INCLUDE_ISOURCE2MOD_CONVARS_H
#define _INCLUDE_ISOURCE2MOD_CONVARS_H

#pragma once
#include "ISource2ModTypes.h"

#include <playerslot.h>

// Before ISource2ModPlugin.h: ISource2ModClients.h, which it pulls in, uses them too.

/// What a client answered a QueryClientConVar (SourceMod's ConVarQueryResult).
enum ESource2ModConVarQueryResult
{
    SOURCE2MOD_CVARQUERY_CANCELLED = -1, ///< the client left before it answered
    SOURCE2MOD_CVARQUERY_OKAY = 0,       ///< the value is the client's
    SOURCE2MOD_CVARQUERY_NOTFOUND,       ///< the client has no such ConVar
    SOURCE2MOD_CVARQUERY_NOTVALID,       ///< a ConCommand, not a ConVar
    SOURCE2MOD_CVARQUERY_PROTECTED,      ///< FCVAR_PROTECTED, the value is withheld
};

/**
 * @brief The answer to a QueryClientConVar.
 * @param cookie What QueryClientConVar returned.
 * @param value  The client's value; empty unless the result is OKAY.
 */
using ClientConVarQueryCallback = Source2ModCallback<void(CPlayerSlot slot, int cookie, ESource2ModConVarQueryResult result,
                                                         const char* name, const char* value)>;

#include "ISource2ModPlugin.h"

#include <convar.h>
#include <engine2/isource2server.h>
#include <engine2/ivengineserver2.h>

#include <string>
#include <type_traits>

/// A ConVar change hook (HookConVarChange).
using Source2ModConVarHookId = Source2ModHookId;

/* =========================
Forward declarations
========================= */

class ConVarRefAbstract;

/* =========================
Core Source2Mod ConVars
========================= */

/**

* @brief Interface for interacting with engine ConVars.
  */
/**
 * @brief Callback type for ConVar value changes.
 *
 * @param ref The ConVar that changed
 * @param slot Split-screen slot the change applies to
 * @param pszNewValue Value being set
 * @param pszOldValue Value being replaced
 */
using ConVarChangeHandler = Source2ModCallback<void(ConVarRefAbstract* ref, CSplitScreenSlot slot,
                                                  const char* pszNewValue, const char* pszOldValue)>;

#define SOURCE2MOD_CONVARS_INTERFACE "ISource2ModConVars005"

/// Access index meaning "no such ConVar" -- the engine's own invalid index.
/// 0 is a real ConVar, so test against this, never against zero.
inline constexpr uint16 SOURCE2MOD_INVALID_CONVAR_INDEX = 0xFFFF;

class ISource2ModConVars
{
public:
    virtual ~ISource2ModConVars() = default;

    /**

    * @brief Retrieves access index of a ConVar by name.
    *
    * @param pszName ConVar name
    * @return Access index, or SOURCE2MOD_INVALID_CONVAR_INDEX if no
    *         ConVar has that name. 0 is a valid index, so compare against the
    *         sentinel rather than testing for zero.
      */
    virtual uint16 GetConvarAccessIndexByName(const char* pszName) = 0;

    /**

    * @brief Gets a ConVar reference wrapper.
      */
    virtual ConVarRefAbstract GetConvarRef(uint16 nAccessIndex) = 0;

    /**

    * @brief Gets ConVar name.
      */
    virtual const char* GetName(uint16 nAccessIndex) = 0;

    /**

    * @brief Gets help/description text.
      */
    virtual const char* GetHelpText(uint16 nAccessIndex) = 0;

    /**

    * @brief Gets ConVar type.
      */
    virtual EConVarType GetType(uint16 nAccessIndex) = 0;

    /**

    * @brief Gets flags (FCVAR_*).
      */
    virtual uint64 GetFlags(uint16 nAccessIndex) = 0;

    /**

    * @brief Sets flags (FCVAR_*).
      */
    virtual void SetFlags(uint16 nAccessIndex, uint64 nFlags) = 0;

    /**

    * @brief Gets pointer to underlying value.
    *
    * @note Type depends on ConVar type.
      */
    virtual void* GetValueAddress(uint16 nAccessIndex, CSplitScreenSlot slot = -1) = 0;

    /* =========================
    Typed getters
    ========================= */

    virtual const char* GetString(uint16 nAccessIndex, CSplitScreenSlot slot = -1) = 0;
    virtual bool GetBool(uint16 nAccessIndex, CSplitScreenSlot slot = -1) = 0;
    virtual int32 GetInt(uint16 nAccessIndex, CSplitScreenSlot slot = -1) = 0;
    virtual float GetFloat(uint16 nAccessIndex, CSplitScreenSlot slot = -1) = 0;
    virtual double GetDouble(uint16 nAccessIndex, CSplitScreenSlot slot = -1) = 0;

    /* =========================
    Typed setters
    ========================= */

    virtual void SetString(uint16 nAccessIndex, const char* pszValue, CSplitScreenSlot slot = -1) = 0;
    virtual void SetBool(uint16 nAccessIndex, bool bValue, CSplitScreenSlot slot = -1) = 0;
    virtual void SetInt(uint16 nAccessIndex, int32 nValue, CSplitScreenSlot slot = -1) = 0;
    virtual void SetFloat(uint16 nAccessIndex, float flValue, CSplitScreenSlot slot = -1) = 0;
    virtual void SetDouble(uint16 nAccessIndex, double flValue, CSplitScreenSlot slot = -1) = 0;

    /* =========================
    Complex types
    ========================= */

    virtual Vector2D GetVector2(uint16 nAccessIndex, CSplitScreenSlot slot = -1) = 0;
    virtual Vector GetVector3(uint16 nAccessIndex, CSplitScreenSlot slot = -1) = 0;
    virtual Vector4D GetVector4(uint16 nAccessIndex, CSplitScreenSlot slot = -1) = 0;
    virtual QAngle GetQAngle(uint16 nAccessIndex, CSplitScreenSlot slot = -1) = 0;
    virtual Color GetColor(uint16 nAccessIndex, CSplitScreenSlot slot = -1) = 0;

    virtual void SetVector2(uint16 nAccessIndex, const Vector2D& vecValue, CSplitScreenSlot slot = -1) = 0;
    virtual void SetVector3(uint16 nAccessIndex, const Vector& vecValue, CSplitScreenSlot slot = -1) = 0;
    virtual void SetVector4(uint16 nAccessIndex, const Vector4D& vecValue, CSplitScreenSlot slot = -1) = 0;
    virtual void SetQAngle(uint16 nAccessIndex, const QAngle& angValue, CSplitScreenSlot slot = -1) = 0;
    virtual void SetColor(uint16 nAccessIndex, const Color& clrValue, CSplitScreenSlot slot = -1) = 0;

    /* =========================
    Generic access
    ========================= */

    /**

    * @brief Gets value into user-provided buffer.
      */
    virtual void GetValue(uint16 nAccessIndex, void* pOutValue, CSplitScreenSlot slot = -1) = 0;

    /* =========================
    Change callbacks
    ========================= */

    /**
     * @brief Registers a listener for every ConVar value change.
     *
     * The engine only takes plain function pointers here, and only keeps one
     * list of them for the whole process. Source2Mod installs a single one of
     * those and fans out to the handlers registered through this, so a plugin
     * can use a capturing lambda and does not have to unregister on unload.
     *
     * A plugin may register as many as it likes.
     *
     * Whose it is, the core reads off the handler (see Source2ModCallback); what
     * a plugin still holds at unload the core drops for it.
     *
     * @param handler A function, an object and a method, or a lambda
     * @return The id UnhookConVarChange(id) takes
     */
    virtual Source2ModConVarHookId HookConVarChange(ConVarChangeHandler handler) = 0;

    /**
     * @brief Drops the change listener with this handler -- a function or an
     * object and a method; a lambda goes by its id.
     *
     * @return true when one was found
     */
    virtual bool UnhookConVarChange(const ConVarChangeHandler& handler) = 0;

    /**
     * @brief Drops the change listener HookConVarChange() returned the id for.
     *
     * @return true when it was still there
     */
    virtual bool UnhookConVarChange(Source2ModConVarHookId nId) = 0;

    /**

    * @brief Sets value from user-provided buffer.
      */
    virtual void SetValue(uint16 nAccessIndex, const void* pValue, CSplitScreenSlot slot = -1) = 0;

    /* =========================
    Creation / destruction
    ========================= */

    /**

    * @brief Creates a new ConVar.
    *
    * @param pszName ConVar name
    * @param eType Variable type
    * @param pszHelp Description text
    * @param nFlags FCVAR flags
    * @param bHasMin Whether min value is enforced
    * @param bHasMax Whether max value is enforced
    * @param pDefaultValue Default value pointer (const char* for EConVarType_String)
    * @param pMinValue Minimum value pointer; only read when hasMin is true, may be nullptr otherwise
    * @param pMaxValue Maximum value pointer; only read when hasMax is true, may be nullptr otherwise
    *
    * @return Access index of the created ConVar. If a ConVar with that name
    *         already exists, its index is returned and the arguments are
    *         ignored. SOURCE2MOD_INVALID_CONVAR_INDEX on bad arguments or an
    *         unsupported type.
    *
    * @note The engine has no way to unregister a ConVar, so one created here
    *       outlives the plugin that created it. When the plugin loads again,
    *       the same call returns the existing ConVar with its current value.
      */
    virtual uint16 CreateConVar(const char* pszName, EConVarType eType, const char* pszHelp, uint64 nFlags, bool bHasMin,
                                bool bHasMax, void* pDefaultValue, const void* pMinValue, const void* pMaxValue) = 0;

    /**

    * @brief Deletes a ConVar.
      */
    virtual void DeleteConVar(uint16 nAccessIndex) = 0;

    /**

    * @brief A ConVar of a plugin's own (a ConVar<T> it defines), reported by
    *        the ConVar_Register in SOURCE2MOD_SAVEVARS().
    *
    * When the plugin unloads it is taken out of the engine the way Metamod's
    * META_CONVAR_REGISTER does: its callbacks go and its data is invalidated,
    * so it is gone from the console and the next registration of the name
    * (the plugin loading again) sets it up anew.
      */
    virtual void TrackConVar(ConVarRefAbstract* pRef) = 0;

    /**

    * @brief A ConCommand of a plugin's own, as TrackConVar(). When the plugin
    *        unloads its callbacks go and it is hidden (FCVAR_DEVELOPMENTONLY):
    *        the engine cannot remove a command, only make it unreachable.
      */
    virtual void TrackConCommand(ConCommandRef* pRef) = 0;

    /**
     * @brief ISource2ModClients::QueryClientConVar: asks a client for any of
     * its ConVars (SVC_GetCvarValue); the callback runs when it answers, or
     * with CANCELLED when it disconnects first.
     *
     * @return A cookie the callback is handed back, or -1 (a bot, no client,
     *         no net channel) -- the callback is then never called.
     */
    virtual int QueryClientConVar(CPlayerSlot slot, const char* pszName, ClientConVarQueryCallback callback) = 0;

    /**
     * @brief ISource2ModClients::ReplicateConVar: sets a replicated ConVar's
     * value on one client only (NET_SetConVar); the server's own value and
     * every other client stay as they are.
     * @return false when the slot has no net channel (a bot, no client).
     */
    virtual bool ReplicateConVar(CPlayerSlot slot, const char* pszName, const char* pszValue) = 0;
};

#define CVAR_IDX(name)                  g_pSource2ModConVars->GetConvarAccessIndexByName(name)
#define CVAR_REF(idx)                   g_pSource2ModConVars->GetConvarRef(idx)
#define CVAR_GET_STR(idx, ...)          g_pSource2ModConVars->GetString(idx, ##__VA_ARGS__)
#define CVAR_GET_BOOL(idx, ...)         g_pSource2ModConVars->GetBool(idx, ##__VA_ARGS__)
#define CVAR_GET_INT(idx, ...)          g_pSource2ModConVars->GetInt(idx, ##__VA_ARGS__)
#define CVAR_GET_FLOAT(idx, ...)        g_pSource2ModConVars->GetFloat(idx, ##__VA_ARGS__)
#define CVAR_GET_DOUBLE(idx, ...)       g_pSource2ModConVars->GetDouble(idx, ##__VA_ARGS__)
#define CVAR_SET_STR(idx, v, ...)       g_pSource2ModConVars->SetString(idx, v, ##__VA_ARGS__)
#define CVAR_SET_BOOL(idx, v, ...)      g_pSource2ModConVars->SetBool(idx, v, ##__VA_ARGS__)
#define CVAR_SET_INT(idx, v, ...)       g_pSource2ModConVars->SetInt(idx, v, ##__VA_ARGS__)
#define CVAR_SET_FLOAT(idx, v, ...)     g_pSource2ModConVars->SetFloat(idx, v, ##__VA_ARGS__)
#define CVAR_SET_DOUBLE(idx, v, ...)    g_pSource2ModConVars->SetDouble(idx, v, ##__VA_ARGS__)
#define CVAR_CREATE(name, type, help, flags, hasMin, hasMax, def, minVal, maxVal) \
    g_pSource2ModConVars->CreateConVar(name, type, help, flags, hasMin, hasMax, def, minVal, maxVal)
#define CVAR_DELETE(idx)                g_pSource2ModConVars->DeleteConVar(idx)

/**
 * @brief Macro for listening to ConVar value changes.
 *
 * @param passfunc Callback function.
 */
#define HOOK_CONVAR_CHANGE(...) \
    g_pSource2ModConVars->HookConVarChange(__VA_ARGS__)

/**
 * @brief Macro for dropping a ConVar change hook (a function or an object
 * and a method; a lambda goes by the id HOOK_CONVAR_CHANGE returned).
 */
#define UNHOOK_CONVAR_CHANGE(...) \
    g_pSource2ModConVars->UnhookConVarChange(__VA_ARGS__)


/* =========================
Name-addressed helpers

The interface above is index-addressed, which is the right shape when a plugin
holds on to a ConVar. These are for the one-off case -- flip a cvar by name and
move on -- and do the lookup themselves. They go through s2sdk's ConVarRef
directly rather than the interface, so they work before Source2Mod's ConVar
manager is up.
========================= */

/**
 * @brief Clears flags on a ConVar found by name, e.g. FCVAR_CHEAT.
 *
 * @return false when there is no such ConVar, or its data is not available.
 */
inline bool UTIL_RemoveConVarFlags(const char* pszName, uint64 nFlags)
{
    if (!pszName) return false;

    ConVarRef ref(pszName);
    if (!ref.IsValidRef()) return false;

    ConVarRefAbstract var(ref);
    if (!var.IsConVarDataAvailable()) return false;

    if (!var.IsFlagSet(nFlags)) return true;

    var.RemoveFlags(nFlags);
    return true;
}

/**
 * @brief Sets flags on a ConVar found by name.
 */
inline bool UTIL_AddConVarFlags(const char* pszName, uint64 nFlags)
{
    if (!pszName) return false;

    ConVarRef ref(pszName);
    if (!ref.IsValidRef()) return false;

    ConVarRefAbstract var(ref);
    if (!var.IsConVarDataAvailable()) return false;

    var.AddFlags(nFlags);
    return true;
}

/**
 * @brief Sets a ConVar by name.
 *
 * The type is what decides how the value is written, so call it as
 * UTIL_SetConVar<int>("mp_freezetime", 5) when the literal would deduce to
 * something else.
 *
 * @return false when there is no such ConVar, or its data is not available.
 */
template <typename T>
inline bool UTIL_SetConVar(const char* pszName, const T& value, CSplitScreenSlot slot = -1)
{
    if (!pszName) return false;

    ConVarRef ref(pszName);
    if (!ref.IsValidRef()) return false;

    ConVarRefAbstract var(ref, TranslateConVarType<T>());
    if (!var.IsConVarDataAvailable()) return false;

    if constexpr (std::is_same_v<T, const char*> || std::is_same_v<T, char*>)
        return var.SetString(CUtlString{value ? value : ""}, slot);
    else if constexpr (std::is_same_v<T, std::string>)
        return var.SetString(CUtlString{value.c_str()}, slot);
    else
    {
        var.SetAs<T>(value, slot);
        return true;
    }
}

inline bool UTIL_SetConVar(const char* pszName, double v, CSplitScreenSlot slot = -1) { return UTIL_SetConVar<float64>(pszName, static_cast<float64>(v), slot); }
inline bool UTIL_SetConVar(const char* pszName, float v, CSplitScreenSlot slot = -1)  { return UTIL_SetConVar<float32>(pszName, static_cast<float32>(v), slot); }
inline bool UTIL_SetConVar(const char* pszName, int v, CSplitScreenSlot slot = -1)    { return UTIL_SetConVar<int32>(pszName, static_cast<int32>(v), slot); }
inline bool UTIL_SetConVar(const char* pszName, unsigned v, CSplitScreenSlot slot = -1) { return UTIL_SetConVar<uint32>(pszName, static_cast<uint32>(v), slot); }

#endif //_INCLUDE_ISOURCE2MOD_CONVARS_H
