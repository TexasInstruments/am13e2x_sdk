/*
 * Copyright (c) 2025 Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "motorvision_config.h"
#include <stdint.h>
#include <stdbool.h>

#include "motor_common.h"
#include "foc.h"
#include "mtr1_init.h"

// =============================================================================
// Enum Definitions
// Parser reads these blocks to populate gui_layout.json enums{}.
// @enumType "status" → object format { "value": {label,color} }  (state chips)
// default            → array  format [ {value, label} ]           (dropdowns)
// =============================================================================

// @enumDef  "motorState"   @enumType "status"
// @enumVal  0   "STOP_IDLE"          "grey"
// @enumVal  1   "FAULT_STOP"         "red"
// @enumVal  2   "BRAKE_STOP"         "red"
// @enumVal  3   "NORM_STOP"          "green"
// @enumVal  4   "CHARGE"             "green"
// @enumVal  5   "SEEK_POS"           "green"
// @enumVal  6   "ALIGNMENT"          "green"
// @enumVal  7   "PARAM_IDENT"        "green"
// @enumVal  8   "IPD"                "green"
// @enumVal  9   "OL_START"           "green"
// @enumVal  10  "OL_END"             "green"
// @enumVal  11  "CL_RUNNING"         "green"
// @enumVal  12  "CTRL_RUN"           "green"
// @enumVal  13  "FWC_RUN"            "green"
// @enumVal  14  "BRAKE_RUN"          "green"
// @enumVal  15  "ID_START"           "green"
// @enumVal  16  "ID_RUN"             "green"
// @enumVal  17  "ID_DONE"            "green"
// @enumVal  18  "RS_START"           "green"
// @enumVal  19  "RS_RUN"             "green"
// @enumVal  20  "RS_DONE"            "green"
// @enumVal  21  "PRMS_STORE"         "green"
// @enumVal  22  "CODE_UPDATE"        "green"
// @enumVal  23  "OFFSET_CALIB"       "green"

// @enumDef  "startupMode"
// @enumVal  0   "ALIGN — Direct rotor alignment"
// @enumVal  1   "IPD — Initial Position Detection"
// @enumVal  2   "FREE — Open-loop forced-angle"
// @enumVal  3   "HFI — High-Frequency Injection"

// @enumDef  "estimatorMode"
// @enumVal  0   "FAST — FAST estimator"
// @enumVal  1   "ESMO — Enhanced Sliding Mode Observer"

// @enumDef  "svmMode"
// @enumVal  0   "SVM_COM_C — SVPWM common SVM mode"
// @enumVal  1   "SVM_MIN_C — DPWM minimum SVM mode"
// @enumVal  2   "SVM_MAX_C — DPWM maximum SVM"
// @enumVal  3   "SVM_DQ_S — SVPWM standard DQ mode"

// @faultDef
// @faultBit  0   "Over Voltage"             "critical"
// @faultBit  1   "Under Voltage"            "critical"
// @faultBit  2   "Motor Over Temp"          "warning"
// @faultBit  3   "Module Over Temp"         "warning"
// @faultBit  4   "Module Over Current"      "critical"
// @faultBit  5   "Over Peak Current"        "warning"
// @faultBit  6   "Over Load"                "warning"
// @faultBit  7   "Motor Lost Phase"         "critical"
// @faultBit  8   "Current Unbalance"        "warning"
// @faultBit  9   "Motor Stall"              "warning"
// @faultBit  10  "Startup Failed"           "critical"
// @faultBit  11  "Over Speed"               "warning"
// @faultBit  12  "Estimator Error"          "warning"
// @faultBit  13  "Gate Driver Fault"        "critical"
// @faultBit  14  "Current Offset"           "warning"
// @faultBit  15  "Voltage Offset"           "warning"
// =============================================================================
// Section Definitions
// @type sets the section display type (float / bool / enum) in gui_layout.json.
// @width sets colSpan (half / full). Parser reads these outside the hash table array.
// =============================================================================

// @tab "configureTab"   @page "motorStartup"   @section "modeSelectors"   @type "enum"
// @tab "configureTab"   @page "motorStartup"   @section "enableFlags"   @type "bool"
// @tab "configureTab"   @page "motorStartup"   @section "setpoints"   @type "float"
// @tab "configureTab"   @page "performanceImprovement"   @section "advancedModeSelectors"   @type "enum"
// @tab "configureTab"   @page "performanceImprovement"   @section "advancedEnableFlags"   @type "bool"
// @tab "configureTab"   @page "performanceImprovement"   @section "advanced"   @type "float"
// @tab "configureTab"   @page "closedLoop"   @section "speedPi"   @type "float"
// @tab "configureTab"   @page "closedLoop"   @section "currentPi"   @type "float"
// @tab "configureTab"   @page "protection"   @section "voltageProtection"   @type "float"
// @tab "configureTab"   @page "openLoopHandoff"   @section "openloopandhandoff"   @type "float"

// =============================================================================
// Hash Table Index Offsets (by type group, matching firmware codec)
// =============================================================================

int16_t MVHASH_uint16_t_startIndex = 0;
int16_t MVHASH_uint32_t_startIndex = 5;
int16_t MVHASH_int16_t_startIndex  = -1;
int16_t MVHASH_int32_t_startIndex  = -1;
int16_t MVHASH_bool_startIndex     = 6;
int16_t MVHASH_float_startIndex    = 13;

// =============================================================================
// Variable Hash Table
//
// Annotation format (above each array entry):
//
//   // @label      "Human-readable name"
//   // @unit       "Hz"           (empty string if none)
//   // @desc       "Tooltip text"
//   // @perm       "R" | "RW"
//   // @streamable "true" | "false"
//
// UI placement — unified hierarchy: tab → page → section
//   // @tab  "configureTab"    @page "motorStartup"    @section "sectionId"
//   // @tab  "statusTab"       @page "dashboard"
//   // @tab  "CustomTab1"      @page "pageId"           @section "sectionId"
//
//   Multiple @tab lines = multiple independent placements (scalable).
//   Status tabs have no section (page IS the sub-tab).
//   @section is omitted when the variable has no section placement.
//
//   Page ID quick-reference: see gui_layout.json ui.configureTabs[*].id
//                              and ui.statusSubTabs[*].id
//
//   // @enumRef     "enumName"        (uint16 dropdowns only)
//   // @vectorGroup "groupName"       @vectorGroupLabel "Label"  @vectorGroupDesc "Desc"
//
// Probe panel — variables shown in the collapsible side panel
//   // @probe "toggle"
//   // @probe "readOnly"   @probeIsHighlight "true"   @probeLayout "half"
//   // @probe "enum"       @probeIsHighlight "true"   @probeFullWidth "true"
//   // @probe "button"     @probeWriteValue "1"
//   // @probeOrder "N"   controls visual order in panel (N = 1, 2, 3…)
//
// Control tuning panel — gain groups shown below probe vars in the side panel
//   // @controlTuning "Group Name"   @controlTuningLabel "Kp"
//   Group ID and color are auto-assigned; same name → same color across runs.
//   All @controlTuning variables are added to every GUI polling page + page 10.
//
// Footer bar — two fixed variables shown at bottom of every tab
//   // @footer "faultKey"    (fault register variable)
//   // @footer "isrKey"      (ISR/heartbeat counter variable)
// =============================================================================

volatile void* MVHASH_hash_table[MVHASH_NUMBER_OF_VARIABLES] = {

    // ── index 0 ──────────────────────────────────────────────────────────────
    // @label      "Motor State"
    // @unit       ""
    // @desc       "Current motor state machine state"
    // @perm       "R"
    // @streamable "false"
    // @tab        "statusTab"   @page "dashboard"
    // @enumRef    "motorState"
    // @probe "enum" @probeIsHighlight "true" @probeFullWidth "true" @probeOrder "2"
    &motorVars_M1.outVars.motorState,  // uint16

    // ── index 1 ──────────────────────────────────────────────────────────────
    // @label      "Fault Register"
    // @unit       ""
    // @desc       "Active (raw) fault register"
    // @perm       "R"
    // @streamable "false"
    // @tab        "statusTab"   @page "dashboard"
    // @footer "faultKey"
    &motorVars_M1.outVars.faultMtrNow,  // uint16

    // ── index 2 ──────────────────────────────────────────────────────────────
    // @label      "Startup Mode"
    // @unit       ""
    // @desc       "Rotor alignment method before closed-loop"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "motorStartup"   @section "modeSelectors"
    // @enumRef    "startupMode"
    &motorVars_M1.inputCtrl.startupMode,  // uint16

    // ── index 3 ──────────────────────────────────────────────────────────────
    // @label      "Sensorless Observer"
    // @unit       ""
    // @desc       "Estimator/observer mode selection"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "performanceImprovement"   @section "advancedModeSelectors"
    // @enumRef    "estimatorMode"
    &motorVars_M1.inputCtrl.estimatorMode,  // uint16

    // ── index 4 ──────────────────────────────────────────────────────────────
    // @label      "SVM Mode"
    // @unit       ""
    // @desc       "Space vector modulation strategy"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "performanceImprovement"   @section "advancedModeSelectors"
    // @enumRef    "svmMode"
    &motorVars_M1.inputCtrl.svmMode,  // uint16

    // ── index 5 ──────────────────────────────────────────────────────────────
    // @label      "ISR Count"
    // @unit       ""
    // @desc       "FOC interrupt execution counter (increments each cycle)"
    // @perm       "RW"
    // @streamable "false"
    // @footer "isrKey"
    &motorVars_M1.ISRCount,  // uint32

    // ── index 6 ──────────────────────────────────────────────────────────────
    // @label      "Motor Parameter Ident EN/DIS"
    // @unit       ""
    // @desc       "Motor parameter identification status"
    // @perm       "R"
    // @streamable "false"
    // @tab        "statusTab"   @page "estimatorState"
    &motorVars_M1.statusVars.flagMotorIdentified,  // bool

    // ── index 7 ──────────────────────────────────────────────────────────────
    // @label      "Motor Start/Stop"
    // @unit       ""
    // @desc       "Enable motor run and parameter identification"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "motorStartup"   @section "enableFlags"
    // @probe "toggle" @probeOrder "1"
    &motorVars_M1.inputCtrl.flagEnableRunAndIdentify,  // bool

    // ── index 8 ──────────────────────────────────────────────────────────────
    // @label      "Clear Faults"
    // @unit       ""
    // @desc       "Clear active faults"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "motorStartup"   @section "enableFlags"
    // @probe "button" @probeWriteValue "1" @probeOrder "7"
    &motorVars_M1.inputCtrl.flagClearFaults,  // bool

    // ── index 9 ──────────────────────────────────────────────────────────────
    // @label      "Enable Flying Start /Windmill"
    // @unit       ""
    // @desc       "Enable flying start and windmill modes"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "motorStartup"   @section "enableFlags"
    &motorVars_M1.inputCtrl.flagEnableFlyingStart,  // bool

    // ── index 10 ─────────────────────────────────────────────────────────────
    // @label      "Enable Dead time Comp"
    // @unit       ""
    // @desc       "Enable dead time compensation"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "performanceImprovement"   @section "advancedEnableFlags"
    &motorVars_M1.inputCtrl.flagEnableDTC,  // bool

    // ── index 11 ─────────────────────────────────────────────────────────────
    // @label      "Enable Field Weakening"
    // @unit       ""
    // @desc       "Enable field weakening control"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "performanceImprovement"   @section "advancedEnableFlags"
    &motorVars_M1.inputCtrl.flagEnableFWC,  // bool

    // ── index 12 ─────────────────────────────────────────────────────────────
    // @label      "MTPA Enable"
    // @unit       ""
    // @desc       "Enable maximum torque per ampere control"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "performanceImprovement"   @section "advancedEnableFlags"
    &motorVars_M1.inputCtrl.flagEnableMTPA,  // bool

    // ── index 13 ─────────────────────────────────────────────────────────────
    // @label      "Motor Speed"
    // @unit       "Hz"
    // @desc       "Motor speed in Hz"
    // @perm       "R"
    // @streamable "true"
    // @tab        "statusTab"   @page "dashboard"
    // @probe "readOnly" @probeIsHighlight "true" @probeOrder "4"
    &motorVars_M1.outVars.speed_Hz,  // float

    // ── index 14 ─────────────────────────────────────────────────────────────
    // @label      "DC Current"
    // @unit       "A"
    // @desc       "Stator current magnitude"
    // @perm       "R"
    // @streamable "false"
    // @tab        "statusTab"   @page "dashboard"
    // @tab        "statusTab"   @page "liveOutputs"
    // @probe "readOnly" @probeIsHighlight "true" @probeLayout "half" @probeOrder "6"
    &motorVars_M1.outVars.Is_A,  // float

    // ── index 15 ─────────────────────────────────────────────────────────────
    // @label      "RMS Current1"
    // @unit       "A"
    // @desc       "RMS phase current measurement"
    // @perm       "R"
    // @streamable "false"
    &motorVars_M1.statusVars.Irms_A[0],  // float

    // ── index 16 ─────────────────────────────────────────────────────────────
    // @label      "Quadrature Axis Current Feedback"
    // @unit       "A"
    // @desc       "Q-axis (quadrature) component of stator current"
    // @perm       "R"
    // @streamable "true"
    // @tab        "statusTab"   @page "liveOutputs"
    // @vectorGroup "Idq_measured"   @vectorGroupLabel "Idq Measured"   @vectorGroupDesc "Measured d/q currents (A)"
    &motorVars_M1.outVars.Idq_in_A.value[1],  // float

    // ── index 17 ─────────────────────────────────────────────────────────────
    // @label      "Direct Axis Current Feedback"
    // @unit       "A"
    // @desc       "D-axis (direct) component of stator current"
    // @perm       "R"
    // @streamable "true"
    // @tab        "statusTab"   @page "liveOutputs"
    // @vectorGroup "Idq_measured"   @vectorGroupLabel "Idq Measured"   @vectorGroupDesc "Measured d/q currents (A)"
    &motorVars_M1.outVars.Idq_in_A.value[0],  // float

    // ── index 18 ─────────────────────────────────────────────────────────────
    // @label      "Observer angle sensorless in rad"
    // @unit       "rad"
    // @desc       "Observer angle for sensorless operation"
    // @perm       "R"
    // @streamable "true"
    // @tab        "statusTab"   @page "estimatorState"
    &motorVars_M1.statusVars.angleObs_rad,  // float

    // ── index 19 ─────────────────────────────────────────────────────────────
    // @label      "Speed Ref"
    // @unit       "Hz"
    // @desc       "Reference speed setpoint"
    // @perm       "RW"
    // @streamable "true"
    // @tab        "configureTab"   @page "motorStartup"   @section "setpoints"
    // @probe "readWrite" @probeOrder "3"
    &motorVars_M1.inputCtrl.speedRef_Hz,  // float

    // ── index 20 ─────────────────────────────────────────────────────────────
    // @label      "Speed Proportional gain"
    // @unit       ""
    // @desc       "Speed loop proportional gain"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "closedLoop"   @section "speedPi"
    // @controlTuning "Speed PI Controller"   @controlTuningLabel "Kp"
    &motorSetVars_M1.Kp_spd,  // float

    // ── index 21 ─────────────────────────────────────────────────────────────
    // @label      "Speed Integrator gain"
    // @unit       ""
    // @desc       "Speed loop integral gain"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "closedLoop"   @section "speedPi"
    // @controlTuning "Speed PI Controller"   @controlTuningLabel "Ki"
    &motorSetVars_M1.Ki_spd,  // float

    // ── index 22 ─────────────────────────────────────────────────────────────
    // @label      "Over Voltage"
    // @unit       "V"
    // @desc       "Overvoltage fault trip level"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "protection"   @section "voltageProtection"
    &motorSetVars_M1.overVoltageFault_V,  // float

    // ── index 23 ─────────────────────────────────────────────────────────────
    // @label      "Under Voltage"
    // @unit       "V"
    // @desc       "Undervoltage fault trip level"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "protection"   @section "voltageProtection"
    &motorSetVars_M1.underVoltageFault_V,  // float

    // ── index 24 ─────────────────────────────────────────────────────────────
    // @label      "Field Weakening Proportional gain"
    // @unit       ""
    // @desc       "Field weakening loop proportional gain"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "performanceImprovement"   @section "advanced"
    // @controlTuning "Field Weakening PI"   @controlTuningLabel "Kp"
    &motorSetVars_M1.Kp_fwc,  // float

    // ── index 25 ─────────────────────────────────────────────────────────────
    // @label      "Field Weakening Integrator gain"
    // @unit       ""
    // @desc       "Field weakening loop integral gain"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "performanceImprovement"   @section "advanced"
    // @controlTuning "Field Weakening PI"   @controlTuningLabel "Ki"
    &motorSetVars_M1.Ki_fwc,  // float

    // ── index 26 ─────────────────────────────────────────────────────────────
    // @label      "Direct Axis Current Propotional gain"
    // @unit       ""
    // @desc       "D-axis current loop proportional gain"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "closedLoop"   @section "currentPi"
    // @controlTuning "D-axis Current PI"   @controlTuningLabel "Kp"
    &motorSetVars_M1.Kp_Id,  // float

    // ── index 27 ─────────────────────────────────────────────────────────────
    // @label      "Direct Axis Current Integrator gain"
    // @unit       ""
    // @desc       "D-axis current loop integral gain"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "closedLoop"   @section "currentPi"
    // @controlTuning "D-axis Current PI"   @controlTuningLabel "Ki"
    &motorSetVars_M1.Ki_Id,  // float

    // ── index 28 ─────────────────────────────────────────────────────────────
    // @label      "Quadrature Axis Current Proportional gain"
    // @unit       ""
    // @desc       "Q-axis current loop proportional gain"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "closedLoop"   @section "currentPi"
    // @controlTuning "Q-axis Current PI"   @controlTuningLabel "Kp"
    &motorSetVars_M1.Kp_Iq,  // float

    // ── index 29 ─────────────────────────────────────────────────────────────
    // @label      "Quadrature Axis Current Integrator gain"
    // @unit       ""
    // @desc       "Q-axis current loop integral gain"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "closedLoop"   @section "currentPi"
    // @controlTuning "Q-axis Current PI"   @controlTuningLabel "Ki"
    &motorSetVars_M1.Ki_Iq,  // float

    // ── index 30 ─────────────────────────────────────────────────────────────
    // @label      "Max Current"
    // @unit       "A"
    // @desc       "Peak phase current limit"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "protection"   @section "voltageProtection"
    &motorSetVars_M1.maxCurrent_A,  // float

    // ── index 31 ─────────────────────────────────────────────────────────────
    // @label      "Over Current"
    // @unit       "A"
    // @desc       "Overcurrent fault trip level"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "protection"   @section "voltageProtection"
    &motorSetVars_M1.overCurrent_A,  // float

    // ── index 32 ─────────────────────────────────────────────────────────────
    // @label      "Max Acceleration"
    // @unit       "Hz/s"
    // @desc       "Maximum acceleration rate"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "protection"   @section "voltageProtection"
    &motorSetVars_M1.accelerationMax_Hzps,  // float

    // ── index 33 ─────────────────────────────────────────────────────────────
    // NOTE: C placeholder — replace with &sine_wave4 when declared in firmware scope
    // @label      "Sine Wave 4"
    // @unit       ""
    // @desc       "Test sine wave signal 4"
    // @perm       "R"
    // @streamable "true"
    &motorVars_M1.outVars.speed_Hz,  // float [placeholder: replace with &sine_wave4]

    // ── index 34 ─────────────────────────────────────────────────────────────
    // NOTE: C placeholder — replace with &sine_wave1 when declared in firmware scope
    // @label      "Sine Wave 1"
    // @unit       ""
    // @desc       "Test sine wave signal 1"
    // @perm       "R"
    // @streamable "true"
    &motorVars_M1.outVars.speed_Hz,  // float [placeholder: replace with &sine_wave1]

    // ── index 35 ─────────────────────────────────────────────────────────────
    // @label      "DC Bus Voltage"
    // @unit       "V"
    // @desc       "DC bus voltage measurement"
    // @perm       "R"
    // @streamable "true"
    // @tab        "statusTab"   @page "liveOutputs"
    // @probe "readOnly" @probeIsHighlight "true" @probeLayout "half" @probeOrder "5"
    &hal1SFOCDataObj_M1.adcData.VdcBus_V,  // float

    // ── index 36 ─────────────────────────────────────────────────────────────
    // @label      "Three-phase currents A"
    // @unit       "A"
    // @desc       "Phase A current measurement"
    // @perm       "R"
    // @streamable "true"
    // @tab        "statusTab"   @page "liveOutputs"
    &hal1SFOCDataObj_M1.adcData.I_A.value[0],  // float

    // ── index 37 ─────────────────────────────────────────────────────────────
    // @label      "Three-phase currents B"
    // @unit       "A"
    // @desc       "Phase B current measurement"
    // @perm       "R"
    // @streamable "true"
    // @tab        "statusTab"   @page "liveOutputs"
    &hal1SFOCDataObj_M1.adcData.I_A.value[1],  // float

    // ── index 38 ─────────────────────────────────────────────────────────────
    // @label      "Three-phase currents C"
    // @unit       "A"
    // @desc       "Phase C current measurement"
    // @perm       "R"
    // @streamable "true"
    // @tab        "statusTab"   @page "liveOutputs"
    &hal1SFOCDataObj_M1.adcData.I_A.value[2],  // float

    // ── index 39 ─────────────────────────────────────────────────────────────
    // @label      "Three-phase voltages A"
    // @unit       "V"
    // @desc       "Phase A voltage measurement"
    // @perm       "R"
    // @streamable "true"
    // @tab        "statusTab"   @page "liveOutputs"
    &hal1SFOCDataObj_M1.adcData.V_V.value[0],  // float

    // ── index 40 ─────────────────────────────────────────────────────────────
    // @label      "Three-phase voltages B"
    // @unit       "V"
    // @desc       "Phase B voltage measurement"
    // @perm       "R"
    // @streamable "true"
    // @tab        "statusTab"   @page "liveOutputs"
    &hal1SFOCDataObj_M1.adcData.V_V.value[1],  // float

    // ── index 41 ─────────────────────────────────────────────────────────────
    // @label      "Three-phase voltages C"
    // @unit       "V"
    // @desc       "Phase C voltage measurement"
    // @perm       "R"
    // @streamable "false"
    // @tab        "statusTab"   @page "liveOutputs"
    &hal1SFOCDataObj_M1.adcData.V_V.value[2],  // float

    // ── index 42 ─────────────────────────────────────────────────────────────
    // @label      "Ol-Tl Transition Speed"
    // @unit       "Hz"
    // @desc       "Open-loop to closed-loop transition speed (Hz)"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "openLoopHandoff"   @section "openloopandhandoff"
    &motorSetVars_M1.olSpeedThr,  // float

    // ── index 43 ─────────────────────────────────────────────────────────────
    // @label      "Ol Startup Acceleration"
    // @unit       "Hz/s"
    // @desc       "Open-loop startup acceleration (Hz/s)"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "openLoopHandoff"   @section "openloopandhandoff"
    &motorSetVars_M1.accelerationStart_Hzps,  // float

    // ── index 44 ─────────────────────────────────────────────────────────────
    // @label      "Ol Torque Current Limit"
    // @unit       "A"
    // @desc       "Open-loop torque current limit (A)"
    // @perm       "RW"
    // @streamable "false"
    // @tab        "configureTab"   @page "openLoopHandoff"   @section "openloopandhandoff"
    &motorSetVars_M1.startCurrent_A,  // float

};  // end MVHASH_hash_table
