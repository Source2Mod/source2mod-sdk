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

#ifndef SCHEMA_H
#define SCHEMA_H
#ifdef _WIN32
#pragma once
#endif

/**

* @file schema.h
* @brief Schema system utilities for accessing and modifying entity fields.
*
* Provides:
* * Runtime field offset resolution (via SchemaSystem)
* * Safe access to entity properties
* * Automatic network state updates
* * Compile-time hashing for fast lookup
*
* @note This system is similar to Source2 schema/netvar access.
  */




#include <const.h>
#include <engine2/gameshareddefs.h>
#include <engine2/igameeventsystem.h>
#include <entity2/entityclass.h>
#include <entity2/entityidentity.h>
#include <entity2/entityinstance.h>
#include <networksystem/networkvar.h>
#include <entity2/entitysystem.h>
#include <gameentitysystem.h>
#include <igameevents.h>
#include <schemasystem.h>
#include <schemasystem/baseschema.h>
#include <schemalib/schemaclassinfo_data.h>
#include <tier0/globalsymbol.h>
#include <tier0/dbg.h>
#include <utlmap.h>

#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>

/*
 * The engine interfaces are reached directly: the s2sdk globals a plugin's
 * SOURCE2MOD_FILLGAMEVARS already fills (g_pEngineServer, g_pCVar,
 * g_pSource2Server, g_pNetworkMessages, g_pNetworkServerService,
 * g_pSchemaSystem), the s2sdk helper GameEntitySystem(), or the API itself
 * (g_pSource2ModAPI->GetGlobalVars() / GetSchemaSystem() / GetGameEventManager()
 * / GetGameEventSystem()). The old free-function accessors that used to live
 * here were just one-line wrappers over the API and only cluttered every
 * plugin's global namespace.
 */

/* =========================
Schema core types
========================= */

// engine2/gamesessionconfiguration.h has the message itself
class GameSessionConfiguration_t;


typedef void (*CEntityNameString)(void);


// The engine's pooled string (s2sdk tier0/globalsymbol.h): compared by pointer,
// so a value has to come from MakeGlobalSymbol(), not from a pool of our own.

// Referenced as a field type by locksound_t, CFuncMoveLinear, CFuncRotating and
// CMessage, but absent from the schema dump, so the generator never emits it and
// s2sdk does not declare it either -- those four classes did not compile at all.
//
// It is a pooled sound-event name, i.e. the same shape as the symbol type above,
// and SCHEMA_FIELD needs a complete type (it takes sizeof of the field), so a
// forward declaration will not do. Aliasing CGlobalSymbol keeps the size right
// at 8 bytes; if a caller ever needs to read one of these fields for real, verify
// the layout against the engine first.
using CGameSoundEventName = CGlobalSymbol;

static_assert(sizeof(CGlobalSymbol) == 8);

using RotationVector = void*;

/**

* @brief Represents schema offset information.
  */
struct SchemaKey
{
    /// Offset of the field
    int32 offset;

    /// True if field is networked
    bool networked;

    /// For an atomic collection field, the engine's own element accessor.
    ///
    /// Some networked collections are not laid out like a plain CUtlVector --
    /// CUtlVectorEmbeddedNetworkVar, for one -- so indexing them directly reads
    /// the wrong memory. The schema system publishes a manipulator per such
    /// field; going through it is the only correct way to reach an element.
    /// Null for every other field.
    SchemaCollectionManipulatorFn_t manipulator = nullptr;

    /// False when the field is not in the running game's schema (renamed,
    /// removed). Reads then come from zeroed scratch memory and writes go
    /// there, so the plugin keeps running with that one field doing nothing
    /// -- an error line says which, once.
    bool valid = true;
};

/* =========================
Strong handle wrapper
========================= */

/**

* @brief Lightweight wrapper for entity pointers.
  */
template <typename T>
class CStrongHandle
{
private:
    T* m_pValue;

public:
    T* Get() const { return m_pValue; }
    void Set(void* pPtr) { m_pValue = pPtr; }

    bool IsValid() const { return m_pValue != nullptr; }

    T* operator->() const { return m_pValue; }
    operator T*() const { return m_pValue; }
};

template <typename T>
class CStrongHandleCopyable
{
private:
    T* m_pValue;

public:
    T* Get() const { return m_pValue; }
    void Set(void* pPtr) { m_pValue = pPtr; }

    bool IsValid() const { return m_pValue != nullptr; }

    T* operator->() const { return m_pValue; }
    operator T*() const { return m_pValue; }
};

template <typename T>
class CWeakHandle
{
private:
    T* m_pValue;

public:
    T* Get() const { return m_pValue; }
    void Set(void* pPtr) { m_pValue = pPtr; }

    bool IsValid() const { return m_pValue != nullptr; }

    T* operator->() const { return m_pValue; }
    operator T*() const { return m_pValue; }
};

/* =========================
Network state helpers
========================= */

void EntityNetworkStateChanged(uintptr_t uEntity, uint uOffset);
void ChainNetworkStateChanged(uintptr_t uNetworkVarChainer, uint uOffset);
void NetworkVarStateChanged(uintptr_t uNetworkVar, uint32_t uOffset, uint32 uNetworkStateChangedOffset);

namespace schema
{
    /*
     * How a field change of a schema class reaches the network is read off the
     * running game's schema, once per class, so a class only has to be declared
     * (DECLARE_SCHEMA_CLASS) -- whether it is an entity, a component, an object
     * the engine embeds in a NetworkVar wrapper or a plain struct is not the
     * declaration's business:
     *
     *   chain    the class (or a base) has __m_pChainEntity: through its
     *            CNetworkVarChainer, to the entity it belongs to (components,
     *            CGameRules, the player services)
     *   entity   the class is CEntityInstance or derives from it: the entity's own
     *            NetworkStateChanged
     *   virtual  the class has virtual members: an object the engine embeds as
     *            NetworkVar_<field> (m_Collision, m_Glow, CEconItemView); the
     *            wrapper's StateChanged slot, found in the object's vtable, adds
     *            the field's offset and passes it to the owner
     *   plain    none of these (CNetworkViewOffsetVector in m_vecViewOffset): the
     *            owner's field as a whole, when the owner's accessor handed this
     *            object out on this thread
     */

    /// A class's way to the network, packed: bits 0-15 the chain offset, then
    /// the flags below. 0 while the schema is not there yet.
    using ClassNsc = uint32_t;
    inline constexpr ClassNsc CLASS_NSC_ENTITY = 1u << 16;
    inline constexpr ClassNsc CLASS_NSC_VIRTUAL = 1u << 17;
    inline constexpr ClassNsc CLASS_NSC_KNOWN = 1u << 18;

    ClassNsc GetClassNsc(const char* pszClassName, uint32_t uClassNameHash);

    /// Through the StateChanged slot of the NetworkVar wrapper `object` is
    /// embedded in; false when its vtable has no such slot.
    bool NetworkVarStateChanged(uintptr_t uObject, uint32_t uOffset);

    /// The object a field accessor handed out last on this thread, and where it
    /// sits: `pawn->m_vecViewOffset()` records the pawn, so the following
    /// `.m_vecZ = h` can tell it.
    struct InlineOwner
    {
        uintptr_t object = 0;
        uintptr_t owner = 0;
        ClassNsc ownerNsc = 0;
        uint32_t offset = 0;    // the field's offset in the owner
    };

    inline thread_local InlineOwner t_inlineOwner;

    /// Whether T is a class declared with DECLARE_SCHEMA_CLASS.
    template <typename T, typename = void>
    struct is_schema_class : std::false_type {};
    template <typename T>
    struct is_schema_class<T, std::void_t<decltype(&T::SchemaCreate)>> : std::true_type {};

    inline void RecordInlineOwner(uintptr_t uObject, uintptr_t uOwner, ClassNsc uOwnerNsc, uint32_t uOffset)
    {
        t_inlineOwner = { uObject, uOwner, uOwnerNsc, uOffset };
    }

    /// The class's ClassNsc, asked again until the schema has the class.
    inline ClassNsc CachedClassNsc(ClassNsc& uCache, const char* pszClassName, uint32_t uClassNameHash)
    {
        if (!(uCache & CLASS_NSC_KNOWN))
            uCache = GetClassNsc(pszClassName, uClassNameHash);
        return uCache;
    }

    /// The change of the field at `offset` in `object`, of a class whose way to
    /// the network is `nsc`.
    inline void FieldStateChanged(uintptr_t uObject, ClassNsc uNsc, uint32_t uOffset)
    {
        if (const int16_t chain = static_cast<int16_t>(uNsc & 0xFFFF))
        {
            ChainNetworkStateChanged(uObject + chain, uOffset);
            return;
        }
        if (uNsc & CLASS_NSC_ENTITY)
        {
            EntityNetworkStateChanged(uObject, uOffset);
            return;
        }
        if ((uNsc & CLASS_NSC_VIRTUAL) && NetworkVarStateChanged(uObject, uOffset))
            return;

        // A plain struct (or one in no wrapper): the owner's whole field.
        const InlineOwner o = t_inlineOwner;
        if (o.object != uObject || !o.owner || o.owner == uObject)
            return;
        if (const int16_t chain = static_cast<int16_t>(o.ownerNsc & 0xFFFF))
            ChainNetworkStateChanged(o.owner + chain, o.offset);
        else if (o.ownerNsc & CLASS_NSC_ENTITY)
            EntityNetworkStateChanged(o.owner, o.offset);
        else if (o.ownerNsc & CLASS_NSC_VIRTUAL)
            NetworkVarStateChanged(o.owner, o.offset);
    }
}

/* =========================
Schema API
========================= */

namespace schema
{
    /**
    * @brief Finds chain offset for a class.
    */
    int16_t FindChainOffset(const char* pszClassName, uint32_t uClassNameHash);

    int16_t FindChainOffset(const char* pszClassName);

    /**
     * @brief Gets schema offset for a field.
     */
    /// The fields whose value is known to get a server's GSLTs banned when set.
    bool IsGuidelineField(const char* pszMemberName);
    /// Whether setting this field is refused now; says so on the console.
    bool GuidelinesBlockWrite(const char* pszClassName, const char* pszMemberName);

    SchemaKey GetOffset(const char* pszClassName, uint32_t uClassKey,
                        const char* pszMemberName, uint32_t uMemberKey);

    /**
     * @brief Scratch memory a missing field reads from and writes to; zeroed,
     * one block for every such field in the plugin.
     */
    void* MissingFieldStorage(size_t uSize);

    template <typename T>
    T& MissingField()
    {
        return *static_cast<T*>(MissingFieldStorage(sizeof(T)));
    }

    /**
     * @brief Gets server offset (fallback).
     */
    int32_t GetServerOffset(const char* pszClassName, const char* pszPropName);

    /**
     * @brief Gets class size.
     */
    int32_t GetClassSize(const char* pszClassName);

    /**
     * @brief The class's schema class ops (allocate, construct, destruct, ...),
     * null when the class is not in the schema or has none.
     */
    SchemaGenClassOpsFn_t GetClassOps(const char* pszClassName);

    /**
     * @brief Marks field as changed (network update).
     */
    void SetStateChanged(CEntityInstance* pEntity, const char* pszClassName, const char* pszPropName);
}

/* =========================
Compile-time hashing
========================= */

/**

* @brief FNV-1a 32-bit hash (constexpr).
  */
inline constexpr uint32_t hash_32_fnv1a_const(const char* const pszStr,
                                              const uint32_t uValue = 0x811c9dc5) noexcept
{
    return (pszStr[0] == '\0')
               ? uValue
               : hash_32_fnv1a_const(&pszStr[1], (uValue ^ uint32_t(pszStr[0])) * 0x1000193);
}

/**

* @brief FNV-1a 64-bit hash (constexpr).
  */
inline constexpr uint64_t hash_64_fnv1a_const(const char* const pszStr,
                                              const uint64_t uValue = 0xcbf29ce484222325) noexcept
{
    return (pszStr[0] == '\0')
               ? uValue
               : hash_64_fnv1a_const(&pszStr[1], (uValue ^ uint64_t(pszStr[0])) * 0x100000001b3);
}

/* =========================
Schema API by type
========================= */

namespace schema
{
    /**
     * @brief The C++ name of T at compile time ("CChicken"); schema class names are the C++ ones.
     */
    template <typename T>
    constexpr std::string_view ClassName()
    {
#ifdef _MSC_VER
        // "... schema::ClassName<class CChicken>(void)"
        std::string_view name = __FUNCSIG__;
        name.remove_prefix(name.find("ClassName<") + sizeof("ClassName<") - 1);
        name = name.substr(0, name.rfind(">(void)"));
        for (std::string_view prefix : {"class ", "struct "})
        {
            if (name.substr(0, prefix.size()) == prefix)
                name.remove_prefix(prefix.size());
        }
#else
        // Clang: "... [T = CChicken]", GCC: "... [with T = CChicken; ...]"
        std::string_view name = __PRETTY_FUNCTION__;
        name.remove_prefix(name.find("T = ") + sizeof("T = ") - 1);
        name = name.substr(0, name.find_first_of(";]"));
#endif
        return name;
    }

    /**
     * @brief ClassName<T>() as a null-terminated string.
     */
    template <typename T>
    const char* ClassNameCStr()
    {
        static const std::string s_className(ClassName<T>());
        return s_className.c_str();
    }

    /*
     * Each function taking a class name also takes the class as a type or as a
     * pointer (its static type), e.g. schema::GetServerOffset<CChicken>("m_leader")
     * or schema::GetServerOffset(this, "m_leader"). Fields of base classes are
     * found too, so the pointer's type need not be the declaring class.
     */

    template <typename T>
    int16_t FindChainOffset() { return FindChainOffset(ClassNameCStr<T>()); }
    template <typename T>
    int16_t FindChainOffset(const T*) { return FindChainOffset<T>(); }

    template <typename T>
    SchemaKey GetOffset(const char* pszMemberName)
    {
        static const uint32_t s_classKey = hash_32_fnv1a_const(ClassNameCStr<T>());
        return GetOffset(ClassNameCStr<T>(), s_classKey, pszMemberName, hash_32_fnv1a_const(pszMemberName));
    }
    template <typename T>
    SchemaKey GetOffset(const T*, const char* pszMemberName) { return GetOffset<T>(pszMemberName); }

    template <typename T>
    int32_t GetServerOffset(const char* pszPropName) { return GetServerOffset(ClassNameCStr<T>(), pszPropName); }
    template <typename T>
    int32_t GetServerOffset(const T*, const char* pszPropName) { return GetServerOffset<T>(pszPropName); }

    template <typename T>
    int32_t GetClassSize() { return GetClassSize(ClassNameCStr<T>()); }
    template <typename T>
    int32_t GetClassSize(const T*) { return GetClassSize<T>(); }

    /**
     * @brief SetStateChanged(entity, "m_iHealth"), the class taken from the entity's type.
     */
    template <typename T>
    void SetStateChanged(T* pEntity, const char* pszPropName)
    {
        static_assert(std::is_base_of_v<CEntityInstance, T>, "SetStateChanged needs an entity");
        SetStateChanged(pEntity, ClassNameCStr<T>(), pszPropName);
    }
}

/* =========================
Writable trait
========================= */

/**

* @brief Determines if schema field can be written directly.
  */
template <typename T>
inline constexpr bool schema_writable_v =
    std::is_pointer_v<T> ||
    std::is_trivially_copyable_v<T> ||
    std::is_same_v<T, Vector> ||
    std::is_same_v<T, QAngle> ||
    std::is_same_v<T, Color>;

/**

* @brief What a field's operator-> returns: a pointer for an embedded schema
* * class, so `pawn->m_Glow->m_bGlowing = true` reaches the inner field's
* * setter; the reference otherwise, so handles and pointers keep chaining
* * (`pawn->m_hController->...`, `pawn->m_pWeaponServices->...`).
  */
template <typename T>
using schema_arrow_t = std::conditional_t<schema::is_schema_class<std::remove_cv_t<T>>::value,
                                          std::add_pointer_t<T>, std::add_lvalue_reference_t<T>>;

/**

* @brief Puts a parameter in a non-deduced context.
* * The field setters are templates only so enable_if can pick an overload; T
* * must stay the field's own type. Deduced from the argument, `m_nByte = 1`
* * made T an int and wrote four bytes over a one-byte field.
  */
template <typename T>
struct schema_identity { using type = T; };
template <typename T>
using schema_identity_t = typename schema_identity<T>::type;

/**

* @brief Types the read-modify-write operators (++, +=, ...) are generated for.
  */
template <typename T>
inline constexpr bool schema_arithmetic_v = std::is_arithmetic_v<T> && !std::is_same_v<T, bool>;

/**

* @brief Types the bitwise operators (|=, &=, ...) are generated for.
  */
template <typename T>
inline constexpr bool schema_bitwise_v = (std::is_integral_v<T> && !std::is_same_v<T, bool>) || std::is_enum_v<T>;

/**

* @brief The integer type a bitwise operator computes in: the underlying type of an enum, otherwise T.
  */
template <typename T, bool = std::is_enum_v<T>>
struct schema_bits { using type = T; };
template <typename T>
struct schema_bits<T, true> { using type = std::underlying_type_t<T>; };
template <typename T>
using schema_bits_t = typename schema_bits<T>::type;

/* =========================
Schema field macros
========================= */

#define SCHEMA_FIELD_OFFSET(type, varName, extra_offset)                                                                             \
	class varName##_prop                                                                                                             \
	{                                                                                                                                \
	public:                                                                                                                          \
		/*The deleted copy ctor below is user-declared, which suppresses the*/                                                       \
		/*implicit default one -- without this a schema class that has a real*/                                                      \
		/*constructor cannot initialise its own fields.*/                                                                            \
		varName##_prop() = default;                                                                                                  \
		std::add_lvalue_reference_t<type> Get()                                                                                      \
		{                                                                                                                            \
			static const auto m_key = schema::GetOffset(m_className, m_classNameHash, #varName, m_varNameHash);                      \
			if (!m_key.valid) return schema::MissingField<type>();                                                                   \
			static const auto m_offset = offsetof(ThisClass, varName);                                                               \
                                                                                                                                     \
			uintptr_t pThisClass = ((uintptr_t)this - m_offset);                                                                     \
                                                                                                                                     \
			if constexpr (schema::is_schema_class<std::remove_cv_t<type>>::value)                                                    \
			{                                                                                                                        \
				static schema::ClassNsc m_nsc = 0;                                                                                   \
				schema::RecordInlineOwner(pThisClass + m_key.offset + extra_offset, pThisClass,                                      \
				                          schema::CachedClassNsc(m_nsc, m_className, m_classNameHash), m_key.offset + extra_offset); \
			}                                                                                                                        \
			return *reinterpret_cast<std::add_pointer_t<type>>(pThisClass + m_key.offset + extra_offset);                            \
		}                                                                                                                            \
		/*Const overload, so a const method of the owning class can read the*/                                                       \
		/*field. Reading only needs the wrapper's address, which const does*/                                                        \
		/*not get in the way of.*/                                                                                                   \
		std::add_lvalue_reference_t<const type> Get() const                                                                          \
		{                                                                                                                            \
			static const auto m_key = schema::GetOffset(m_className, m_classNameHash, #varName, m_varNameHash);                      \
			if (!m_key.valid) return schema::MissingField<const type>();                                                             \
			static const auto m_offset = offsetof(ThisClass, varName);                                                               \
                                                                                                                                     \
			uintptr_t pThisClass = ((uintptr_t)this - m_offset);                                                                     \
                                                                                                                                     \
			return *reinterpret_cast<std::add_pointer_t<const type>>(pThisClass + m_key.offset + extra_offset);                      \
		}                                                                                                                            \
		template <typename T = type>                                                                                                 \
		std::enable_if_t<std::is_pointer_v<T>, void>                                                                                 \
		Set(schema_identity_t<T> val)                                                                                                \
		{                                                                                                                            \
			static const bool m_guarded = schema::IsGuidelineField(#varName);                                                        \
			if (m_guarded && schema::GuidelinesBlockWrite(m_className, #varName)) return;                                            \
			static const auto m_key = schema::GetOffset(m_className, m_classNameHash, #varName, m_varNameHash);                      \
			if (!m_key.valid) return;                                                                                                \
			static const auto m_offset = offsetof(ThisClass, varName);                                                               \
                                                                                                                                     \
			uintptr_t pThisClass = ((uintptr_t)this - m_offset);                                                                     \
                                                                                                                                     \
			NetworkStateChanged();                                                                                                   \
			*reinterpret_cast<T*>(pThisClass + m_key.offset + extra_offset) = val;                                                   \
		}                                                                                                                            \
		template <typename T = type>                                                                                                 \
		std::enable_if_t<!std::is_pointer_v<T> && std::is_trivially_copyable_v<T>, void>                                             \
		Set(schema_identity_t<T> val)                                                                                                \
	    {                                                                                                                            \
			static const bool m_guarded = schema::IsGuidelineField(#varName);                                                        \
			if (m_guarded && schema::GuidelinesBlockWrite(m_className, #varName)) return;                                            \
    		static const auto m_key = schema::GetOffset(m_className, m_classNameHash, #varName, m_varNameHash);                      \
    		if (!m_key.valid) return;                                                                                                \
			static const auto m_offset = offsetof(ThisClass, varName);                                                               \
                                                                                                                                     \
			uintptr_t pThisClass = ((uintptr_t)this - m_offset);                                                                     \
                                                                                                                                     \
			NetworkStateChanged();                                                                                                   \
			*reinterpret_cast<T*>(pThisClass + m_key.offset + extra_offset) = val;                                                   \
		}                                                                                                                            \
		template <typename T = type>                                                                                                 \
		std::enable_if_t<!std::is_pointer_v<T> && !std::is_trivially_copyable_v<T>, void>                                            \
		Set(const schema_identity_t<T>& val)                                                                                         \
		{                                                                                                                            \
			static const bool m_guarded = schema::IsGuidelineField(#varName);                                                        \
			if (m_guarded && schema::GuidelinesBlockWrite(m_className, #varName)) return;                                            \
			static const auto m_key = schema::GetOffset(m_className, m_classNameHash, #varName, m_varNameHash);                      \
			if (!m_key.valid) return;                                                                                                \
			static const auto m_offset = offsetof(ThisClass, varName);                                                               \
                                                                                                                                     \
			uintptr_t pThisClass = ((uintptr_t)this - m_offset);                                                                     \
                                                                                                                                     \
			NetworkStateChanged();                                                                                                   \
			memcpy(                                                                                                                  \
			reinterpret_cast<void*>(pThisClass + m_key.offset + extra_offset),                                                       \
			&val,                                                                                                                    \
			sizeof(type)                                                                                                             \
			);                                                                                                                       \
		}                                                                                                                            \
		void NetworkStateChanged()                                                                                                   \
		{                                                                                                                            \
			static const auto m_key = schema::GetOffset(m_className, m_classNameHash, #varName, m_varNameHash);                      \
			if (!m_key.valid) return;                                                                                                \
			if (!m_key.networked) return;                                                                                            \
			static const auto m_offset = offsetof(ThisClass, varName);                                                               \
                                                                                                                                     \
			uintptr_t pThisClass = ((uintptr_t)this - m_offset);                                                                     \
                                                                                                                                     \
			static schema::ClassNsc m_nsc = 0;                                                                                       \
			schema::FieldStateChanged(pThisClass, schema::CachedClassNsc(m_nsc, m_className, m_classNameHash),                       \
			                          m_key.offset + extra_offset);                                                                  \
		}                                                                                                                            \
				/*The engine's element accessor for this field, when it has one. See*/                                               \
		/*SchemaKey::manipulator -- needed for collections whose layout is not*/                                                     \
		/*a plain CUtlVector.*/                                                                                                      \
		SchemaCollectionManipulatorFn_t GetManipulator()                                                                             \
		{                                                                                                                            \
			static const auto m_key = schema::GetOffset(m_className, m_classNameHash, #varName, m_varNameHash);                      \
			return m_key.manipulator;                                                                                                \
		}                                                                                                                            \
		operator std::add_lvalue_reference_t<type>()                                                                                 \
		{                                                                                                                            \
			return Get();                                                                                                            \
		}                                                                                                                            \
		std::add_lvalue_reference_t<type> operator()()                                                                               \
		{                                                                                                                            \
			return Get();                                                                                                            \
		}                                                                                                                            \
		template <typename T = type>                                                                                                 \
		schema_arrow_t<T> operator->()                                                                                               \
		{                                                                                                                            \
			if constexpr (std::is_pointer_v<schema_arrow_t<T>>) return &Get();                                                       \
			else return Get();                                                                                                       \
		}                                                                                                                            \
		operator std::add_lvalue_reference_t<const type>() const                                                                     \
		{                                                                                                                            \
			return Get();                                                                                                            \
		}                                                                                                                            \
		std::add_lvalue_reference_t<const type> operator()() const                                                                   \
		{                                                                                                                            \
			return Get();                                                                                                            \
		}                                                                                                                            \
		template <typename T = type>                                                                                                 \
		schema_arrow_t<const T> operator->() const                                                                                   \
		{                                                                                                                            \
			if constexpr (std::is_pointer_v<schema_arrow_t<const T>>) return &Get();                                                 \
			else return Get();                                                                                                       \
		}                                                                                                                            \
		template <typename T = type>                                                                                                 \
		std::enable_if_t<schema_writable_v<T>, void>                                                                                 \
		operator()(schema_identity_t<T> val)                                                                                         \
		{                                                                                                                            \
			Set(val);                                                                                                                \
		}                                                                                                                            \
		template <typename T = type>                                                                                                 \
		std::enable_if_t<schema_writable_v<T>, varName##_prop&>                                                                      \
		operator=(schema_identity_t<T> val)                                                                                          \
		{                                                                                                                            \
			Set(val);                                                                                                                \
			return *this;                                                                                                            \
		}                                                                                                                            \
		/*Read-modify-write operators. Without them `m_x++` and `m_x |= F` still*/                                                   \
		/*compile -- through the implicit conversion to type& above -- but they*/                                                    \
		/*write past Set(), so NetworkStateChanged() never runs. These go*/                                                          \
		/*through Set(). `m_x()++` stays the raw, unannounced write.*/                                                               \
		template <typename T = type>                                                                                                 \
		std::enable_if_t<schema_arithmetic_v<T>, varName##_prop&>                                                                    \
		operator++()                                                                                                                 \
		{                                                                                                                            \
			Set(static_cast<T>(static_cast<T>(Get()) + 1));                                                                          \
			return *this;                                                                                                            \
		}                                                                                                                            \
		template <typename T = type>                                                                                                 \
		std::enable_if_t<schema_arithmetic_v<T>, T>                                                                                  \
		operator++(int)                                                                                                              \
		{                                                                                                                            \
			T old = Get();                                                                                                           \
			Set(static_cast<T>(old + 1));                                                                                            \
			return old;                                                                                                              \
		}                                                                                                                            \
		template <typename T = type>                                                                                                 \
		std::enable_if_t<schema_arithmetic_v<T>, varName##_prop&>                                                                    \
		operator--()                                                                                                                 \
		{                                                                                                                            \
			Set(static_cast<T>(static_cast<T>(Get()) - 1));                                                                          \
			return *this;                                                                                                            \
		}                                                                                                                            \
		template <typename T = type>                                                                                                 \
		std::enable_if_t<schema_arithmetic_v<T>, T>                                                                                  \
		operator--(int)                                                                                                              \
		{                                                                                                                            \
			T old = Get();                                                                                                           \
			Set(static_cast<T>(old - 1));                                                                                            \
			return old;                                                                                                              \
		}                                                                                                                            \
		template <typename U, typename T = type>                                                                                     \
		std::enable_if_t<schema_arithmetic_v<T>, varName##_prop&>                                                                    \
		operator+=(U val)                                                                                                            \
		{                                                                                                                            \
			Set(static_cast<T>(Get() + val));                                                                                        \
			return *this;                                                                                                            \
		}                                                                                                                            \
		template <typename U, typename T = type>                                                                                     \
		std::enable_if_t<schema_arithmetic_v<T>, varName##_prop&>                                                                    \
		operator-=(U val)                                                                                                            \
		{                                                                                                                            \
			Set(static_cast<T>(Get() - val));                                                                                        \
			return *this;                                                                                                            \
		}                                                                                                                            \
		template <typename U, typename T = type>                                                                                     \
		std::enable_if_t<schema_arithmetic_v<T>, varName##_prop&>                                                                    \
		operator*=(U val)                                                                                                            \
		{                                                                                                                            \
			Set(static_cast<T>(Get() * val));                                                                                        \
			return *this;                                                                                                            \
		}                                                                                                                            \
		template <typename U, typename T = type>                                                                                     \
		std::enable_if_t<schema_arithmetic_v<T>, varName##_prop&>                                                                    \
		operator/=(U val)                                                                                                            \
		{                                                                                                                            \
			Set(static_cast<T>(Get() / val));                                                                                        \
			return *this;                                                                                                            \
		}                                                                                                                            \
		/*Bitwise ones also cover enum fields: computed in the underlying type,*/                                                    \
		/*so a scoped enum of flags needs no operators of its own.*/                                                                 \
		template <typename U, typename T = type>                                                                                     \
		std::enable_if_t<schema_bitwise_v<T>, varName##_prop&>                                                                       \
		operator|=(U val)                                                                                                            \
		{                                                                                                                            \
			Set(static_cast<T>(static_cast<schema_bits_t<T>>(Get()) | static_cast<schema_bits_t<T>>(val)));                          \
			return *this;                                                                                                            \
		}                                                                                                                            \
		template <typename U, typename T = type>                                                                                     \
		std::enable_if_t<schema_bitwise_v<T>, varName##_prop&>                                                                       \
		operator&=(U val)                                                                                                            \
		{                                                                                                                            \
			Set(static_cast<T>(static_cast<schema_bits_t<T>>(Get()) & static_cast<schema_bits_t<T>>(val)));                          \
			return *this;                                                                                                            \
		}                                                                                                                            \
		template <typename U, typename T = type>                                                                                     \
		std::enable_if_t<schema_bitwise_v<T>, varName##_prop&>                                                                       \
		operator^=(U val)                                                                                                            \
		{                                                                                                                            \
			Set(static_cast<T>(static_cast<schema_bits_t<T>>(Get()) ^ static_cast<schema_bits_t<T>>(val)));                          \
			return *this;                                                                                                            \
		}                                                                                                                            \
	private:                                                                                                                         \
		/*Prevent accidentally copying this wrapper class instead of the underlying field*/                                          \
		varName##_prop(const varName##_prop&) = delete;                                                                              \
		static constexpr auto m_varNameHash = hash_32_fnv1a_const(#varName);                                                         \
	} varName{};

#define SCHEMA_FIELD_POINTER_OFFSET(type, varName, extra_offset)                                                                     \
	class varName##_prop                                                                                                             \
	{                                                                                                                                \
	public:                                                                                                                          \
		/*The deleted copy ctor below is user-declared, which suppresses the*/                                                       \
		/*implicit default one -- without this a schema class that has a real*/                                                      \
		/*constructor cannot initialise its own fields.*/                                                                            \
		varName##_prop() = default;                                                                                                  \
		type* Get()                                                                                                                  \
		{                                                                                                                            \
			static const auto m_key = schema::GetOffset(m_className, m_classNameHash, #varName, m_varNameHash);                      \
			if (!m_key.valid) return &schema::MissingField<type>();                                                                  \
			static const auto m_offset = offsetof(ThisClass, varName);                                                               \
                                                                                                                                     \
			uintptr_t pThisClass = ((uintptr_t)this - m_offset);                                                                     \
                                                                                                                                     \
			if constexpr (schema::is_schema_class<std::remove_cv_t<type>>::value)                                                    \
			{                                                                                                                        \
				static schema::ClassNsc m_nsc = 0;                                                                                   \
				schema::RecordInlineOwner(pThisClass + m_key.offset + extra_offset, pThisClass,                                      \
				                          schema::CachedClassNsc(m_nsc, m_className, m_classNameHash), m_key.offset + extra_offset); \
			}                                                                                                                        \
			return reinterpret_cast<std::add_pointer_t<type>>(pThisClass + m_key.offset + extra_offset);                             \
		}                                                                                                                            \
		/*Const overload, so a const method of the owning class can read the*/                                                       \
		/*field. Reading only needs the wrapper's address, which const does*/                                                        \
		/*not get in the way of.*/                                                                                                   \
		const type* Get() const                                                                                                      \
		{                                                                                                                            \
			static const auto m_key = schema::GetOffset(m_className, m_classNameHash, #varName, m_varNameHash);                      \
			if (!m_key.valid) return &schema::MissingField<const type>();                                                            \
			static const auto m_offset = offsetof(ThisClass, varName);                                                               \
                                                                                                                                     \
			uintptr_t pThisClass = ((uintptr_t)this - m_offset);                                                                     \
                                                                                                                                     \
			return reinterpret_cast<std::add_pointer_t<const type>>(pThisClass + m_key.offset + extra_offset);                       \
		}                                                                                                                            \
		void NetworkStateChanged() /*Call this after editing the field*/                                                             \
		{                                                                                                                            \
			static const auto m_key = schema::GetOffset(m_className, m_classNameHash, #varName, m_varNameHash);                      \
			if (!m_key.valid) return;                                                                                                \
			if (!m_key.networked) return;                                                                                            \
			static const auto m_offset = offsetof(ThisClass, varName);                                                               \
                                                                                                                                     \
			uintptr_t pThisClass = ((uintptr_t)this - m_offset);                                                                     \
                                                                                                                                     \
			static schema::ClassNsc m_nsc = 0;                                                                                       \
			schema::FieldStateChanged(pThisClass, schema::CachedClassNsc(m_nsc, m_className, m_classNameHash),                       \
			                          m_key.offset + extra_offset);                                                                  \
		}                                                                                                                            \
		operator type*()                                                                                                             \
		{                                                                                                                            \
			return Get();                                                                                                            \
		}                                                                                                                            \
		type* operator()()                                                                                                           \
		{                                                                                                                            \
			return Get();                                                                                                            \
		}                                                                                                                            \
		type* operator->()                                                                                                           \
		{                                                                                                                            \
			return Get();                                                                                                            \
		}                                                                                                                            \
		operator const type*() const                                                                                                 \
		{                                                                                                                            \
			return Get();                                                                                                            \
		}                                                                                                                            \
		const type* operator()() const                                                                                               \
		{                                                                                                                            \
			return Get();                                                                                                            \
		}                                                                                                                            \
		const type* operator->() const                                                                                               \
		{                                                                                                                            \
			return Get();                                                                                                            \
		}                                                                                                                            \
	private:                                                                                                                         \
		/*Prevent accidentally copying this wrapper class instead of the underlying field*/                                          \
		varName##_prop(const varName##_prop&) = delete;                                                                              \
		static constexpr auto m_varNameHash = hash_32_fnv1a_const(#varName);                                                         \
	} varName{};

/**

* @brief Declares schema field (auto offset + network update).
*
* @note This macro generates a wrapper class that:
* * Resolves offset via schema
* * Provides Get/Set
* * Automatically updates network state
* * Use this when you want the member's value itself
    */
#define SCHEMA_FIELD(type, varName) \
	SCHEMA_FIELD_OFFSET(type, varName, 0)

/**

* @brief Declares pointer schema field.
* * Use this when you want a pointer to a member
  */
#define SCHEMA_FIELD_POINTER(type, varName) \
	SCHEMA_FIELD_POINTER_OFFSET(type, varName, 0)

#define SCHEMA_FIELD_OLD(type, className, propName)                                                    \
    std::add_lvalue_reference_t<type> propName()                                                       \
    {                                                                                                  \
        static const int32_t offset = [] {                                                             \
            const int32_t nOffset = schema::GetServerOffset(#className, #propName);                    \
            if (nOffset == -1)                                                                         \
                Warning("SCHEMA_FIELD_OLD:'" #className "::" #propName "' was not found!\n");          \
            return nOffset;                                                                            \
        }();                                                                                           \
        return *reinterpret_cast<std::add_pointer_t<type>>(reinterpret_cast<intptr_t>(this) + offset); \
    }

/* =========================
Schema class macros
========================= */

/**

* @brief Declares a schema class: any class in the game's schema, entity or not.
* * How its fields' changes reach the network (the entity, a component's chain,
* * the NetworkVar wrapper of an embedded object, or the owner of a plain struct)
* * is read off the schema at runtime -- see schema::GetClassNsc().
  */
/*
 * SchemaCreate() / SchemaConstruct() / SchemaDestruct() / SchemaFree() go
 * through the class's own schema class ops (SchemaClassInfoData_t::
 * m_pClassOpsFn) -- the game's constructor and destructor, no signature
 * needed. SchemaCreate() returns null and the others do nothing when the
 * running game has no ops for the class.
 */
#define DECLARE_SCHEMA_CLASS_BASE(ClassName, ...)                                                              \
	private:                                                                                                   \
		typedef ClassName ThisClass;                                                                           \
		static constexpr const char* m_className = #ClassName;                                                 \
		static constexpr uint32_t m_classNameHash = hash_32_fnv1a_const(#ClassName);                           \
		static void* SchemaClassOps(SchemaClassManipulatorAction_t eAction, void* pObject)                     \
		{                                                                                                      \
			static const SchemaGenClassOpsFn_t s_fn = schema::GetClassOps(m_className);                        \
			return s_fn ? s_fn(eAction, pObject) : nullptr;                                                    \
		}                                                                                                      \
	public:                                                                                                    \
		/*Allocated on the game's heap and constructed; SchemaFree() releases it.*/                            \
		static ThisClass* SchemaCreate()                                                                       \
		{                                                                                                      \
			return static_cast<ThisClass*>(SchemaClassOps(SCHEMA_CLASS_MANIPULATOR_ACTION_ALLOCATE, nullptr)); \
		}                                                                                                      \
		void SchemaFree() { SchemaClassOps(SCHEMA_CLASS_MANIPULATOR_ACTION_DEALLOCATE, this); }                \
		/*The game's default constructor / destructor on this object's memory.*/                               \
		void SchemaConstruct() { SchemaClassOps(SCHEMA_CLASS_MANIPULATOR_ACTION_CONSTRUCT_IN_PLACE, this); }   \
		void SchemaDestruct() { SchemaClassOps(SCHEMA_CLASS_MANIPULATOR_ACTION_DESCTRUCT_IN_PLACE, this); }    \
	public:
#define DECLARE_SCHEMA_CLASS(className) DECLARE_SCHEMA_CLASS_BASE(className)

/// Deprecated, use DECLARE_SCHEMA_CLASS: entity and embedded classes are told
/// apart at runtime now, so both declare the same.
#define DECLARE_SCHEMA_CLASS_INLINE(className) DECLARE_SCHEMA_CLASS_BASE(className)

#endif // SCHEMA_H
