/**
 * Marlin 3D Printer Firmware
 * Copyright (c) 2019 MarlinFirmware [https://github.com/MarlinFirmware/Marlin]
 *
 * Based on Sprinter and grbl.
 * Copyright (c) 2011 Camiel Gubbels / Erik van der Zalm
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 */

#include "../../inc/MarlinConfigPre.h"

#if EXTRUDERS

#include "../gcode.h"
#include "../../module/temperature.h"
#include "../../module/motion.h"
#include "../../module/planner.h"
#include "../../lcd/ultralcd.h"

#include "../../Marlin.h" // for startOrResumeJob, etc.

#if ENABLED(PRINTJOB_TIMER_AUTOSTART)
  #include "../../module/printcounter.h"
  #if ENABLED(CANCEL_OBJECTS)
    #include "../../feature/cancel_object.h"
  #endif
#endif

#if ENABLED(SINGLENOZZLE)
  #include "../../module/tool_change.h"
#endif

/**
 * Shared helper: resolve target extruder and apply hotend temperature.
 * Returns the resolved target_extruder, or -1 if the command should abort.
 * Sets `temp_out` to the parsed temperature value when a temperature parameter is found.
 */
static int8_t _resolve_target_extruder() {
  #if ENABLED(MIXING_EXTRUDER) && MIXING_VIRTUAL_TOOLS > 1
    return 0;
  #else
    const int8_t e = GcodeSuite::get_target_extruder_from_command();
    return e;
  #endif
}

static bool _apply_hotend_temp(const int8_t target_extruder, const int16_t temp) {
  #if ENABLED(SINGLENOZZLE)
    singlenozzle_temp[target_extruder] = temp;
    if (target_extruder != active_extruder) return false;
  #endif
  thermalManager.setTargetHotend(temp, target_extruder);

  #if ENABLED(DUAL_X_CARRIAGE)
    if (dxc_is_duplicating() && target_extruder == 0)
      thermalManager.setTargetHotend(temp ? temp + duplicate_extruder_temp_offset : 0, 1);
  #endif
  return true;
}

/**
 * M104: Set hot end temperature
 */
void GcodeSuite::M104() {

  if (DEBUGGING(DRYRUN)) return;

  const int8_t target_extruder = _resolve_target_extruder();
  if (target_extruder < 0) return;

  if (parser.seenval('S')) {
    const int16_t temp = parser.value_celsius();
    if (!_apply_hotend_temp(target_extruder, temp)) return;

    #if ENABLED(PRINTJOB_TIMER_AUTOSTART)
      if (temp <= (EXTRUDE_MINTEMP) / 2) {
        print_job_timer.stop();
        ui.reset_status();
      }
    #endif
  }

  #if ENABLED(AUTOTEMP)
    planner.autotemp_M104_M109();
  #endif
}

/**
 * M109: Sxxx Wait for extruder(s) to reach temperature. Waits only when heating.
 *       Rxxx Wait for extruder(s) to reach temperature. Waits when heating and cooling.
 */
void GcodeSuite::M109() {

  if (DEBUGGING(DRYRUN)) return;

  const int8_t target_extruder = _resolve_target_extruder();
  if (target_extruder < 0) return;

  const bool no_wait_for_cooling = parser.seenval('S'),
             set_temp = no_wait_for_cooling || parser.seenval('R');
  if (set_temp) {
    const int16_t temp = parser.value_celsius();
    if (!_apply_hotend_temp(target_extruder, temp)) return;

    #if ENABLED(PRINTJOB_TIMER_AUTOSTART)
      if (temp <= (EXTRUDE_MINTEMP) / 2) {
        print_job_timer.stop();
        ui.reset_status();
      }
      else
        startOrResumeJob();
    #endif

    #if HAS_DISPLAY
      if (thermalManager.isHeatingHotend(target_extruder) || !no_wait_for_cooling)
        thermalManager.set_heating_message(target_extruder);
    #endif
  }

  #if ENABLED(AUTOTEMP)
    planner.autotemp_M104_M109();
  #endif

  if (set_temp)
    (void)thermalManager.wait_for_hotend(target_extruder, no_wait_for_cooling);
}

#endif // EXTRUDERS
