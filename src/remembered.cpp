// Kerosene-zh - remembered switches: the "Remembered" (记忆) page, under Frequently Used on the main menu.
// Frequently Used remembers one-shot commands; this page remembers the switches (options) the user turned on.
// Every toggle turned on anywhere in the menu is recorded here (Kerosene\remembered.txt); with Menu Settings >
// Remember Mod Toggles on, the recorded switches are switched back on at the next start (once the player exists).
// Turning a recorded switch off does NOT forget it: these are the user's commonly used switches, so off only
// turns it off for this session - Clear List (or Turn Everything Off) is what forgets them for good. The list
// is capped (kMax, least recently turned on dropped first), so keeping off switches cannot grow it without
// bound. This page lists every recorded switch, on or off - select one to flip it. Player / Weapons / Vehicle
// prefs still live in settings.ini as before (they migrate into this list once); a recorded switch that is
// already on is never flipped again, so the two never fight. Noclip, freecam, first person and Menu Settings'
// own switches are transient or already persisted, so they are not recorded.
#include "kerosene.h"

namespace ui {
namespace remembered {
namespace {
constexpr size_t kMax = 15;  // total cap: off switches stay recorded, so this bounds the list (LRU dropped)
struct Entry {
    int menu = -1;
    std::string title;  // source menu title: finds the page again if menu ids ever change
    std::string key;    // source row label, before translation
};
std::vector<Entry> g_list;
int g_menu = -1;
double g_clearArmed = 0;
bool g_pending = false;  // recorded switches waiting to be switched back on (see tick)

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
    std::string out = "# Kerosene-zh remembered switches: menu-id|menu title|English row label.\n"
                      "# Switches you turned on (up to 15, most recently used kept); with Remember Mod Toggles on they\n"
                      "# come back next start, even if you switched one off before quitting.\n"
                      "# Remove a line to forget that switch.\n";
    for (const Entry& e : g_list)
        out += util::fmt("%d|%s|%s\n", e.menu, e.title.c_str(), e.key.c_str());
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
    if (m.items.empty() && m.rebuild) m.rebuild(m);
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
    return it && it->badge != Badge::NA;
}

// True when the list changed (so the caller saves): a new switch, or an existing one turned back on, which
// moves to the back as most recently used. The front (least recently turned on) is dropped past kMax.
bool addEntry(int menu, std::string key) {
    for (size_t i = 0; i < g_list.size(); ++i) {
        if (g_list[i].menu != menu || g_list[i].key != key) continue;
        if (i + 1 == g_list.size()) return false;  // already the most recent
        Entry e = g_list[i];
        g_list.erase(g_list.begin() + int(i));
        g_list.push_back(std::move(e));
        return true;
    }
    g_list.push_back({menu, get(menu).title, std::move(key)});
    while (g_list.size() > kMax) g_list.erase(g_list.begin());
    return true;
}

// One-time migration: switches already on from the old settings.ini prefs (Player / Weapons / Vehicle) join the
// list, so this page is not empty on the first start after upgrading even though God Mode & co. came back.
void seed() {
    static const char* const kTitles[] = {"Player", "Weapons", "Vehicle Spawner", "Vehicle Options"};
    for (const char* t : kTitles) {
        const int id = findMenu(-1, t);
        if (id < 0) continue;
        populate(id);
        // Copy the keys first: nothing here rebuilds a page, but keep the iteration simple and safe.
        std::vector<std::string> on;
        for (const Item& row : get(id).items)
            if (row.type == Type::Toggle && row.b && *row.b && row.badge != Badge::NA && !excludedKey(row.key))
                on.push_back(row.key);
        for (const std::string& k : on) addEntry(id, k);
    }
}
}  // namespace

int menuId() { return g_menu; }

void load() {
    g_list.clear();
    for (const std::string& raw : util::readLines(path())) {
        const std::string line = util::trim(raw);
        if (line.empty() || line[0] == '#') continue;
        const std::vector<std::string> p = util::split(line, '|');
        if (p.size() < 3) continue;
        const int id = findMenu(atoi(p[0].c_str()), clean(p[1]));
        const std::string key = clean(p[2]);
        if (id < 0 || key.empty() || !usable(id, key)) continue;  // a page/switch removed from this build
        addEntry(id, key);
    }
    if (g_list.empty()) {
        seed();
        if (!g_list.empty()) save();
    }
    util::log("remembered: %zu switches remembered", g_list.size());
}

void noteToggle(int menu, const std::string& key, bool on) {
    if (menu < 0 || menu >= menuCount() || menu == g_menu || key.empty()) return;
    if (excludedMenu(get(menu).title) || excludedKey(key)) return;
    if (!on) return;  // off keeps the entry: a commonly used switch only turned off for now still comes
                      // back next start (with Remember Mod Toggles on). Clear List forgets for good.
    if (addEntry(menu, key)) save();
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
    const std::vector<Entry> entries = g_list;  // flipping a switch on records it again (moves it to most
                                                // recent in g_list); iterating the copy keeps that harmless
    int restored = 0;
    for (const Entry& e : entries) {
        Item* it = findItem(e.menu, e.key);
        if (!it || !it->b || *it->b) continue;  // already on (settings.ini prefs): never flip it back off
        bool* slot = it->b;
        if (runToggle(e.menu, e.key) && *slot) ++restored;
    }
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
            if (!it || !it->b) continue;  // every recorded switch, on or off: off stays listed (and recorded)
            bool dup = false;
            for (bool* s : seen) if (s == it->b) dup = true;
            if (dup) continue;
            seen.push_back(it->b);
            rows.push_back({e.menu, e.key});
        }
        if (rows.empty())
            m.info("No remembered switches yet", "Switches you turn on collect here (up to 15, most recently used kept), and with Menu Settings > Remember Mod Toggles on, "
                                                  "come back on the next start - even if you switch one off before quitting. Switching one off here only turns it off for now; "
                                                  "Clear List is what forgets them. Noclip, freecam, first person and Menu Settings switches aren't remembered.");
        else {
            for (const Row& r : rows) {
                const int menu = r.menu;
                const std::string key = r.key;
                m.action(key, "Select to switch it on or off. Switching it off keeps it remembered for the next start.", [menu, key] {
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
            for (const Entry& e : entries) {
                Item* it = findItem(e.menu, e.key);
                if (it && it->b && *it->b) runToggle(e.menu, e.key);  // switching off keeps entries, so the cleared list stays cleared
            }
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
