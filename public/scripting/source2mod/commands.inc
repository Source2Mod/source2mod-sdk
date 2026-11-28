/**
 * Source2Mod SourcePawn API: commands (ISource2ModCommands).
 *
 * Console commands of the plugin's own (also typed in chat after a trigger:
 * "!name" / "/name"), chat listeners (only in chat), and listeners on
 * commands somebody else owns.
 */

#if defined _source2mod_commands_included
 #endinput
#endif
#define _source2mod_commands_included

#include <source2mod/types>

enum Source2ModCommandSource
{
	CommandSource_Console = 0,      /**< A console -- the server's or the player's own */
	CommandSource_Chat,             /**< Chat with a public trigger ("!kick"); the message shows */
	CommandSource_SilentChat        /**< Chat with a silent trigger ("/kick"); the message is hidden */
};

/**
 * Who ran the command and how. Valid inside the handler it was given to.
 */
methodmap Source2ModCommandContext
{
	/** The caller's slot; invalid (-1) for the server console. */
	public native CPlayerSlot GetPlayerSlot();

	/** The engine's CommandTarget_t. */
	public native int GetCommandTarget();

	public native Source2ModCommandSource GetSource();

	public native bool IsFromChat();
}

/** Source2ModCommandArgs::kMaxArgs: arguments past this many are dropped. */
#define SOURCE2MOD_COMMAND_MAX_ARGS 64

/**
 * The command line. Arg(0) is the command itself. Valid inside the handler
 * it was given to.
 */
methodmap Source2ModCommandArgs
{
	public native int ArgC();

	/** @return Bytes written */
	public native int Arg(int index, char[] buffer, int maxlen);

	/** Everything after the command, as one string. */
	public native int ArgS(char[] buffer, int maxlen);

	/** The whole line, command included. */
	public native int GetCommandString(char[] buffer, int maxlen);
}

/**
 * A line of text split by the engine's own tokenizer (CCommand::Tokenize) --
 * exactly as the engine splits it before it looks the ConCommand up. It also
 * breaks on { } ( ) ' : so "say:hello" is the command say, which a split on
 * spaces would miss. Close it (delete) when done.
 *
 *   Source2ModCommandLine line = new Source2ModCommandLine(text);
 *   bool chat = line.IsCommand("say") || line.IsCommand("say_team");
 *   delete line;
 */
methodmap Source2ModCommandLine < Handle
{
	public native Source2ModCommandLine(const char[] text);

	/** Arguments, the command included; 0 for an empty line. */
	public native int ArgC();

	/** @return Bytes written; "" past the end */
	public native int Arg(int index, char[] buffer, int maxlen);

	/** Everything after the command, as one string. */
	public native int ArgS(char[] buffer, int maxlen);

	/** The whole line as tokenized. */
	public native int GetCommandString(char[] buffer, int maxlen);

	/** Arg(0) is `name`, case-insensitively -- how the engine matches a ConCommand ("SAY" runs say). */
	public native bool IsCommand(const char[] name);
}

/** A command of the plugin's own, or a chat listener. */
typedef Source2ModChatHandler = function void (Source2ModCommandContext context, Source2ModCommandArgs args, bool post);

/** A listener on someone else's command: Action_Supersede (pre) keeps it from running. */
typedef Source2ModCommandHandler = function Source2ModAction (Source2ModCommandContext context, Source2ModCommandArgs args, bool post);

methodmap Source2ModCommands
{
	/**
	 * Fires when the word is typed into chat after a chat trigger; no
	 * console command behind it.
	 *
	 * @param permission    Required permission, "" for none
	 * @return              The id UnregisterChatListener takes
	 */
	public static native int RegisterChatListener(const char[] name, Source2ModChatHandler handler, const char[] permission = "");

	public static native bool UnregisterChatListener(int id);

	/**
	 * A console command, also reachable from chat ("!name", "/name").
	 *
	 * "kick" also answers to sm_kick and s2m_kick on the console where those
	 * are free; "sm_kick" (or s2m_, source2mod_, sourcemod_) is that name on
	 * the console and !kick in chat -- for a name the engine already has.
	 *
	 * @param permission    Required permission, "" for none
	 * @return              The id UnregisterConCommand takes
	 */
	public static native int RegisterConCommand(const char[] name, Source2ModChatHandler handler, const char[] permission = "");

	public static native bool UnregisterConCommand(int id);

	/**
	 * Listens to a command that is not the plugin's: the game's, another
	 * plugin's. Pre may answer Action_Supersede, post only watches.
	 *
	 * @return The id UnhookConCommand takes
	 */
	public static native int HookConCommand(const char[] name, Source2ModCommandHandler handler, bool post);

	public static native bool UnhookConCommand(int id);

	/** Answers where the command came from: the caller's console or chat. Formatted. */
	public static native void ReplyToCommand(Source2ModCommandContext context, const char[] format, any ...);

	/** CServerSideClient.ExecuteClientCommand: runs a command on the client's own console, as if typed there. */
	public static native void ExecuteClientCommand(CPlayerSlot slot, const char[] command);

	/** CServerSideClient.ExecuteClientCommandFromServer: runs a server ConCommand on the client's behalf; nothing goes over the wire. */
	public static native void ExecuteClientCommandFromServer(CPlayerSlot slot, const char[] command);

	/**
	 * The names of every console command starting with prefix, in the engine's order.
	 * @param hidden Also FCVAR_HIDDEN and FCVAR_DEVELOPMENTONLY ones
	 * @return A new ArrayList of strings; close it
	 */
	public static native ArrayList ListNames(const char[] prefix = "", bool hidden = false);

	/**
	 * A console command of any plugin or the engine exists.
	 * @param hidden Also find FCVAR_DEFENSIVE ones
	 */
	public static native bool Exists(const char[] name, bool hidden = false);

	/**
	 * A console command's help text and FCVAR_* flags (two cells: flags[0] the low 32 bits).
	 * @return false when there is no such command
	 */
	public static native bool GetInfo(const char[] name, char[] help, int maxlen, int flags[2]);
}
