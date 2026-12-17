// Kerosene-zh - remembered switches: the "Remembered" (记忆) page, under Frequently Used on the main menu.
// Frequently Used remembers one-shot commands; this page lists the switches the user turned on or off.
// Every toggle flip anywhere in the menu is recorded here (Kerosene\remembered.txt), newest first, capped
// at kMax with the least recently used dropped past it; turning one off keeps it listed, marked off.
// Coming back on at the next start is upstream's Remember Options alone (0.12.1-alpha-edit-2 dropped the
// fork's own prefs store and launch flips, so the two can no longer fight): this file is only the page's
// list. Noclip, freecam, first person, noSave rows and Menu Settings' own switches are not recorded. Old
// player_*/weapon_*/spawn_* prefs migrate into Remember Options keys once, in migrate() below.
#include "kerosene.h"

#include <algorithm>

namespace ui {
namespace remembered {
namespace {
constexpr size_t kMax = 25;  // total cap, most recently used kept (the back is dropped past it); was 30 in
                             // 0.12.1-alpha-edit-2, 15 on the 0.10.2 base (unified with Frequently Used at 25)
struct Entry {
    int menu = -1;
    std::string title;  // source menu title: finds the page again if menu ids ever change
    std::string key;    // source row label, before translation
    bool on = true;     // left on (comes back next start) or left off (stays listed, stays off)
};
std::vector<Entry> g_list;
int g_menu = -1;
double g_clearArmed = 0;
bool g_restoring = false;  // noteToggle stays out while Clear List switches the recorded switches off:
                           // those flips are not uses, so they neither reorder the list nor record entries

std::wstring path() { return util::dataDir() + L"remembered.txt"; }

std::string clean(std::string s) {
    for (char& c : s) if (c == '|' || c == '\t' || c == '\r' || c == '\n') c = ' ';
    return util::trim(s);
}

bool excludedMenu(const std::string& title) {
    // Favorites / Search All (0.13.0) hold copies of other pages' rows: a flip there is recorded under the
    // original page (ui.cpp resolves Item::ref), never under the copies page itself.
    return title == "Menu Settings" || title == "Addon Settings" || title == "Remembered" || title == "Frequently Used" ||
           title == "Favorites" || title == "Search All";
}

bool excludedKey(const std::string& key) {
    // Flight/camera modes hijack the keyboard or the camera, and turning one back on by itself at launch (or from
    // this page) would surprise: WASD must drive/walk again the moment they are off, not fly.
    static const char* const k[] = {"Noclip", "Detached Freecam", "Ghost Observer Mode", "First Person",
                                    "First Person In Vehicles", "Clean Recording Mode"};
    for (const char* k2 : k) if (key == k2) return true;
    return false;
}

void save() {
    std::string out = "# Kerosene-zh remembered switches: menu-id|menu title|English row label|on or off (1 or 0).\n"
                      "# Switches turned on or off here (up to 25, most recently used first); with Remember Options on,\n"
                      "# only the ones marked on (1) come back next start. Remove a line to forget that switch.\n";
    for (const Entry& e : g_list)
        out += util::fmt("%d|%s|%s|%d\n", e.menu, e.title.c_str(), e.key.c_str(), e.on ? 1 : 0);
    if (!util::writeFile(path(), out)) util::notify("Couldn't save remembered.txt");
}

int findMenu(int id, const std::string& title) {
    if (id >= 0 && id < menuCount() && get(id).title == title) return id;
    for (int i = 0; i < menuCount(); ++i)
        if (get(i).title == title) return i;
    return -1;
}

// A dynamic page's rows exist only after its rebuild() ran (on first opening it). Run it once so a recorded
// switch on such a page (Vehicle Spawner) can be found at load instead of being dropped as missing.
void populate(int menu) {
    Menu& m = get(menu);
    // Not m.rebuild(m) directly: rebuildMenu also notes the new rows' defaults (remember::pageBuilt), without
    // which Remember Options later takes the page's starting values for changes and writes them at boot.
    if (m.items.empty() && m.rebuild) rebuildMenu(menu);
}

Item* findItem(int menu, const std::string& key) {
    if (menu < 0 || menu >= menuCount()) return nullptr;
    populate(menu);
    for (Item& row : get(menu).items)
        if (row.key == key && row.type == Type::Toggle) return &row;
    return nullptr;
}

bool usable(int menu, const std::string& key) {
    if (excludedMenu(get(menu).title) || excludedKey(key)) return false;
    const Item* it = findItem(menu, key);
    // A row marked noSave (Freeze Player, the Sandbox toggles...) never comes back by itself at a start.
    return it && it->badge != Badge::NA && it->remember;
}

// The list is most recently used first (front = last switch flipped here), on and off entries together,
// capped at kMax: past the cap the back (least recently used) is dropped - that is how entries disappear.
// True when the list changed (so the caller saves). A switch turned off that was never recorded (on by
// default or by the prefs) gets an off entry, so the page lists it and tick() leaves it off. A switch can
// be bound on two pages sharing one bool (Never Wanted): every copy takes the new state, and the front-most
// copy is the one that moves to the front.
bool noteEntry(int menu, const std::string& key, bool on) {
    const Item* target = findItem(menu, key);
    bool* slot = target ? target->b : nullptr;
    int first = -1;
    bool changed = false;
    for (size_t i = 0; i < g_list.size(); ++i) {
        const Entry& e = g_list[i];
        const Item* it = (e.menu == menu && e.key == key) ? target : findItem(e.menu, e.key);
        if (!((e.menu == menu && e.key == key) || (slot && it && it->b == slot))) continue;
        if (first < 0) first = int(i);
        if (g_list[i].on != on) { g_list[i].on = on; changed = true; }
    }
    if (first < 0) {
        g_list.insert(g_list.begin(), Entry{menu, get(menu).title, key, on});
        while (g_list.size() > kMax) g_list.pop_back();
        return true;
    }
    if (first > 0) {
        Entry e = g_list[first];
        g_list.erase(g_list.begin() + first);
        g_list.insert(g_list.begin(), std::move(e));
        changed = true;
    }
    return changed;
}

// One-time migration of the fork's old prefs store (player_*/weapon_*/spawn_*/vehicle_* in settings.ini,
// removed in 0.12.1-alpha-edit-2): each value that differs from its row's default becomes the Remember
// Options key upstream's restore reads (remember.<page>.<row>), unless that key already exists (edit-1
// kept both stores, so its users' keys are mostly there). The old keys are erased either way, so a value
// turned back off later is not resurrected by a stale prefs key. Runs before remember::load() (see main.cpp)
// and needs no menus; toggles left on are stashed for seed() to put on this page's list.
struct Mig {
    const char* iniKey;
    const char* rememberKey;
    const char* pageTitle;  // for seeding this page's list (toggles left on)
    const char* rowLabel;
    int kind;      // 0 toggle, 1 Run Speed (float), 2 Placement (list index), 3 Spawn Limit (int)
    int defInt;    // toggle/int default
};
const Mig kMigrations[] = {
    {"player_god", "remember.player.God Mode", "Player", "God Mode", 0, 0},
    {"player_invisible", "remember.player.Invisible", "Health & Abilities", "Invisible", 0, 0},
    {"player_police_ignore", "remember.player.Police Ignore You", "Wanted Level", "Police Ignore You", 0, 0},
    {"player_everyone_ignore", "remember.player.Everyone Ignores You", "Health & Abilities", "Everyone Ignores You", 0, 0},
    {"player_never_wanted", "remember.wanted.Never Wanted", "Wanted Level", "Never Wanted", 0, 0},
    {"player_no_ragdoll", "remember.player.No Ragdoll", "Health & Abilities", "No Ragdoll", 0, 0},
    {"player_stamina", "remember.player.Unlimited Stamina", "Health & Abilities", "Unlimited Stamina", 0, 0},
    {"player_focus", "remember.player.Unlimited Focus", "Health & Abilities", "Unlimited Focus", 0, 0},
    {"player_run_speed", "remember.player.Run Speed", "", "", 1, 0},
    {"weapon_inf_ammo", "remember.ammo.Infinite Ammo", "Ammo", "Infinite Ammo", 0, 0},
    {"weapon_no_reload", "remember.ammo.No Reload", "Ammo", "No Reload", 0, 0},
    {"weapon_one_hit", "remember.gun_modes.One-Hit Kills", "Bullets & Gun Modes", "One-Hit Kills", 0, 0},
    {"weapon_explosion_sound", "remember.gun_modes.Explosion Sound", "Bullets & Gun Modes", "Explosion Sound", 0, 1},
    {"spawn_inside", "remember.vehicle_spawner.Spawn Inside", "Vehicle Spawner", "Spawn Inside", 0, 1},
    {"spawn_despawn_prev", "remember.vehicle_spawner.Despawn Previous", "Vehicle Spawner", "Despawn Previous", 0, 1},
    {"spawn_no_trackers", "remember.vehicle_spawner.No Trackers", "Vehicle Spawner", "No Trackers", 0, 1},
    {"spawn_no_key", "remember.vehicle_spawner.No Key Needed", "Vehicle Spawner", "No Key Needed", 0, 1},
    {"spawn_placement", "remember.vehicle_spawner.Placement", "", "", 2, 0},
    {"spawn_limit", "remember.vehicle_spawner.Spawn Limit", "", "", 3, 20},
    {"vehicle_infinite_fuel", "remember.vehicle_options.Infinite Fuel", "Fuel & Keys", "Infinite Fuel", 0, 0},
    {"vehicle_auto_repair", "remember.vehicle_options.Auto Repair", "Protection & Repair", "Auto Repair", 0, 0},
    {"vehicle_indestructible", "remember.vehicle_options.Indestructible", "Protection & Repair", "Indestructible", 0, 0},
};
std::vector<std::pair<std::string, std::string>> g_migratedOn;  // (page title, row label) toggles left on

void migratePrefs() {
    util::Ini ini;
    const std::wstring path = util::dataDir() + L"settings.ini";
    if (!ini.load(path)) return;
    const std::string absent(1, '\x1f');
    auto present = [&](const char* k) { return ini.get(k, absent) != absent; };
    std::vector<std::string> erase;
    int seeded = 0;
    for (const Mig& m : kMigrations) {
        if (!present(m.iniKey)) continue;
        erase.push_back(m.iniKey);
        std::string value;
        bool differs = false;
        if (m.kind == 0) {
            const bool on = ini.geti(m.iniKey, m.defInt) != 0;
            differs = on != (m.defInt != 0);
            value = on ? "1" : "0";
            if (on) g_migratedOn.push_back({m.pageTitle, m.rowLabel});
        } else if (m.kind == 1) {
            const float f = std::max(1.0f, std::min(5.0f, ini.getf(m.iniKey, 1.0f)));
            differs = std::fabs(f - 1.0f) > 1e-5f;
            value = util::fmt("%.4f", f);
        } else if (m.kind == 2) {
            static const char* kPlace[] = {"Beside You", "On the Road"};
            const int n = std::max(0, std::min(1, ini.geti(m.iniKey, 0)));
            differs = n != 0;
            value = util::fmt("%d|%s", n, kPlace[n]);
        } else {
            const int n = std::max(2, std::min(50, ini.geti(m.iniKey, 20)));
            differs = n != 20;
            value = std::to_string(n);
        }
        if (differs && !present(m.rememberKey)) {
            ini.set(m.rememberKey, value);
            ++seeded;
            util::log("remembered: migrated %s -> %s = %s", m.iniKey, m.rememberKey, value.c_str());
        }
    }
    if (present("remember_mods")) {
        erase.push_back("remember_mods");
        if (ini.geti("remember_mods", 1) == 0 && !present("remember_options")) ini.seti("remember_options", 0);
    }
    if (erase.empty()) return;
    ini.kv.erase(std::remove_if(ini.kv.begin(), ini.kv.end(),
                                  [&](const std::pair<std::string, std::string>& kv) {
                                      return std::find(erase.begin(), erase.end(), kv.first) != erase.end();
                                  }),
                 ini.kv.end());
    ini.save(path, "# Kerosene settings (written by the menu; safe to edit while the game is closed)\n");
    util::log("remembered: old prefs migrated (%d Remember Options key(s) seeded, old keys removed)", seeded);
}

// Switches left on in the old prefs join the list once, so this page is not empty on the first start after
// upgrading even though God Mode & co. came back (through Remember Options now).
void seed() {
    for (const auto& [title, label] : g_migratedOn) {
        const int id = findMenu(-1, title);
        if (id >= 0) noteEntry(id, label, true);
    }
}
}  // namespace

int menuId() { return g_menu; }

void load() {
    g_list.clear();
    std::vector<Entry> fileOrder;  // the entries as written, before they are put most recently used first
    bool newestFirst = false;  // the header save() writes now ("most recently used first"); files without it
                               // are the old oldest-first layout and are reversed (and rewritten) below
    for (const std::string& raw : util::readLines(path())) {
        const std::string line = util::trim(raw);
        if (line.empty()) continue;
        if (line[0] == '#') {
            if (line.find("recently used first") != std::string::npos ||  // this layout, and the brief
                line.find("recently turned on first") != std::string::npos) newestFirst = true;  // forget-on-off one
            continue;
        }
        const std::vector<std::string> p = util::split(line, '|');
        if (p.size() < 3) continue;
        const int id = findMenu(atoi(p[0].c_str()), clean(p[1]));
        const std::string key = clean(p[2]);
        if (id < 0 || key.empty() || !usable(id, key)) continue;  // a page/switch removed from this build
        // The on/off field: written by save() now; an old file has none (its entries were only kept while
        // on, so assumed on; such files were rewritten in the current layout on first load years ago).
        const bool on = p.size() < 4 || clean(p[3]) != "0";
        fileOrder.push_back({id, get(id).title, key, on});
    }
    if (!newestFirst) std::reverse(fileOrder.begin(), fileOrder.end());  // old file: least recently used first
    for (const Entry& e : fileOrder) {  // first occurrence wins (the most recently used copy of a duplicate)
        bool dup = false;
        for (const Entry& kept : g_list) if (kept.menu == e.menu && kept.key == e.key) { dup = true; break; }
        if (!dup && g_list.size() < kMax) g_list.push_back(e);
    }
    if (g_list.empty()) {
        seed();
        if (!g_list.empty()) save();
    } else if (!newestFirst) save();  // rewrite a migrated file most recently used first (with on/off), once
    util::log("remembered: %zu switches remembered", g_list.size());
}

void noteToggle(int menu, const std::string& key, bool on) {
    if (menu < 0 || menu >= menuCount() || menu == g_menu || key.empty()) return;
    if (excludedMenu(get(menu).title) || excludedKey(key)) return;
    const Item* it = findItem(menu, key);
    if (!it || !it->remember) return;  // noSave rows (Freeze Player...) are never recorded, so never restored
    if (g_restoring) return;  // Clear List flipping them off is not a use: nothing re-records into the cleared list
    if (noteEntry(menu, key, on)) save();  // on or off: listed most recently used first, state recorded
}

void clearAll() {
    g_list.clear();
    save();  // always: the file may still hold lines this load dropped as stale
}

void migrate() { migratePrefs(); }  // before remember::load() in uiMain: seed Remember Options keys from old prefs

int buildMenu() {
    g_menu = create("Remembered");
    get(g_menu).noSearch = true;  // 0.13.0 Search All: its rows flip switches on other pages (copies, like Favorites)
    get(g_menu).rebuild = [](Menu& m) {
        struct Row {
            int menu;
            std::string key;
        };
        std::vector<Row> rows;
        std::vector<bool*> seen;  // one switch can be bound on two pages (Never Wanted): list it once
        for (const Entry& e : g_list) {
            Item* it = findItem(e.menu, e.key);
            if (!it || !it->b) continue;  // g_list is most recently used first, on and off together, so the rows are too
            bool dup = false;
            for (bool* s : seen) if (s == it->b) dup = true;
            if (dup) continue;
            seen.push_back(it->b);
            rows.push_back({e.menu, e.key});
        }
        if (rows.empty())
            m.info("No remembered switches yet", "Switches you turn on or off collect here (up to 25, most recently used first), on or off. With Remember Options on, "
                                                  "the ones left on come back on the next start; the ones left off stay listed here and stay off. Noclip, freecam, first person and Menu Settings switches aren't remembered.");
        else {
            for (const Row& r : rows) {
                const int menu = r.menu;
                const std::string key = r.key;
                m.action(key, "Select to switch it on or off. Left off, it stays listed here and stays off next start.", [menu, key] {
                        if (!runToggle(menu, key)) util::notify("That switch is not available any more");
                        refresh();
                    }).val([menu, key] {
                        const Item* it = findItem(menu, key);
                        return i18n::tr(it && it->b && *it->b ? "On" : "Off");
                    });
            }
        }
        m.action("Clear List", "Switch off every remembered option and forget them all. Press again to confirm.", [] {
            const double t = util::now();
            if (t > g_clearArmed) { g_clearArmed = t + 3.0; return util::notify("Press Clear List again to confirm"); }
            g_clearArmed = 0;
            const std::vector<Entry> entries = g_list;
            g_list.clear();
            save();
            g_restoring = true;  // switching them off must not record off entries back into the cleared list
            for (const Entry& e : entries) {
                Item* it = findItem(e.menu, e.key);
                if (it && it->b && *it->b) runToggle(e.menu, e.key);
            }
            g_restoring = false;  // back at their defaults, Remember Options drops their keys at its next flush
            util::notify("Remembered switches cleared");
            refresh();
        });
    };
    return g_menu;
}
}  // namespace remembered
}  // namespace ui
