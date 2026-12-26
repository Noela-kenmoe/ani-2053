#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

struct FileItem {
    std::string path;
    long long lines = 0;
};

bool ends_with(const std::string& s, const std::string& suffix) {
    return s.size() >= suffix.size() &&
           s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

std::string to_lower_ascii(std::string s) {
    for (char& ch : s) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return s;
}

bool has_src_segment(const std::string& path) {
    std::size_t start = 0;
    while (start < path.size()) {
        const std::size_t slash = path.find('/', start);
        const std::string seg = (slash == std::string::npos)
            ? path.substr(start)
            : path.substr(start, slash - start);
        if (seg == "src") {
            return true;
        }
        if (slash == std::string::npos) {
            break;
        }
        start = slash + 1;
    }
    return false;
}

bool is_source_file(const std::string& path) {
    if (has_src_segment(path)) {
        return true;
    }
    return ends_with(path, ".cpp") || ends_with(path, ".h") ||
           ends_with(path, ".hpp") || ends_with(path, ".inl");
}

} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<FileItem> files;
    files.reserve(static_cast<std::size_t>(std::max(0, n)));
    std::unordered_set<std::string> present_paths;
    present_paths.reserve(static_cast<std::size_t>(std::max(0, n)) * 2 + 1);

    std::unordered_map<std::string, long long> root_lines;
    bool has_example = false;
    std::vector<std::string> sources;

    std::string first_exe;
    bool found_exe = false;

    for (int i = 0; i < n; ++i) {
        FileItem item;
        std::cin >> item.path >> item.lines;

        present_paths.insert(item.path);

        const bool is_root = (item.path.find('/') == std::string::npos);
        if (is_root) {
            root_lines[item.path] = item.lines;
            if (!found_exe && ends_with(item.path, ".exe")) {
                found_exe = true;
                first_exe = item.path;
            }
        } else {
            const std::string prefix = "exemples/";
            if (item.path.compare(0, prefix.size(), prefix) == 0 &&
                item.path.size() > prefix.size()) {
                has_example = true;
            }
        }

        if (is_source_file(item.path)) {
            sources.push_back(item.path);
        }

        files.push_back(item);
    }

    int m = 0;
    std::cin >> m;

    std::vector<std::string> missing_needs;
    for (int i = 0; i < m; ++i) {
        std::string need;
        std::cin >> need;
        if (present_paths.find(need) == present_paths.end()) {
            missing_needs.push_back(need);
        }
    }

    // 1. PROGRAMME
    std::string prog_status = "MANQUE";
    std::string prog_line = "PROGRAMME MANQUE";
    if (found_exe) {
        const std::string lower_exe = to_lower_ascii(first_exe);
        if (first_exe == "a.exe" || lower_exe.find("debug") != std::string::npos) {
            prog_status = "DOUTEUX";
            prog_line = "PROGRAMME DOUTEUX " + first_exe;
        } else {
            prog_status = "OK";
            prog_line = "PROGRAMME OK " + first_exe;
        }
    }

    // 2. BESOINS
    const bool needs_ok = missing_needs.empty();

    // 3. EXEMPLE, MODE_D_EMPLOI, MANQUES, CONTACT
    const std::string example_status = has_example ? "OK" : "MANQUE";

    std::string manual_status = "MANQUE";
    const auto it_readme = root_lines.find("LISEZMOI.txt");
    if (it_readme != root_lines.end() && it_readme->second > 0) {
        manual_status = (it_readme->second > 11) ? "TROP_LONG" : "OK";
    }

    std::string lacks_status = "MANQUE";
    const auto it_lacks = root_lines.find("MANQUES.txt");
    if (it_lacks != root_lines.end() && it_lacks->second >= 1) {
        lacks_status = "OK";
    }

    std::string contact_status = "MANQUE";
    const auto it_contact = root_lines.find("CONTACT.txt");
    if (it_contact != root_lines.end() && it_contact->second >= 1) {
        contact_status = "OK";
    }

    // Affichage des 9 lignes demandées
    std::cout << prog_line << '\n';

    if (needs_ok) {
        std::cout << "BESOINS OK\n";
    } else {
        std::cout << "BESOINS MANQUE";
        for (const std::string& miss : missing_needs) {
            std::cout << ' ' << miss;
        }
        std::cout << '\n';
    }

    std::cout << "EXEMPLE " << example_status << '\n';
    std::cout << "MODE_D_EMPLOI " << manual_status << '\n';
    std::cout << "MANQUES " << lacks_status << '\n';
    std::cout << "CONTACT " << contact_status << '\n';

    std::cout << "SOURCES " << sources.size() << '\n';
    std::cout << "A_RETIRER";
    if (sources.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& src : sources) {
            std::cout << ' ' << src;
        }
    }
    std::cout << '\n';

    const bool deliverable =
        (prog_status == "OK") &&
        needs_ok &&
        (example_status == "OK") &&
        (manual_status == "OK") &&
        (lacks_status == "OK") &&
        (contact_status == "OK") &&
        sources.empty();

    std::cout << "VERDICT " << (deliverable ? "LIVRABLE" : "A_REPRENDRE") << '\n';

    return 0;
}
