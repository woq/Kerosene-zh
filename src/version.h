// Kerosene - version information. Bump these for every build you hand out, and add a CHANGELOG.md entry.
//
// Kerosene-zh fork builds are named <upstream version>-edit-N: the base is exactly an upstream release
// (0.12.1-alpha here) and N counts fork builds on that base (edit-1 is the first). Bump N for every fork
// build; when moving onto a new upstream release, change the base numbers/tag and reset N to edit-1.
// The git tag carries a leading v: v0.12.1-alpha-edit-1.
//
// src/Kerosene.rc includes this file too (0.12.0): the version info Windows shows for Kerosene.asi comes from here.
#ifndef RC_INVOKED  // the resource compiler reads only the #defines
#pragma once
#endif

#define KEROSENE_NAME           "Kerosene"
#define KEROSENE_VERSION_MAJOR  0
#define KEROSENE_VERSION_MINOR  12
#define KEROSENE_VERSION_PATCH  1
#define KEROSENE_VERSION_TAG    "alpha-edit-2"   // fork build N on upstream 0.12.1-alpha; upstream: "alpha", "beta", ...
#define KEROSENE_VERSION_STRING "0.12.1-alpha-edit-2"

// The one game build every address-free native id in this plugin was checked against.
#define KEROSENE_GAME_BUILD     1794606036u      // Xbox Series 1.0.2.1 (game_scarlett_master.exe PE timestamp)
#define KEROSENE_GAME_BUILD_STR "Xbox Series 1.0.2.1"
