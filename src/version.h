// Kerosene - version information. Bump these for every build you hand out, and add a CHANGELOG.md entry.
//
// Kerosene-zh versions separately from upstream (0.x.y-alpha): MAJOR is always 9 and MINOR tracks the upstream minor
// this build is aligned with (9.10.x-zh = upstream 0.10.x-alpha + the zh fork's features; PATCH counts fork builds
// on that base: 9.10.2-zh was the first on 0.10.2, 9.10.3-zh the next), and the tag is "zh".
#pragma once

#define KEROSENE_NAME           "Kerosene"
#define KEROSENE_VERSION_MAJOR  9
#define KEROSENE_VERSION_MINOR  10
#define KEROSENE_VERSION_PATCH  3
#define KEROSENE_VERSION_TAG    "zh"             // this fork: "zh"; upstream uses "alpha", "beta", ...
#define KEROSENE_VERSION_STRING "9.10.3-zh"

// The one game build every address-free native id in this plugin was checked against.
#define KEROSENE_GAME_BUILD     1794606036u      // Xbox Series 1.0.2.1 (game_scarlett_master.exe PE timestamp)
#define KEROSENE_GAME_BUILD_STR "Xbox Series 1.0.2.1"
