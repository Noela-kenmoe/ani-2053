#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

struct FileEntry {
    std::string name;
    std::string location;
    long long lines = 0;
    int in_degree = 0;
    std::vector<int> includes;
};

struct LocationEntry {
    std::string name;
    long long lines = 0;
};

} 

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<FileEntry> files(static_cast<std::size_t>(n));
    std::unordered_map<std::string, int> name_to_index;
    name_to_index.reserve(static_cast<std::size_t>(n) * 2 + 1);

    std::vector<LocationEntry> locations;
    std::unordered_map<std::string, std::size_t> loc_to_index;
    loc_to_index.reserve(static_cast<std::size_t>(n) + 1);

    long long total_lines = 0;

    for (int i = 0; i < n; ++i) {
        FileEntry& f = files[static_cast<std::size_t>(i)];
        std::cin >> f.name >> f.location >> f.lines;

        name_to_index[f.name] = i;
        total_lines += f.lines;

        auto loc_it = loc_to_index.find(f.location);
        if (loc_it == loc_to_index.end()) {
            std::size_t idx = locations.size();
            loc_to_index[f.location] = idx;
            locations.push_back(LocationEntry{f.location, f.lines});
        } else {
            locations[loc_it->second].lines += f.lines;
        }
    }

    int m = 0;
    std::cin >> m;

    for (int i = 0; i < m; ++i) {
        std::string a_name;
        std::string b_name;
        std::cin >> a_name >> b_name;

        const int a = name_to_index.at(a_name);
        const int b = name_to_index.at(b_name);

        files[static_cast<std::size_t>(a)].includes.push_back(b);
        files[static_cast<std::size_t>(b)].in_degree += 1;
    }

    std::vector<int> entry_points;
    entry_points.reserve(static_cast<std::size_t>(n));
    long long entries_lines = 0;

    for (int i = 0; i < n; ++i) {
        if (files[static_cast<std::size_t>(i)].in_degree == 0) {
            entry_points.push_back(i);
            entries_lines += files[static_cast<std::size_t>(i)].lines;
        }
    }

    int best_entry = -1;
    long long best_avec = -1;

    for (int start : entry_points) {
        std::vector<unsigned char> visited(static_cast<std::size_t>(n), 0);
        std::queue<int> q;

        visited[static_cast<std::size_t>(start)] = 1;
        q.push(start);

        long long avec = 0;
        while (!q.empty()) {
            const int cur = q.front();
            q.pop();

            const FileEntry& cur_file = files[static_cast<std::size_t>(cur)];
            avec += cur_file.lines;

            for (int next : cur_file.includes) {
                if (!visited[static_cast<std::size_t>(next)]) {
                    visited[static_cast<std::size_t>(next)] = 1;
                    q.push(next);
                }
            }
        }

        const FileEntry& entry_file = files[static_cast<std::size_t>(start)];
        std::cout << entry_file.name << " SEUL " << entry_file.lines
                  << " AVEC " << avec << '\n';

        if (avec > best_avec) {
            best_avec = avec;
            best_entry = start;
        }
    }

    for (const LocationEntry& loc : locations) {
        std::cout << "LIEU " << loc.name << ' ' << loc.lines << '\n';
    }

    const long long hidden_lines = total_lines - entries_lines;
    const long long part = (best_entry == -1 || total_lines == 0)
        ? 0
        : (100LL * best_avec) / total_lines;

    std::cout << "TOTAL " << total_lines << '\n';
    std::cout << "ENTREES " << entries_lines << '\n';
    std::cout << "CACHEES " << hidden_lines << '\n';
    std::cout << "COMMENCER_PAR "
              << (best_entry == -1 ? "AUCUN" : files[static_cast<std::size_t>(best_entry)].name)
              << '\n';
    std::cout << "PART " << part << '\n';

    return 0;
}
 