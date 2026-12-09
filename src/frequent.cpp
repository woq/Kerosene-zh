// Kerosene - frequently used commands: the "Frequently Used" (常用) page, first on the main menu.
// Counts single-step menu actions and toggles, keeps the ten most used in Kerosene\frequent.txt and
// runs them straight from this page. Multi-step commands are deliberately left out: rows that open a
// text box or another page, and actions that depend on a slider/list on their own page (for example
// Cash & Bank > Set Cash depends on Cash Amount).
#include "kerosene.h"

#include <algorithm>
#include <cstring>

namespace ui {
namespace frequent {
namespace {
constexpr int kMax = 10;
struct Entry {
    int menu = -1;
    std::string title;  // source menu title: finds the page again if menu ids ever change
    std::string key;    // source row label, before translation
    int count = 0;
};
std::vector<Entry> g_list;
int g_menu = -1;
double g_clearArmed = 0;

std::wstring path() { return util::dataDir() + L"frequent.txt"; }

std::string clean(std::string s) {
    for (char& c : s) if (c == '|' || c == '\t' || c == '\r' || c == '\n') c = ' ';
    return util::trim(s);
}

void sortAndTrim() {
    std::stable_sort(g_list.begin(), g_list.end(), [](const Entry& a, const Entry& b) { return a.count > b.count; });
    if (g_list.size() > kMax) g_list.resize(kMax);
}

void save() {
    std::string out = "# Kerosene frequently used commands: menu-id|uses|menu title|English row label.\n"
                      "# Ten most-used single commands. Remove a line to forget it; edit a count to reorder.\n";
    for (const Entry& e : g_list)
        out += util::fmt("%d|%d|%s|%s\n", e.menu, e.count, e.title.c_str(), e.key.c_str());
    if (!util::writeFile(path(), out)) util::notify("Couldn't save frequent.txt");
}

int findMenu(int id, const std::string& title) {
    if (id >= 0 && id < menuCount() && get(id).title == title) return id;
    for (int i = 0; i < menuCount(); ++i)
        if (get(i).title == title) return i;
    return -1;
}
}  // namespace

void load() {
    g_list.clear();
    for (const std::string& raw : util::readLines(path())) {
        const std::string line = util::trim(raw);
        if (line.empty() || line[0] == '#') continue;
        const std::vector<std::string> p = util::split(line, '|');
        if (p.size() < 4) continue;
        Entry e;
        e.menu = atoi(p[0].c_str());
        e.count = std::max(1, atoi(p[1].c_str()));
        e.title = clean(p[2]);
        e.key = clean(p[3]);
        if (e.key.empty()) continue;
        const int id = findMenu(e.menu, e.title);
        if (id < 0) continue;  // a page removed from this build
        e.menu = id;
        bool dup = false;
        for (const Entry& have : g_list)
            if (have.menu == id && have.key == e.key) { dup = true; break; }
        if (!dup) g_list.push_back(e);
    }
    sortAndTrim();
    util::log("frequent: %zu commands loaded", g_list.size());
}

void note(int menu, const Item& it, bool dialog) {
    if (dialog || menu < 0 || menu >= menuCount() || menu == g_menu) return;
    if (it.key.empty() || it.badge == Badge::NA) return;
    if (it.type != Type::Action && it.type != Type::Toggle) return;
    // "..." opens a text box; "Set/Add/Give/Apply ..." uses a value picked on the page (e.g. Set Cash),
    // so neither is a single command. Plain actions and toggles stay eligible.
    if (it.key.size() >= 3 && it.key.compare(it.key.size() - 3, 3, "...") == 0) return;
    static const char* kPickedValue[] = {"Set ", "Add ", "Give ", "Apply "};
    bool picked = false;
    for (const char* p : kPickedValue)
        if (it.key.compare(0, strlen(p), p) == 0) { picked = true; break; }
    if (picked && it.type == Type::Action)
        for (const Item& row : get(menu).items)
            if (row.type == Type::Int || row.type == Type::Float || row.type == Type::List) return;

    auto found = std::find_if(g_list.begin(), g_list.end(), [&](const Entry& e) {
        return e.menu == menu && e.key == it.key;
    });
    if (found == g_list.end()) g_list.insert(g_list.begin(), {menu, get(menu).title, it.key, 1});  // newest wins a tie
    else ++found->count;
    sortAndTrim();
    save();
}

int buildMenu() {
    g_menu = create("Frequently Used");
    get(g_menu).rebuild = [](Menu& m) {
        if (g_list.empty())
            m.info("Nothing remembered yet",
                   "Use any menu action or toggle: your ten most-used single commands collect here, ready in one click.");
        else {
            for (size_t i = 0; i < g_list.size(); ++i) {
                const int idx = int(i);
                m.action(g_list[i].key, "Runs this command straight away.", [idx] {
                    if (idx < int(g_list.size()) && !runCommand(g_list[size_t(idx)].menu, g_list[size_t(idx)].key))
                        util::notify("That command is not available any more");
                    refresh();
                }).val([idx] {
                    return idx < int(g_list.size()) ? util::fmt("%d times", g_list[size_t(idx)].count) : std::string();
                });
            }
        }
        m.action("Clear List", "Forget every remembered command. Press again to confirm.", [] {
            const double t = util::now();
            if (t > g_clearArmed) { g_clearArmed = t + 3.0; return util::notify("Press Clear List again to confirm"); }
            g_clearArmed = 0;
            g_list.clear();
            save();
            util::notify("Frequently used list cleared");
            refresh();
        });
    };
    return g_menu;
}
}  // namespace frequent
}  // namespace ui
