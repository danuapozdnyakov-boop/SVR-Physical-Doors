SVRPhysicalDoors 0.1.53 Beta

DISTANT DOOR PHYSICS
- Sleep distant doors (MCM > Physics) is on by default. Closed, latched upright leaves beyond 768 game units switch to keyframed motion after 0.75 seconds of quiet. Approaching within 512 units or activating a door restores dynamic motion. Applies to ordinary and load doors across locations.
- Toggle live for comparison. Without MCM, set IdleDoors=0 in [Physics] in SKSE/Plugins/SVRPhysicalDoors.ini to disable. Saved MCM settings take precedence.
- Test with all meshes installed and Native Solitude doors OFF. Restart after changing that separate option. Compare the same idle save with Sleep distant doors off and on. Check parkedLeaves, wakes, failures and frame times. Test grabbing, NPC passage and travel after approaching.
- Experimental. Skyrim VR measurements and in-game validation are pending.

SOLITUDE PERFORMANCE OPTION
- Added an optional Native Solitude doors toggle under MCM > Physics (off by default).
- Restart Skyrim VR after changing it. Keep all meshes installed. The eight models from issue #1 use normal activation wherever used, including ordinary doors and interiors.
- Without MCM, set NativeSolitudeDoors=1 under [Physics] in SKSE/Plugins/SVRPhysicalDoors.ini. Saved MCM settings take precedence.
- Check SVRPhysicalDoors.log for "native Solitude doors=1" and the number of matching base records. In-game performance measurements are pending.

TEST BUILD
Install the entire ZIP as a separate MO2 mod. Enable only one version of SVR Physical Doors at a time.
Keep existing visual patches below it. Restart Skyrim VR and check the G1.53 line in SVRPhysicalDoors.log.

Pull the exit at Arcadia's Cauldron and a second Whiterun door without restarting.
An unlocked load door that stays still during a sustained grab can follow the controller's arc around its hinge.
The normal opening threshold still applies. Look for "portal grab recovery" in the log.

With Relics of Hyrule, fast travel twice, exit Whiterun, then visit the Jarl's longhouse in Falkreath.
Report a misplaced door with the destination, a screenshot and the log from that session.
"Hyrule compatibility" reports the number of eligible exterior door pairs at startup.
"arrival door" records nearby models on a forced scan. A nearby door alone is not evidence of a fault.

Both recognized loose GDOS sgatedoor.nif variants use the original GDOS gate, textures and animation.
Use normal activation at this gate. Other Solitude doors keep their existing behavior.
Optional override in SKSE\Plugins\SVRPhysicalDoors.GDOS.ini under [NativeGDOS] only affects this gate.
SolitudeGate=0 retains SVR physics. SolitudeGate=1 uses a loose original mesh. Omit for automatic detection.
The changes still need headset tests on affected setups.

QUEST AND SCENE COMPATIBILITY
Nchardak scripted seals use native models and animation.
Test in game by entering and leaving Belethor's shop, crossing city cells, and operating the scripted seals in Nchardak.
In-game quest progression and third-party modlists still require verification.


CAPITAL WINDHELM EXPANSION COMPATIBILITY
The fix runs automatically with WindhelmSSE.esp. No separate compatibility archive is needed.
Replace the old SVR Physical Doors installation in MO2 and disable the earlier CWE test overlay if installed.
Keep your 0.1.50 visual patch. The meshes have not changed.
This update also covers the standalone door xx26DC49 and the alternate entrance xx301E00.
The first two digits depend on load order. Only the Full LOD flag is cleared in memory.
Leave Windhelm and fast travel twice. Check whether a stray door follows you.
If the issue persists, include the CWE compatibility lines from SVRPhysicalDoors.log.
The fix was checked against Capital Windhelm Expansion 1.3 CRF records and awaits an in-game MGO test.

CHANGES IN 0.1.46
Leave the Riften market stall door to Interactive Activators VR when its DLL and ESP are active.
Recheck lock state and the HIGGS hold before dispatching grab-triggered lockpicking.
Log whether activation came from opening motion or an explicit grab.


REQUIREMENTS
Skyrim VR 1.4.15, SKSEVR 2.0.12, HIGGS and its dependencies, VR Address Library for SKSEVR, Microsoft Visual C++ x64 runtime. MCM requires SkyUI VR and MCM Helper VR. Physical Collision VR is optional; supported public API2+ enables the built-in hand integration. No PCVR DLL is bundled. Unsupported API versions use HIGGS grab only.

INSTALL / UPDATE
Close Skyrim. Replace the previous base mod installation; keep one active SVRPhysicalDoors.dll. Launch through SKSEVR. Source archives are not game installations. Keep your existing MCM settings. Disable stale visual compatibility overlays and regenerate/reinstall a matching overlay after updating base meshes.

CHANGES SINCE 0.1.35
- Improve physical/native close-state synchronization after manually closing a door, with confirmation/retry.
- Request native opening when a living NPC presses into an unlocked ordinary physical door.
- Exclude generated leaves from active-ragdoll body collisions to reduce crushing/clutter damage; character-controller capsule collision is retained.
- Restore hand pass-through for selected barred jail/cage doors while retaining grab interaction and body blocking.
- Add physical support for the floor escape hatch in the Whiterun jail cell.
- Correct the horizontal hinges of four weapon display cases (upward opening, 0-90 degrees).
- Add gravity-assisted closing, upper stops and closing-rebound capture for display-case lids.
- Reduce teleport activation threshold to 12 degrees.
- Improve reference tracking after load/base swaps; add reference/position and close-state diagnostics.

VISUAL COMPATIBILITY
The base archive includes vanilla-derived physical models and no SMIM/PBR graphics assets. Pure texture replacements on existing paths can apply. For SMIM/PBR geometry/material replacements, use the separate SVR Visual Compatibility Generator 0.3 or later. It requires your installed donor graphics meshes (PGPatcher output for True PBR). Physics itself does not require SMIM, PBR or the generator.

VALIDATION AND LIMITS
DLL and assets match the author's installed base mod. Automated logic/runtime-query and NIF loading checks passed during development. The author confirmed the generated SMIM/PBR visual overlay and corrected barrel lids. Recent NPC, hatch and gravity changes have not all received individual in-headset confirmation. Floating/misplaced-door reports on other modlists are still under investigation. The specific Lakeview Manor cellar hatch has not been verified. NPC changes are not a guarantee for scripted/locked doors or arbitrary AI/physics overhauls. Public-API PCVR hand interaction has not been headset-tested on an unmodified PCVR setup.

Logs: Documents/My Games/Skyrim VR/SKSE/SVRPhysicalDoors.log
Matching source and dependency notices are supplied separately.

Whiterun jail escape grate
The grate retains its original lock. Grab the unlocked leaf and lower it into the shaft. Its dedicated floor collision is separate from the visible moving leaf. Older visual patches for this one mesh will not apply.
