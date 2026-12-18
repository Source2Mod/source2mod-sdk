/**
 * Source2Mod SourcePawn API: entities and the schema classes.
 *
 * Every class of the SDK's schema (sdk/schema/classes) is a methodmap of
 * the same name deriving from the same base (sdk/schema/classes/<Class>.inc, generated).
 * Entity classes -- CEntityInstance and everything under it -- hold an
 * entity handle (C++ CEntityHandle: the index and a serial), not the index:
 * a value kept after its entity is removed stays bound to that entity, so
 * IsValid() turns false and every native on it fails with "no longer
 * exists" instead of reaching whatever reuses the index. Keep entities
 * across frames as they are; convert only where an index or a slot is the
 * point (CBaseEntity.FromIndex / GetEntityIndex, CCSPlayerController.FromSlot
 * / CBasePlayerController.GetPlayerSlot). A plain index is not an entity:
 * view_as<CBaseEntity>(5) is rejected. Every other class (services, the
 * scene node, the game rules) is a SchemaObject: a reference the core hands
 * out, good as long as what it belongs to exists.
 *
 * Fields are properties named like the C++ accessors (pawn.m_iHealth = 50;
 * a write to a networked field is sent to the clients). A field that cannot
 * be a property -- vectors, colors, strings -- is a method of its name that
 * fills a buffer, and Set_<name>() writes it. Handles read as the entity
 * they point at, NULL_ENTITY when empty.
 */

#if defined _source2mod_schema_included
 #endinput
#endif
#define _source2mod_schema_included

#include <source2mod/types>
#include <source2mod/events>
#include <source2mod/adt>
#include <source2mod/clients>

/**
 * The root of every entity class.
 */
methodmap CEntityInstance
{
	/**
	 * The entity index the handle carries, whether the entity still exists or
	 * not (C++ CEntityHandle::GetEntryIndex); -1 for NULL_ENTITY. For what
	 * really is per index (transmit bits, an index from a game event).
	 */
	public native int GetEntityIndex();

	/** Whether the entity still exists: false for NULL_ENTITY and after it was removed. */
	public native bool IsValid();

	/** The designer name ("weapon_ak47", "cs_player_controller"). */
	public native int GetClassname(char[] buffer, int maxlen);

	/** The entity's targetname, "" when it has none. */
	public native int GetName(char[] buffer, int maxlen);
}

/**
 * Generic access to a schema field, by class and field name -- what the
 * generated properties are made of, for the fields they do not cover.
 * `instance` is an entity or a SchemaObject.
 */
/**
 * Memory of a script's own, for what an engine call takes by pointer: a plain
 * struct, an out-parameter, a pointer array. Zeroed when made, freed on delete or
 * when the script goes, and whatever was reached through it (Source2ModMemory.Offset)
 * stops working then. Usable as the instance of every *At and as a Pointer argument;
 * *At offsets are checked against the size.
 *
 * Nothing can tell whether the engine kept the pointer past a call: keep the block
 * alive while it may, or Release it when the engine is the one that frees it.
 */
methodmap Source2ModMemoryBlock < Handle
{
	public native Source2ModMemoryBlock(int size, int align = 0);

	property int Size
	{
		public native get();
	}

	/** The block as an address. */
	property SchemaObject Address
	{
		public get() { return view_as<SchemaObject>(this); }
	}

	public native void Fill(int offset, int value, int bytes);
	public native void CopyFrom(int offset, SchemaObject src, int srcOffset, int bytes);
	public native void CopyTo(int offset, SchemaObject dst, int dstOffset, int bytes);

	/**
	 * Hands the memory to the engine: it is no longer freed here and this handle
	 * is gone. Refused for an aligned block.
	 * @return Its address
	 */
	public native SchemaObject Release();
}

methodmap Source2ModSchema
{
	/** Integer fields up to 32 bits; a 64-bit one throws (GetInt64 / SetInt64). */
	public static native int GetInt(any instance, const char[] className, const char[] field);
	public static native void SetInt(any instance, const char[] className, const char[] field, int value);
	/** A 64-bit integer field (uint64 SteamIDs, button masks, ...) as two cells, value[0] the low half. */
	public static native void GetInt64(any instance, const char[] className, const char[] field, int value[2]);
	public static native void SetInt64(any instance, const char[] className, const char[] field, const int value[2]);
	public static native float GetFloat(any instance, const char[] className, const char[] field);
	public static native void SetFloat(any instance, const char[] className, const char[] field, float value);
	public static native bool GetBool(any instance, const char[] className, const char[] field);
	public static native void SetBool(any instance, const char[] className, const char[] field, bool value);

	/** A CHandle field: the entity, NULL_ENTITY when empty or when its entity is gone. */
	public static native CEntityInstance GetHandle(any instance, const char[] className, const char[] field);
	public static native void SetHandle(any instance, const char[] className, const char[] field, CEntityInstance entity);

	/** A pointer to an entity: the entity, NULL_ENTITY when null. */
	public static native CEntityInstance GetEntityPointer(any instance, const char[] className, const char[] field);

	/** A pointer to, or an embedded, schema object: its SchemaObject, 0 when null. */
	public static native SchemaObject GetObject(any instance, const char[] className, const char[] field);

	public static native void GetVector(any instance, const char[] className, const char[] field, float vec[3]);
	public static native void SetVector(any instance, const char[] className, const char[] field, const float vec[3]);
	public static native void GetColor(any instance, const char[] className, const char[] field, int color[4]);
	public static native void SetColor(any instance, const char[] className, const char[] field, const int color[4]);

	/** char arrays, CUtlSymbolLarge, CUtlString, CGlobalSymbol, CGameSoundEventName; char arrays, CUtlString and CGlobalSymbol (the engine's symbol for the text) can be set; setting a CUtlString needs core v1.0.78 or newer. */
	public static native int GetString(any instance, const char[] className, const char[] field, char[] buffer, int maxlen);
	public static native void SetString(any instance, const char[] className, const char[] field, const char[] value);

	/**
	 * A field of floats in a row: Vector2D (2), RotationVector (3),
	 * Quaternion and Vector4D (4: x, y, z, w).
	 * @param count  Entries of values to fill or take
	 * @return       GetFloats: how many floats the field holds
	 */
	public static native int GetFloats(any instance, const char[] className, const char[] field, float[] values, int count);
	public static native void SetFloats(any instance, const char[] className, const char[] field, const float[] values, int count);

	/**
	 * The path of the resource a CStrongHandle field holds (a model, a
	 * material, a texture, a particle system), "" when it holds none. Read only.
	 * @return Bytes written
	 */
	public static native int GetResourceName(any instance, const char[] className, const char[] field, char[] buffer, int maxlen);

	/**
	 * Fixed array fields (SCHEMA_FIELD_POINTER in C++: ammo, match stats,
	 * ...), an element at a time. The index is checked against the array's
	 * size in the running game's schema; the setters tell the clients.
	 */
	/** Elements of a fixed array field, 0 when the field is not one. */
	public static native int GetArraySize(const char[] className, const char[] field);
	/** An element of an integer, enum or bool array. */
	public static native int GetArrayInt(any instance, const char[] className, const char[] field, int index);
	public static native void SetArrayInt(any instance, const char[] className, const char[] field, int index, int value);
	/** An element of a 64-bit integer array, as two cells. */
	public static native void GetArrayInt64(any instance, const char[] className, const char[] field, int index, int value[2]);
	public static native void SetArrayInt64(any instance, const char[] className, const char[] field, int index, const int value[2]);
	public static native float GetArrayFloat(any instance, const char[] className, const char[] field, int index);
	public static native void SetArrayFloat(any instance, const char[] className, const char[] field, int index, float value);
	public static native void GetArrayVector(any instance, const char[] className, const char[] field, int index, float vec[3]);
	public static native void SetArrayVector(any instance, const char[] className, const char[] field, int index, const float vec[3]);
	/** An element of a CHandle array: the entity, NULL_ENTITY when empty or gone. */
	public static native CEntityInstance GetArrayHandle(any instance, const char[] className, const char[] field, int index);
	public static native void SetArrayHandle(any instance, const char[] className, const char[] field, int index, CEntityInstance entity);
	/** An element of a CUtlSymbolLarge / CUtlString array. */
	public static native int GetArrayString(any instance, const char[] className, const char[] field, int index, char[] buffer, int maxlen);

	/** The field's offset in its class, -1 when the running game has no such field. */
	public static native int GetOffset(const char[] className, const char[] field);

	/**
	 * Reflection over the running game's server schema.
	 *
	 * GetClassFields: the names of a class's fields, its own first and then
	 * (includeBases) its bases', in the schema's order; null when the game
	 * has no such class. Close the list.
	 */
	public static native ArrayList GetClassFields(const char[] className, bool includeBases = false);

	/** The field's schema type ("int32", "CHandle< CBaseEntity >", "Vector"). @return Bytes written, 0 for no such field */
	public static native int GetFieldTypeName(const char[] className, const char[] field, char[] buffer, int maxlen);

	/** The class it derives from. @return False at the root or for no such class */
	public static native bool GetBaseClassName(const char[] className, char[] buffer, int maxlen);

	/**
	 * Every server class deriving from baseClass ("" = every class), sorted
	 * by name; direct = only the classes whose base it is. Close the list.
	 */
	public static native ArrayList GetSubclassNames(const char[] baseClass = "", bool direct = false);

	/**
	 * Tells the clients a networked field changed (NetworkStateChanged) -- for
	 * a field written behind the setters' back: raw memory, an array element,
	 * a game function. The setters above do it themselves.
	 */
	public static native void StateChanged(any instance, const char[] className, const char[] field);

	/**
	 * Raw memory `offset` bytes into an entity or SchemaObject (C++
	 * ISource2ModMemory's GetValue / Offset / Deref): for members the schema
	 * does not describe. Nothing is checked -- a wrong offset reads or writes
	 * the wrong thing.
	 */
	public static native int GetIntAt(any instance, int offset, int size = 4, bool isSigned = true);
	public static native void SetIntAt(any instance, int offset, int value, int size = 4);
	/** 64 bits as two cells, value[0] the low half. */
	public static native void GetInt64At(any instance, int offset, int value[2]);
	public static native void SetInt64At(any instance, int offset, const int value[2]);
	public static native float GetFloatAt(any instance, int offset);
	public static native void SetFloatAt(any instance, int offset, float value);
	public static native void GetVectorAt(any instance, int offset, float vec[3]);
	public static native void SetVectorAt(any instance, int offset, const float vec[3]);
	/** A CHandle at the offset, as the entity; NULL_ENTITY when empty or when its entity is gone. */
	public static native CEntityInstance GetEntityAt(any instance, int offset);
	public static native void SetEntityAt(any instance, int offset, CEntityInstance entity);
	/** The pointer stored at the offset (Deref), 0 when null. */
	public static native SchemaObject GetObjectAt(any instance, int offset);
	/** The object that starts at the offset (Offset). */
	public static native SchemaObject GetEmbeddedAt(any instance, int offset);
	/** A char* stored at the offset (CUtlSymbolLarge, CUtlString, const char*). */
	public static native int GetStringPointerAt(any instance, int offset, char[] buffer, int maxlen);

	/** Stores a pointer at the offset; null stores 0. */
	public static native void SetObjectAt(any instance, int offset, SchemaObject pointer);

	/** Chars stored at the offset itself, not a pointer to them. @return Bytes written */
	public static native int GetStringAt(any instance, int offset, char[] buffer, int maxlen);

	/** Writes chars at the offset, always terminated inside maxBytes. */
	public static native void SetStringAt(any instance, int offset, const char[] value, int maxBytes);

	/** A CUtlVector field (networked ones too): how many elements. */
	public static native int GetUtlVectorCount(any instance, const char[] className, const char[] field);

	/**
	 * Element `index` of a CUtlVector field, `elementSize` bytes each, as a
	 * SchemaObject: view_as a schema class for a vector of objects, or read it
	 * with the *At natives (GetObjectAt(element, 0) for a vector of pointers,
	 * GetEntityAt(element, 0) for one of handles).
	 */
	public static native SchemaObject GetUtlVectorElement(any instance, const char[] className, const char[] field, int index, int elementSize);
}

#include <source2mod/sdk/schema>
