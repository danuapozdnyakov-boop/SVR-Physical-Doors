# SVRPhysicalDoors 0.1.53 Beta — source

Source matching the 0.1.53 Beta runtime archive. Install the separate mod ZIP in MO2.

## Changes in 0.1.53
- Sleep distant doors (MCM > Physics) is on by default. Closed, latched upright leaves beyond 768 game units switch to keyframed motion after 0.75 seconds of quiet. Approaching within 512 units or activating a door restores dynamic motion. Applies to ordinary and load doors across locations.
- Toggle live for comparison. Without MCM, set IdleDoors=0 in [Physics] in SKSE/Plugins/SVRPhysicalDoors.ini to disable. Saved MCM settings take precedence.
- Test with all meshes installed and Native Solitude doors OFF. Restart after changing that separate option. Compare the same idle save with Sleep distant doors off and on. Check parkedLeaves, wakes, failures and frame times. Test grabbing, NPC passage and travel after approaching.
- Experimental. Skyrim VR measurements and in-game validation are pending.

## Changes in 0.1.52
- Added an optional Native Solitude doors toggle under MCM > Physics (off by default).
- Restart Skyrim VR after changing it. Keep all meshes installed. The eight models from issue #1 use normal activation wherever used, including ordinary doors and interiors.
- Without MCM, set NativeSolitudeDoors=1 under [Physics] in SKSE/Plugins/SVRPhysicalDoors.ini. Saved MCM settings take precedence.
- Check SVRPhysicalDoors.log for "native Solitude doors=1" and the number of matching base records. In-game performance measurements are pending.

## Changes in 0.1.51
- Check two more Capital Windhelm Expansion exterior references before their models load.
- Handle xx26DC49 only without teleport data. Verify xx301E00 links both ways with xx301D9C.
- Preserve enable parents, teleport data and all other record flags. In-game verification is pending.

## Changes in 0.1.50
- Recover a stalled grab on an unlocked load door using the controller's arc around the hinge. Retain the opening threshold and speed limits.
- Check supported exterior door pairs from Relics of Hyrule for the Full LOD flag before model loading. Record nearby doors after a transition.
- Use native activation for the two recognized loose GDOS Solitude gates. See README.txt for overrides and test locations.
- Passed 24 standalone test programs, two GDOS fixture checks with a base-mesh control, and the SKSE version query. Headset testing is pending.

## Changes in 0.1.49
- Leave Nchardak scripted watergate seals and the dedicated nameless door base on native models and animation.
- Limit physical tracking to the active interior or attached cells in the active worldspace.
- Scan the player's room directly and recover from stale menu suspension.
- Discard stale query groups, verify replaced leaf/anchor identity, and skip palm bookkeeping for wall and terrain contacts.
- Checked Dragonborn records and passed 22 automated test programs. In-game verification is pending.

## Changes in 0.1.48
- Apply the Capital Windhelm Expansion compatibility fix automatically.
- Retain the opt-in GDOS mechanism handling introduced in 0.1.47.
- Capital Windhelm Expansion 1.3 CRF records were checked. In-game MGO validation is pending.

## Layout
- `SVRPhysicalDoors/`: plugin source, model profiles, supporting headers and policy/math tests.
- `third-party/`: bundled upstream code and dependency notices used by the source build.
- `HiggsInterface.h`: HIGGS mod interface.
- `CMakeLists.txt`: CMake build configuration.
- `release-manifest.json`: shipped runtime and mesh hashes.
- `COPYING.txt`, `EXCEPTIONS.md`: license terms and CommonLib exceptions.

## Build
Windows x64; MSVC with C++23 support and Windows SDK; CMake 3.24+.
Prepare a vcpkg x64-windows prefix containing DirectXTK and Xbyak (including their CMake config files).
Supply an OpenVR SDK containing headers/openvr.h and lib/win64/openvr_api.lib. The remaining bundled dependencies are in third-party/. HIGGS is required at runtime.

From an x64 Visual Studio developer shell:

    cmake -S . -B build -A x64 -DDEPS="C:/vcpkg/installed/x64-windows" -DOPENVR_ROOT="C:/openvr"
    cmake --build build --config Release

Adjust the dependency path for your machine. A clean-machine build of this release CMake setup has not been independently verified; the supplied DLL was built from the matching plugin source using the author's MSVC environment. Do not assume identical executable hashes across compiler versions.

## Scope and validation
Runtime: Skyrim VR 1.4.15 / SKSEVR. See README.txt and the source for requirements and limitations.
Automated checks cover the relevant mathematical/policy logic and VR runtime query; they do not prove all behavior in a headset or on other modlists.
Historical asset scripts may describe earlier generation stages. The release manifest identifies the actual shipped assets.
The plugin's own graphics compatibility generator has a separate repository.

## License and third-party assets
GPL-3.0-or-later, subject to the included dependency notices and CommonLib exceptions.
Bethesda mesh/texture rights remain separate from the code license. Third-party game/graphics mods and their DLLs are not relicensed by this repository.

This performance release uses /O2 and precise floating point. See PERFORMANCE-UPDATE.txt for measurements and validation limits.
