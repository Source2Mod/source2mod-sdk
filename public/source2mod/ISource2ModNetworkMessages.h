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
 * @file ISource2ModNetworkMessages.h
 * @brief Interface for manipulating and sending Source2 network (protobuf) messages.
 *
 * Provides functionality for:
 * * Allocating and deallocating network messages by ID or partial name
 * * Reading and writing protobuf fields via reflection (scalar, repeated, nested)
 * * Sending messages to individual players or a set of players
 * * Hooking outgoing server/client network messages
 */

#ifndef _INCLUDE_ISOURCE2MOD_NETWORK_MESSAGES_H
#define _INCLUDE_ISOURCE2MOD_NETWORK_MESSAGES_H

#pragma once
#include "ISource2ModPlugin.h"
#include "ISource2ModTypes.h"

#include <color.h>
#include <engine2/isource2server.h>
#include <engine2/ivengineserver2.h>
#include <mathlib/vector.h>

#include <cstdint>
#include <functional>

/// A net message hook (HookServerMessage / HookClientMessage / HookServerInternalMessage).
using Source2ModNetMessageHookId = Source2ModHookId;

/* =========================
Windows macro collisions
========================= */

/*
 * windows.h defines SendMessage as SendMessageA/SendMessageW. It does not
 * error out the way FreeModule does -- it quietly renames the method below and
 * every call through NET_MSG_SEND -- which is worse, because a translation
 * unit that did not pull windows.h in then sees a different class. Drop it.
 */
#ifdef SendMessage
#undef SendMessage
#endif

/* =========================
Callback types
========================= */

/**
 * @brief Hook called when the server sends a message to a set of clients.
 *
 * @param clients  Bitmask of recipient client slots (64-bit, one bit per slot).
 * @param messageid Network message ID.
 * @param msg       Opaque pointer to the protobuf message (cast to google::protobuf::Message*).
 *
 * @return Action::Ignore to allow, Action::Supersede to block.
 */
using NetMessageServerHook = Source2ModCallback<Action(uint64_t* clients, int messageid, void* msg)>;

/**
 * @brief Hook called when a client sends a message to the server, or for internal server sends.
 *
 * @param playerid  Sender/recipient slot index.
 * @param messageid Network message ID.
 * @param msg       Opaque pointer to the protobuf message.
 *
 * @return Action::Ignore to allow, Action::Supersede to block.
 */
using NetMessageClientHook = Source2ModCallback<Action(CPlayerSlot slot, int messageid, void* msg)>;

/* =========================
Core Source2Mod Network Messages
========================= */

/**
 * @brief Interface for working with Source2 network messages.
 *
 * All field access is done via protobuf reflection using field names.
 * The @p msg pointer is an opaque handle to an allocated protobuf message;
 * always deallocate with DeallocateNetMessage() when done.
 */
#define SOURCE2MOD_NETWORKMESSAGES_INTERFACE "ISource2ModNetworkMessages002"

class ISource2ModNetworkMessages
{
public:
    virtual ~ISource2ModNetworkMessages() = default;

    /* =========================
    Allocation
    ========================= */

    /**
     * @brief Allocates a network message by its numeric ID.
     *
     * @param nMsgid Message ID.
     * @return Opaque message pointer, or nullptr on failure.
     */
    virtual void* AllocateNetMessageByID(int nMsgid) = 0;

    /**
     * @brief Allocates a network message by a partial name match.
     *
     * @param pszName Partial name string (e.g. "CSVCMsg_UserMessage").
     * @return Opaque message pointer, or nullptr on failure.
     */
    virtual void* AllocateNetMessageByPartialName(const char* pszName) = 0;

    /**
     * @brief Deallocates a previously allocated network message.
     *
     * @param pMsg Message pointer returned by Allocate*.
     */
    virtual void DeallocateNetMessage(void* pMsg) = 0;

    /* =========================
    Field presence
    ========================= */

    /**
     * @brief Returns true if a singular field is set on the message.
     */
    virtual bool HasField(void* pMsg, const char* pszFieldName) = 0;

    /* =========================
    int32
    ========================= */

    virtual int GetInt32(void* pMsg, const char* pszFieldName) = 0;
    virtual int GetRepeatedInt32(void* pMsg, const char* pszFieldName, int nIndex) = 0;
    virtual void SetInt32(void* pMsg, const char* pszFieldName, int nValue) = 0;
    virtual void SetRepeatedInt32(void* pMsg, const char* pszFieldName, int nIndex, int nValue) = 0;
    virtual void AddInt32(void* pMsg, const char* pszFieldName, int nValue) = 0;

    /* =========================
    int64
    ========================= */

    virtual int64_t GetInt64(void* pMsg, const char* pszFieldName) = 0;
    virtual int64_t GetRepeatedInt64(void* pMsg, const char* pszFieldName, int nIndex) = 0;
    virtual void SetInt64(void* pMsg, const char* pszFieldName, int64_t nValue) = 0;
    virtual void SetRepeatedInt64(void* pMsg, const char* pszFieldName, int nIndex, int64_t nValue) = 0;
    virtual void AddInt64(void* pMsg, const char* pszFieldName, int64_t nValue) = 0;

    /* =========================
    uint32
    ========================= */

    virtual uint32_t GetUInt32(void* pMsg, const char* pszFieldName) = 0;
    virtual uint32_t GetRepeatedUInt32(void* pMsg, const char* pszFieldName, int nIndex) = 0;
    virtual void SetUInt32(void* pMsg, const char* pszFieldName, uint32_t nValue) = 0;
    virtual void SetRepeatedUInt32(void* pMsg, const char* pszFieldName, int nIndex, uint32_t nValue) = 0;
    virtual void AddUInt32(void* pMsg, const char* pszFieldName, uint32_t nValue) = 0;

    /* =========================
    uint64
    ========================= */

    virtual uint64_t GetUInt64(void* pMsg, const char* pszFieldName) = 0;
    virtual uint64_t GetRepeatedUInt64(void* pMsg, const char* pszFieldName, int nIndex) = 0;
    virtual void SetUInt64(void* pMsg, const char* pszFieldName, uint64_t nValue) = 0;
    virtual void SetRepeatedUInt64(void* pMsg, const char* pszFieldName, int nIndex, uint64_t nValue) = 0;
    virtual void AddUInt64(void* pMsg, const char* pszFieldName, uint64_t nValue) = 0;

    /* =========================
    bool
    ========================= */

    virtual bool GetBool(void* pMsg, const char* pszFieldName) = 0;
    virtual bool GetRepeatedBool(void* pMsg, const char* pszFieldName, int nIndex) = 0;
    virtual void SetBool(void* pMsg, const char* pszFieldName, bool bValue) = 0;
    virtual void SetRepeatedBool(void* pMsg, const char* pszFieldName, int nIndex, bool bValue) = 0;
    virtual void AddBool(void* pMsg, const char* pszFieldName, bool bValue) = 0;

    /* =========================
    float
    ========================= */

    virtual float GetFloat(void* pMsg, const char* pszFieldName) = 0;
    virtual float GetRepeatedFloat(void* pMsg, const char* pszFieldName, int nIndex) = 0;
    virtual void SetFloat(void* pMsg, const char* pszFieldName, float flValue) = 0;
    virtual void SetRepeatedFloat(void* pMsg, const char* pszFieldName, int nIndex, float flValue) = 0;
    virtual void AddFloat(void* pMsg, const char* pszFieldName, float flValue) = 0;

    /* =========================
    double
    ========================= */

    virtual double GetDouble(void* pMsg, const char* pszFieldName) = 0;
    virtual double GetRepeatedDouble(void* pMsg, const char* pszFieldName, int nIndex) = 0;
    virtual void SetDouble(void* pMsg, const char* pszFieldName, double flValue) = 0;
    virtual void SetRepeatedDouble(void* pMsg, const char* pszFieldName, int nIndex, double flValue) = 0;
    virtual void AddDouble(void* pMsg, const char* pszFieldName, double flValue) = 0;

    /* =========================
    string
    ========================= */

    virtual std::string GetString(void* pMsg, const char* pszFieldName) = 0;
    virtual std::string GetRepeatedString(void* pMsg, const char* pszFieldName, int nIndex) = 0;
    virtual void SetString(void* pMsg, const char* pszFieldName, const char* pszValue) = 0;
    virtual void SetRepeatedString(void* pMsg, const char* pszFieldName, int nIndex, const char* pszValue) = 0;
    virtual void AddString(void* pMsg, const char* pszFieldName, const char* pszValue) = 0;

    /* =========================
    Vector2D
    ========================= */

    virtual Vector2D GetVector2D(void* pMsg, const char* pszFieldName) = 0;
    virtual Vector2D GetRepeatedVector2D(void* pMsg, const char* pszFieldName, int nIndex) = 0;
    virtual void SetVector2D(void* pMsg, const char* pszFieldName, Vector2D vecValue) = 0;
    virtual void SetRepeatedVector2D(void* pMsg, const char* pszFieldName, int nIndex, Vector2D vecValue) = 0;
    virtual void AddVector2D(void* pMsg, const char* pszFieldName, Vector2D vecValue) = 0;

    /* =========================
    Vector
    ========================= */

    virtual Vector GetVector(void* pMsg, const char* pszFieldName) = 0;
    virtual Vector GetRepeatedVector(void* pMsg, const char* pszFieldName, int nIndex) = 0;
    virtual void SetVector(void* pMsg, const char* pszFieldName, Vector vecValue) = 0;
    virtual void SetRepeatedVector(void* pMsg, const char* pszFieldName, int nIndex, Vector vecValue) = 0;
    virtual void AddVector(void* pMsg, const char* pszFieldName, Vector vecValue) = 0;

    /* =========================
    Color
    ========================= */

    virtual Color GetColor(void* pMsg, const char* pszFieldName) = 0;
    virtual Color GetRepeatedColor(void* pMsg, const char* pszFieldName, int nIndex) = 0;
    virtual void SetColor(void* pMsg, const char* pszFieldName, Color clrValue) = 0;
    virtual void SetRepeatedColor(void* pMsg, const char* pszFieldName, int nIndex, Color clrValue) = 0;
    virtual void AddColor(void* pMsg, const char* pszFieldName, Color clrValue) = 0;

    /* =========================
    QAngle
    ========================= */

    virtual QAngle GetQAngle(void* pMsg, const char* pszFieldName) = 0;
    virtual QAngle GetRepeatedQAngle(void* pMsg, const char* pszFieldName, int nIndex) = 0;
    virtual void SetQAngle(void* pMsg, const char* pszFieldName, QAngle angValue) = 0;
    virtual void SetRepeatedQAngle(void* pMsg, const char* pszFieldName, int nIndex, QAngle angValue) = 0;
    virtual void AddQAngle(void* pMsg, const char* pszFieldName, QAngle angValue) = 0;

    /* =========================
    bytes
    ========================= */

    /**
     * @brief Copies a bytes field into @p out.
     *
     * Pass @p out as nullptr to query the size without copying.
     * @return Number of bytes in the field.
     */
    virtual int GetBytes(uint8_t* pOut, void* pMsg, const char* pszFieldName) = 0;
    virtual int GetRepeatedBytes(uint8_t* pOut, void* pMsg, const char* pszFieldName, int nIndex) = 0;
    virtual void SetBytes(void* pMsg, const char* pszFieldName, const char* pszValue, int nValueLength) = 0;
    virtual void SetRepeatedBytes(void* pMsg, const char* pszFieldName, int nIndex, const char* pszValue, int nValueLength) = 0;
    virtual void AddBytes(void* pMsg, const char* pszFieldName, const char* pszValue, int nValueLength) = 0;

    /* =========================
    Nested messages
    ========================= */

    /**
     * @brief Returns a mutable pointer to a singular nested message field.
     */
    virtual void* GetNestedMessage(void* pMsg, const char* pszFieldName) = 0;

    /**
     * @brief Returns a mutable pointer to a repeated nested message element.
     */
    virtual void* GetRepeatedNestedMessage(void* pMsg, const char* pszFieldName, int nIndex) = 0;

    /**
     * @brief Appends a new element to a repeated nested message field and returns it.
     */
    virtual void* AddNestedMessage(void* pMsg, const char* pszFieldName) = 0;

    /* =========================
    Repeated field utilities
    ========================= */

    virtual int GetRepeatedFieldSize(void* pMsg, const char* pszFieldName) = 0;
    virtual void ClearRepeatedField(void* pMsg, const char* pszFieldName) = 0;

    /**
     * @brief Clears all fields on the message.
     */
    virtual void Clear(void* pMsg) = 0;

    /* =========================
    Sending
    ========================= */

    /**
     * @brief Sends a network message to a single player.
     *
     * @param pMsg      Allocated message to send (not freed by this call).
     * @param nMsgid    Message ID matching the allocation.
     * @param playerid Recipient slot index.
     */
    virtual void SendMessage(void* pMsg, int nMsgid, CPlayerSlot slot) = 0;

    /**
     * @brief Sends a network message to a set of players.
     *
     * @param pMsg        Allocated message to send (not freed by this call).
     * @param nMsgid      Message ID matching the allocation.
     * @param nPlayermask 64-bit bitmask; bit N = slot N.
     */
    virtual void SendMessageToPlayers(void* pMsg, int nMsgid, uint64_t nPlayermask) = 0;

    /* =========================
    Hooks
    ========================= */

    /**
     * @brief Hooks outgoing server-to-client messages.
     *
     * A plugin may hook as often as it likes; each handler runs. The
     * source2mod drops what a plugin still holds when it unloads, so a plugin
     * that forgets to unhook does not leave the engine calling into a closed
     * library. Whose a hook is, the core reads off the handler (see
     * Source2ModCallback).
     *
     * @param handler A function, an object and a method, or a lambda
     * @return The id UnhookServerMessage(id) takes
     */
    virtual Source2ModNetMessageHookId HookServerMessage(NetMessageServerHook handler) = 0;

    /**
     * @brief Drops the hook with this handler -- a function or an object and
     * a method; a lambda goes by its id.
     *
     * @return true when one was found
     */
    virtual bool UnhookServerMessage(const NetMessageServerHook& handler) = 0;

    /**
     * @brief Drops the hook HookServerMessage() returned the id for.
     *
     * @return true when it was still there
     */
    virtual bool UnhookServerMessage(Source2ModNetMessageHookId nId) = 0;

    /**
     * @brief Hooks incoming client-to-server messages (as HookServerMessage()).
     *
     * @return The id UnhookClientMessage(id) takes
     */
    virtual Source2ModNetMessageHookId HookClientMessage(NetMessageClientHook handler) = 0;

    /**
     * @brief Drops the hook with this handler -- a function or an object and
     * a method; a lambda goes by its id.
     *
     * @return true when one was found
     */
    virtual bool UnhookClientMessage(const NetMessageClientHook& handler) = 0;

    /**
     * @brief Drops the hook HookClientMessage() returned the id for.
     *
     * @return true when it was still there
     */
    virtual bool UnhookClientMessage(Source2ModNetMessageHookId nId) = 0;

    /**
     * @brief Hooks internal server-side message sends, per client (as
     * HookServerMessage()).
     *
     * @return The id UnhookServerInternalMessage(id) takes
     */
    virtual Source2ModNetMessageHookId HookServerInternalMessage(NetMessageClientHook handler) = 0;

    /**
     * @brief Drops the hook with this handler -- a function or an object and
     * a method; a lambda goes by its id.
     *
     * @return true when one was found
     */
    virtual bool UnhookServerInternalMessage(const NetMessageClientHook& handler) = 0;

    /**
     * @brief Drops the hook HookServerInternalMessage() returned the id for.
     *
     * @return true when it was still there
     */
    virtual bool UnhookServerInternalMessage(Source2ModNetMessageHookId nId) = 0;
};

/**
 * @brief Shorthand accessors via g_pSource2ModAPI.
 */
#define NET_MSG_ALLOC_BY_ID(id)              g_pSource2ModNetworkMessages->AllocateNetMessageByID(id)
#define NET_MSG_ALLOC_BY_NAME(name)          g_pSource2ModNetworkMessages->AllocateNetMessageByPartialName(name)
#define NET_MSG_FREE(msg)                    g_pSource2ModNetworkMessages->DeallocateNetMessage(msg)
#define NET_MSG_SEND(msg, id, slot)          g_pSource2ModNetworkMessages->SendMessage(msg, id, slot)
#define NET_MSG_SEND_PLAYERS(msg, id, mask)  g_pSource2ModNetworkMessages->SendMessageToPlayers(msg, id, mask)

/**
 * @brief Hook macros, matching HOOK_GAME_EVENT and HOOK_CONVAR_CHANGE.
 */
#define HOOK_SERVER_MESSAGE(...)             g_pSource2ModNetworkMessages->HookServerMessage(__VA_ARGS__)
#define UNHOOK_SERVER_MESSAGE(...)           g_pSource2ModNetworkMessages->UnhookServerMessage(__VA_ARGS__)
#define HOOK_CLIENT_MESSAGE(...)             g_pSource2ModNetworkMessages->HookClientMessage(__VA_ARGS__)
#define UNHOOK_CLIENT_MESSAGE(...)           g_pSource2ModNetworkMessages->UnhookClientMessage(__VA_ARGS__)
#define HOOK_SERVER_INTERNAL_MESSAGE(...)    g_pSource2ModNetworkMessages->HookServerInternalMessage(__VA_ARGS__)
#define UNHOOK_SERVER_INTERNAL_MESSAGE(...)  g_pSource2ModNetworkMessages->UnhookServerInternalMessage(__VA_ARGS__)

#endif //_INCLUDE_ISOURCE2MOD_NETWORK_MESSAGES_H
