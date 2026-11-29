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

* @file ISource2ModScheduler.h
* @brief Interface for scheduling tasks and managing timers.
*
* Provides functionality for:
* * Scheduling callbacks for next frame
* * Creating repeating or delayed timers
* * Managing timer lifecycle
    */

#ifndef _INCLUDE_ISOURCE2MOD_SCHEDULER_H
#define _INCLUDE_ISOURCE2MOD_SCHEDULER_H

#pragma once
#include "ISource2ModPlugin.h"

#include <engine2/isource2server.h>
#include <engine2/ivengineserver2.h>

/* =========================
Callback types
========================= */

/// Callback executed by timers
/// A timer's or a next-frame task's callback: a function, an object and a
/// method, or a lambda (Source2ModCallback) -- whose it is, the core reads off it.
using TimerCallback = Source2ModCallback<void()>;

/* =========================
Timer flags
========================= */

/**

* @brief Timer behavior flags.
  */
enum TimerFlags
{
    /// Repeats timer indefinitely
    TIMER_FLAG_REPEAT = 1 << 0,

    /// Automatically stops timer on map change
    TIMER_FLAG_NO_MAPCHANGE = 1 << 1,
};

/* =========================
Timer object
========================= */

/**

* @brief Represents a scheduled timer.
*
* Contains execution data and state for scheduled callbacks.
  */
class Timer
{
public:
    /**

    * @brief Constructs a timer.
      */
    Timer(PluginId iOwner, float flInterval, double flExecTime, TimerCallback callback, int iFlags)
        : Owner(iOwner), Interval(flInterval), ExecTime(flExecTime), Callback(std::move(callback)), Flags(iFlags)
    {
    }

    ~Timer() = default;

    /// Plugin that created the timer, 0 for Source2Mod itself. The callback
    /// holds code inside that plugin's library, so the scheduler has to drop
    /// the timer before the library is closed -- destroying the std::function
    /// afterwards calls into unmapped memory.
    PluginId Owner;

    /// Interval between executions (seconds)
    float Interval;

    /// Next execution time (engine time)
    double ExecTime;

    /// Callback function
    TimerCallback Callback;

    /// Timer flags (TimerFlags)
    int Flags;

    /// True while callback is executing
    bool InExec = false;

    /// Marks timer for deletion
    bool KillMe = false;
};

/* =========================
Core Source2Mod Scheduler
========================= */

/**

* @brief Interface for scheduling tasks and timers.
  */
#define SOURCE2MOD_SCHEDULER_INTERFACE "ISource2ModScheduler002"

class ISource2ModScheduler
{
public:
    virtual ~ISource2ModScheduler() = default;

    /**

    * @brief Executes a task on the next frame.
    *
    * @param task Callback function; the plugin whose code it is owns it
    *
    * @note Runs once on the next game frame
    * @note Dropped if the owning plugin unloads before the frame arrives
      */
    virtual void NextFrame(TimerCallback task) = 0;

    /**

    * @brief Adds a timer.
    *
    * @param flInterval Time in seconds between executions
    * @param callback Function to execute
    * @param iFlags Timer behavior flags
    *
    * @return Pointer to created Timer
    *
    * @note Killed automatically when the owning plugin unloads
      */
    virtual Timer* AddTimer(float flInterval, TimerCallback callback, int iFlags = 0) = 0;

    /**

    * @brief Removes a timer.
    *
    * @param pTimer Timer instance
      */
    virtual void KillTimer(Timer* pTimer) = 0;
};

#define NEXT_FRAME(task)                g_pSource2ModScheduler->NextFrame(task)
#define ADD_TIMER(interval, cb, ...)    g_pSource2ModScheduler->AddTimer(interval, cb, ##__VA_ARGS__)
#define KILL_TIMER(timer)               g_pSource2ModScheduler->KillTimer(timer)

#endif //_INCLUDE_ISOURCE2MOD_SCHEDULER_H
