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

* @file ISource2ModTypes.h
* @brief Types shared by every source2mod callback.
*
* Defines:
* * Action    -- what a callback tells Source2Mod to do with the original (KHook::Action)
* * HookChain -- whether an SDK helper's call into the game runs the hooks on it
  */

#ifndef _INCLUDE_ISOURCE2MOD_TYPES_H
#define _INCLUDE_ISOURCE2MOD_TYPES_H

#pragma once
#include "ISource2ModKHook.h"

#include <khook.hpp>

#include <cstdint>
#include <cstring>
#include <functional>
#include <type_traits>
#include <utility>

/// A plugin's id; the core hands it to Load().
using PluginId = int;


/// What a Register* / Hook* call returns and the matching Unregister* /
/// Unhook* takes: the one handler it registered. 0 is never handed out.
using Source2ModHookId = int;

/* =========================
Callbacks
========================= */

template <typename SIG>
class Source2ModCallback;

/**
 * @brief A source2mod handler: a lambda, a free or static function, or an
 * object and one of its methods.
 *
 * @code
 * g_pSource2ModCommands->RegisterConCommand("jbtestend", TestEndRound);               // function
 * g_pSource2ModCommands->RegisterConCommand("jbtestend", &Commands::TestEndRound);    // static method
 * g_pSource2ModCommands->RegisterConCommand("jbtestend", { this, &Plugin::OnTest });
 * g_pSource2ModCommands->RegisterConCommand("jbtestend", [](auto&, auto&, bool) {});  // lambda
 * @endcode
 *
 * A function or an object-and-method is also remembered by what it is, so
 * the same one handed to Unregister* / Unhook* finds it again; a lambda has
 * no such identity and is removed by the id its Register* / Hook* returned.
 */
template <typename R, typename... A>
class Source2ModCallback<R(A...)>
{
public:
    Source2ModCallback() = default;

    /// A free function or a static method. Its signature only has to be
    /// callable as this one (a game hook handler may answer a bare Action).
    template <typename FR, typename... FA,
              typename = std::enable_if_t<std::is_invocable_r_v<R, FR (*)(FA...), A...>>>
    Source2ModCallback(FR (*pfnFn)(FA...))
        : m_fn(pfnFn)
    {
        if (pfnFn)
            Key(nullptr, &pfnFn, sizeof(pfnFn));
    }

    /// An object and one of its methods.
    template <typename C, typename MR, typename... MA>
    Source2ModCallback(C* pObject, MR (C::*method)(MA...))
        : m_fn([pObject, method](A... args) -> R { return (pObject->*method)(std::forward<A>(args)...); })
    {
        Key(pObject, &method, sizeof(method));
    }

    template <typename C, typename MR, typename... MA>
    Source2ModCallback(const C* pObject, MR (C::*method)(MA...) const)
        : m_fn([pObject, method](A... args) -> R { return (pObject->*method)(std::forward<A>(args)...); })
    {
        Key(pObject, &method, sizeof(method));
    }

    /// A lambda or any other callable.
    template <typename F,
              typename = std::enable_if_t<!std::is_same_v<std::decay_t<F>, Source2ModCallback> &&
                                          !std::is_pointer_v<std::decay_t<F>> &&
                                          !std::is_function_v<std::remove_reference_t<F>> &&
                                          std::is_invocable_r_v<R, F&, A...>>>
    Source2ModCallback(F&& callable)
        : m_fn(std::forward<F>(callable))
    {
    }

    R operator()(A... args) const { return m_fn(std::forward<A>(args)...); }

    explicit operator bool() const { return static_cast<bool>(m_fn); }

    /// A function or object-and-method the Unregister* / Unhook* calls can
    /// find again; false for a lambda.
    bool HasIdentity() const { return m_keyed; }

    /// The same function, or the same method of the same object.
    bool SameAs(const Source2ModCallback& other) const
    {
        return m_keyed && other.m_keyed && m_object == other.m_object && std::memcmp(m_key, other.m_key, sizeof(m_key)) == 0;
    }

private:
    void Key(const void* pObject, const void* pBytes, std::size_t uSize)
    {
        static_assert(sizeof(void (Source2ModCallback::*)()) <= sizeof(m_key), "member pointer too large");
        m_object = pObject;
        std::memcpy(m_key, pBytes, uSize < sizeof(m_key) ? uSize : sizeof(m_key));
        m_keyed = true;
    }

    std::function<R(A...)> m_fn;
    const void* m_object = nullptr;
    unsigned char m_key[16] = {};
    bool m_keyed = false;
};

/* =========================
Hook control
========================= */

/**
 * @brief What a source2mod callback (command listener, game event hook, net
 * message hook, entity output listener) did about the original.
 *
 * KHook's own result type, so a KHook handler hands a listener's answer straight
 * through and a listener returns what a hook would:
 *
 * * Ignore    -- did nothing; the original runs as it would have.
 * * Override  -- changed something (the event, the return value) but the
 *                original still runs. Pre only.
 * * Supersede -- block the original entirely. Pre only.
 */
using Action = KHook::Action;

/**
 * @brief Whether an SDK helper's call into the game goes through the hooks
 * plugins placed on the function it calls.
 *
 * Every schema helper that calls a hookable game function (TakeDamage,
 * GiveNamedItem, TerminateRound, SetModel, ...) takes one as its last
 * argument:
 *
 * * Run    -- through the Pre/Post chain, as if the game made the call. Right
 *             when the plugin stands in for the game -- a weapon dealing
 *             damage, a round reward handing out an item -- and other plugins'
 *             rules should apply.
 * * Bypass -- straight to the original, past every hook (inline detours and
 *             vtable hooks alike). Right when the server was told to do it --
 *             an admin command, a forced round end -- or when calling the very
 *             function you are hooking, where Run would recurse.
 *
 * The default of each helper is what it always did, so existing calls keep
 * their behaviour; see the helper's declaration.
 *
 * @code
 * pItemServices->GiveNamedItem("weapon_ak47");                        // hooks run
 * pController->TakeDamage(pAttacker, 50, DMG_BULLET, HookChain::Run); // opt in
 * @endcode
 */
enum class HookChain : uint8_t
{
    Run,
    Bypass,
};

/**
 * @brief The function to call for a resolved address: the address itself, or,
 * for HookChain::Bypass, the original behind any detour on it.
 *
 * Resolve at the call, not once: a hook installed later changes the answer.
 */
template <typename FN>
inline FN ResolveHookChain(FN fn, HookChain eChain)
{
    if (eChain != HookChain::Bypass || !fn)
        return fn;

    return reinterpret_cast<FN>(KHook::FindOriginal(reinterpret_cast<void*>(fn)));
}

/**
 * @brief The function to call for vtable slot nIndex of pThis: whatever the
 * slot holds, or, for HookChain::Bypass, the original behind both a vtable hook
 * on the slot and a detour on the function it points at.
 */
inline void* ResolveHookChainVirtual(void* pThis, int iIndex, HookChain eChain)
{
    void** pVTable = pThis ? *static_cast<void***>(pThis) : nullptr;
    if (!pVTable || iIndex < 0)
        return nullptr;

    if (eChain != HookChain::Bypass)
        return pVTable[iIndex];

    return KHook::FindOriginal(KHook::FindOriginalVirtual(pVTable, iIndex));
}


// A raw KHook hook carries the hooked member function and the callbacks in its
// type. CTAD would derive that from the constructor arguments, but MSVC cannot,
// so this takes it from the member the hook is stored in instead -- for a
// constructor's initialiser list:
//
//     KHOOK_NEW(m_hGameFrame, &ISource2Server::GameFrame, this, nullptr, &Plugin::Hook_GameFrame)
//
// The address lookup, Add/Configure and Remove/delete stay yours. The
// KHOOK_VIRTUAL / KHOOK_MEMBER / KHOOK_FUNCTION macros in ISource2ModHooks.h do all
// of that in one line, which is what a plugin normally wants.
#define KHOOK_NEW(member, ...) member(new std::remove_pointer_t<decltype(member)>(__VA_ARGS__))

#endif //_INCLUDE_ISOURCE2MOD_TYPES_H
