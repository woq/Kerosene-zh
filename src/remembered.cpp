// Kerosene-zh - remembered switches: the "Remembered" (记忆) page, under Frequently Used on the main menu.
// Frequently Used remembers one-shot commands; this page remembers the switches (options) the user turned on.
// Every toggle turned on anywhere in the menu is recorded here (Kerosene\remembered.txt); with Menu Settings >
// Remember Mod Toggles on, the recorded switches are switched back on at the next start (once the player exists).
// Turning a recorded switch off keeps its entry, marked off: the page still lists it (select it to flip it
// back on), the list is just the switches that were turned on or off here, newest first, capped at kMax with
// the least recently used dropped from the back past it. Only entries left on are switched back on at the next
// start; entries left off stay off (turn one on again and it is back on for the next start too).
// Player / Weapons / Vehicle prefs still live in settings.ini as before (they migrate into this list once);
// a recorded switch that is already on is never flipped again, so the two never fight. Noclip, freecam, first
// person and Menu Settings' own switches are transient or already persisted, so they are not recorded.
#include "kerosene.h"

#include <algorithm>

namespace ui {
namespace remembered {
namespace {
constexpr size_t kMax = 15;  // total cap, most recently turned on kept (the back is dropped past it)
constexpr const char* kPrefsTitles[] = {"Player", "Weapons", "Vehicle Spawner", "Vehicle Options"};  // pages whose
                                                                                                   // switches settings.ini prefs record
struct Entry {
    int menu = -1;
    std::string title;  // source menu title: finds the page again if menu ids ever change
    std::string key;    // source row label, before translation
    bool on = true;     // left on (comes back next start) or left off (stays listed, stays off)
};
std::vector<Entry> g_list;
int g_menu = -1;
double g_clearArmed = 0;
bool g_pending = false;  // recorded switches waiting to be switched back on (see tick)
bool g_restoring = false;  // noteToggle stays out while tick() switches recorded switches back on and while
                           // Clear List switches them off: those flips are not uses, so they neither reorder
                           // the list nor record entries

std::wstring path() { return util::dataDir() + L"remembered.txt"; }

std::string clean(std::string s) {
    for (char& c : s) if (c == '|' || c == '\t' || c == '\r' || c == '\n') c = ' ';
    return util::trim(s);
}

bool excludedMenu(const std::string& title) {
    return title == "Menu Settings" || title == "Addon Settings" || title == "Remembered" || title == "Frequently Used";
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
                      "# Switches turned on or off here (up to 15, most recently used first); with Remember Mod Toggles on,\n"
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

// One-time migration: switches already on from the old settings.ini prefs (Player / Weapons / Vehicle) join the
// list, so this page is not empty on the first start after upgrading even though God Mode & co. came back.
void seed() {
    for (const char* t : kPrefsTitles) {
        const int id = findMenu(-1, t);
        if (id < 0) continue;
        populate(id);
        // Copy the keys first: nothing here rebuilds a page, but keep the iteration simple and safe.
        std::vector<std::string> on;
        for (const Item& row : get(id).items)
            if (row.type == Type::Toggle && row.b && *row.b && row.badge != Badge::NA && row.remember && !excludedKey(row.key))
                on.push_back(row.key);
        for (const std::string& k : on) noteEntry(id, k, true);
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
        // The on/off field: written by save() now; an old file has none (the old layout kept a switch recorded
        // after it was switched off, so its last state is only in the prefs for the prefs-backed pages -
        // loadPrefs has already set those bools - and assumed on elsewhere).
        bool on = true;
        if (p.size() >= 4) on = clean(p[3]) != "0";
        else {
            bool prefsPage = false;
            for (const char* t : kPrefsTitles) if (get(id).title == t) prefsPage = true;
            if (prefsPage) {
                const Item* it = findItem(id, key);
                on = it && it->b && *it->b;
            }
        }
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
    if (g_restoring) return;  // the launch restore flipping a switch on is not a use: the order stays as loaded
    if (noteEntry(menu, key, on)) save();  // on or off: listed most recently used first, state recorded
}

void clearAll() {
    g_list.clear();
    save();  // always: the file may still hold lines this load dropped as stale
}

void applyOnLaunch() {
    // Queued, not flipped here: uiMain runs this before the player ped exists, and a switch's onChange may
    // touch that ped. tick() does it on the first frame there is one (as the toggles' own ticks would).
    g_pending = ui::settings.rememberMods;
}

void tick() {
    if (!g_pending) return;
    if (!game::me().valid()) return;
    g_pending = false;
    if (!ui::settings.rememberMods || g_list.empty()) return;
    const std::vector<Entry> entries = g_list;  // most recently used first, the order they come back in
    g_restoring = true;  // these flips must not reorder entries or change their recorded state
    int restored = 0;
    for (const Entry& e : entries) {
        if (!e.on) continue;  // left off at quit: listed, but stays off - only what was left on comes back
        Item* it = findItem(e.menu, e.key);
        if (!it || !it->b || *it->b) continue;  // already on (settings.ini prefs): never flip it back off
        bool* slot = it->b;
        if (runToggle(e.menu, e.key) && *slot) ++restored;
    }
    g_restoring = false;
    if (restored > 0) util::log("remembered: %d switches restored", restored);
}

int buildMenu() {
    g_menu = create("Remembered");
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
            m.info("No remembered switches yet", "Switches you turn on or off collect here (up to 15, most recently used first), on or off. With Menu Settings > Remember Mod Toggles on, "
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
            g_restoring = false;
            if (ui::settings.rememberMods) {  // keep the settings.ini prefs in step: off now, off next launch
                player::savePrefs();
                weapons::savePrefs();
                vehicles::savePrefs();
            }
            util::notify("Remembered switches cleared");
            refresh();
        });
    };
    return g_menu;
}
}  // namespace remembered
}  // namespace ui
