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
 * @file ISource2ModModule.h
 * @brief Source2Mod-facing module interface (mirrors DynLibUtils::CModule).
 *
 * Plugins get an ISource2ModModule from g_pSource2ModModules; the core owns it
 * (never delete one).  The implementation inside Source2Mod
 * core delegates every call 1:1 to DynLibUtils::CModule so plugins are
 * fully decoupled from the DynLibUtils headers.
 */

#ifndef _INCLUDE_ISOURCE2MOD_MODULE_H
#define _INCLUDE_ISOURCE2MOD_MODULE_H

#pragma once
#include "ISource2ModMemory.h"

#include <cstddef>
#include <cstdint>

/* =========================
Windows macro collisions
========================= */

/*
 * windows.h defines GetModuleHandle as GetModuleHandleA/GetModuleHandleW,
 * which silently renames the method below -- see ISource2ModNetworkMessages.h for
 * why the quiet rename is the dangerous one.
 */
#ifdef GetModuleHandle
#undef GetModuleHandle
#endif

class ISource2ModModule
{
public:
    /**
     * @brief Describes a single section of a loaded module.
     */
    struct SectionInfo
    {
        uintptr_t base;
        size_t size;

        [[nodiscard]] inline bool IsValid() const noexcept { return base != 0; }
    };

    virtual ~ISource2ModModule() = default;

    /* =========================
    Pattern scanning
    ========================= */

    /**
     * @brief Scans the executable section for a byte-string pattern.
     *
     * Pattern format: "AB CD ?? EF" (space-separated hex bytes, ?? = wildcard).
     *
     * @param pszPattern      IDA-style pattern string.
     * @param startAddress Optional address to start scanning from.
     * @return Address of the first match, or an invalid (null) ISource2ModMemory.
     */
    [[nodiscard]] virtual ISource2ModMemory FindPattern(const char* pszPattern,
                                                     ISource2ModMemory startAddress = ISource2ModMemory()) const = 0;

    /**
     * @brief Scans a named section for a byte-string pattern.
     *
     * @param pszPattern      IDA-style pattern string.
     * @param pszSection      Section name, e.g. ".text" or ".rdata".
     * @param startAddress Optional address to start scanning from.
     * @return Address of the first match, or an invalid (null) ISource2ModMemory.
     */
    [[nodiscard]] virtual ISource2ModMemory FindPatternInSection(const char* pszPattern, const char* pszSection,
                                                              ISource2ModMemory startAddress = ISource2ModMemory()) const = 0;

    /* =========================
    Symbol / VTable
    ========================= */

    /**
     * @brief Returns the address of a virtual table by mangled class name.
     *
     * @param pszName      Class name (undecorated unless decorated is true).
     * @param bDecorated Pass true when name is already a decorated symbol.
     */
    [[nodiscard]] virtual ISource2ModMemory GetVirtualTableByName(const char* pszName, bool bDecorated = false) const = 0;

    /**
     * @brief Returns the address of an exported symbol by name.
     */
    [[nodiscard]] virtual ISource2ModMemory GetFunctionByName(const char* pszName) const = 0;

    /* =========================
    Module inspection
    ========================= */

    /**
     * @brief Returns information about a named section.
     */
    [[nodiscard]] virtual SectionInfo GetSectionByName(const char* pszName) const = 0;

    /**
     * @brief Returns the OS-native module handle (HMODULE / void*).
     */
    [[nodiscard]] virtual void* GetModuleHandle() const = 0;

    /**
     * @brief Returns the base load address of the module.
     */
    [[nodiscard]] virtual ISource2ModMemory GetModuleBase() const = 0;

    /**
     * @brief Returns the absolute filesystem path of the module.
     *
     * The pointer is valid for the lifetime of this ISource2ModModule.
     */
    [[nodiscard]] virtual const char* GetModulePath() const = 0;

    /**
     * @brief Returns the filename component of the module path.
     *
     * The pointer is valid for the lifetime of this ISource2ModModule.
     */
    [[nodiscard]] virtual const char* GetModuleName() const = 0;

    /* =========================
    Secondary virtual tables
    ========================= */

    // Appended after everything above, so a plugin built against an older SDK
    // keeps its slots. A plugin calling these needs a core that has them.

    /**
     * @brief Returns the virtual table of the sub-object at an offset inside a class.
     *
     * A class with several bases has one table per base that is not at offset 0;
     * offset 0 is the primary table, the one GetVirtualTableByName returns. The
     * offset moves whenever the class is laid out anew -- prefer GetVirtualTableByBase.
     *
     * @param pszName      Class name (undecorated unless decorated is true).
     * @param iOffset    Offset of the sub-object in bytes.
     * @param bDecorated Pass true when name is already a decorated symbol.
     */
    [[nodiscard]] virtual ISource2ModMemory GetVirtualTableByOffset(const char* pszName, std::ptrdiff_t iOffset, bool bDecorated = false) const = 0;

    /**
     * @brief Returns the virtual table of a base class sub-object, located through the RTTI.
     *
     * For an interface that is not a class's first base, whose table
     * GetVirtualTableByName cannot reach. Non-virtual bases only.
     *
     * @param pszName      Class name (undecorated unless decorated is true).
     * @param pszBaseName  Base class name.
     * @param bDecorated Pass true when both names are already decorated symbols.
     */
    [[nodiscard]] virtual ISource2ModMemory GetVirtualTableByBase(const char* pszName, const char* pszBaseName, bool bDecorated = false) const = 0;

};

/**
 * @brief The Windows or the Linux one of two things -- a pattern, an offset,
 * a library name -- picked at compile time.
 *
 * @code
 * pServer->FindPattern(WIN_LINUX("48 89 7C 24 ? 55", "55 48 89 E5 41 57"));
 * @endcode
 *
 * Prefer a gamedata entry for anything the game moves: that is updated
 * without a rebuild. This is for a pattern a plugin keeps to itself.
 */
#ifndef WIN_LINUX
#ifdef _WIN32
#define WIN_LINUX(win, lin) win
#else
#define WIN_LINUX(win, lin) lin
#endif
#endif

#endif // _INCLUDE_ISOURCE2MOD_MODULE_H
