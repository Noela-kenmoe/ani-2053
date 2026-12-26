#include <iostream>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

struct Link {
    int src_node = -1;
    std::string src_port;
    int dst_node = -1;
    std::string dst_port;
    bool type_fault = false;
};

struct NodeData {
    std::string name;
    std::unordered_map<std::string, std::string> inputs;
    std::unordered_map<std::string, std::string> outputs;
};

struct PairHash {
    std::size_t operator()(const std::pair<int, std::string>& p) const noexcept {
        const std::size_t h1 = std::hash<int>{}(p.first);
        const std::size_t h2 = std::hash<std::string>{}(p.second);
        return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
    }
};

bool has_path(int start, int target, const std::vector<Link>& links, int num_nodes) {
    if (start == target) {
        return true;
    }
    std::vector<std::vector<int>> adj(static_cast<std::size_t>(num_nodes));
    for (const Link& lk : links) {
        adj[static_cast<std::size_t>(lk.src_node)].push_back(lk.dst_node);
    }

    std::vector<unsigned char> visited(static_cast<std::size_t>(num_nodes), 0);
    std::queue<int> q;
    visited[static_cast<std::size_t>(start)] = 1;
    q.push(start);

    while (!q.empty()) {
        const int cur = q.front();
        q.pop();
        for (int nxt : adj[static_cast<std::size_t>(cur)]) {
            if (nxt == target) {
                return true;
            }
            if (!visited[static_cast<std::size_t>(nxt)]) {
                visited[static_cast<std::size_t>(nxt)] = 1;
                q.push(nxt);
            }
        }
    }
    return false;
}

} 

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string policy;
    if (!(std::cin >> policy)) {
        return 0;
    }

    std::vector<NodeData> nodes;
    std::unordered_map<std::string, int> node_index;
    std::set<std::pair<std::string, std::string>> conversions;
    std::unordered_map<std::pair<int, std::string>, Link, PairHash> active_links;
    std::string line;
    std::getline(std::cin, line); 

    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string cmd;
        if (!(iss >> cmd)) {
            continue;
        }

        if (cmd == "NOEUD") {
            std::string name;
            if (iss >> name && node_index.find(name) == node_index.end()) {
                const int idx = static_cast<int>(nodes.size());
                node_index[name] = idx;
                nodes.push_back(NodeData{name, {}, {}});
            }
        } else if (cmd == "ENTREE") {
            std::string node_name, port, type;
            if (iss >> node_name >> port >> type) {
                const auto it = node_index.find(node_name);
                if (it != node_index.end()) {
                    nodes[static_cast<std::size_t>(it->second)].inputs[port] = type;
                }
            }
        } else if (cmd == "SORTIE") {
            std::string node_name, port, type;
            if (iss >> node_name >> port >> type) {
                const auto it = node_index.find(node_name);
                if (it != node_index.end()) {
                    nodes[static_cast<std::size_t>(it->second)].outputs[port] = type;
                }
            }
        } else if (cmd == "CONVERSION") {
            std::string from_t, to_t;
            if (iss >> from_t >> to_t) {
                conversions.insert({from_t, to_t});
            }
        } else if (cmd == "LIER") {
            std::string a_name, out_port, b_name, in_port;
            iss >> a_name >> out_port >> b_name >> in_port;

            const std::string prefix = "LIER " + a_name + " " + out_port + " " + b_name + " " + in_port;

            const auto it_a = node_index.find(a_name);
            const auto it_b = node_index.find(b_name);
            if (it_a == node_index.end() || it_b == node_index.end()) {
                std::cout << prefix << " REFUSE NOEUD_INCONNU\n";
                continue;
            }

            const int a = it_a->second;
            const int b = it_b->second;
            if (a == b) {
                std::cout << prefix << " REFUSE MEME_NOEUD\n";
                continue;
            }

            const NodeData& na = nodes[static_cast<std::size_t>(a)];
            const NodeData& nb = nodes[static_cast<std::size_t>(b)];

            const auto it_out = na.outputs.find(out_port);
            const auto it_in = nb.inputs.find(in_port);

            if (it_out == na.outputs.end() || it_in == nb.inputs.end()) {
                const bool out_is_input_of_a = (na.inputs.find(out_port) != na.inputs.end());
                const bool in_is_output_of_b = (nb.outputs.find(in_port) != nb.outputs.end());
                if (out_is_input_of_a || in_is_output_of_b) {
                    std::cout << prefix << " REFUSE SENS\n";
                } else {
                    std::cout << prefix << " REFUSE PRISE_INCONNUE\n";
                }
                continue;
            }
            const std::string& out_type = it_out->second;
            const std::string& in_type = it_in->second;
            const bool compatible =
                (out_type == in_type) ||
                (conversions.find({out_type, in_type}) != conversions.end());
            const bool type_fault = !compatible;

            if (type_fault && policy == "EMPECHER") {
                std::cout << prefix << " REFUSE TYPE\n";
                continue;
            }
            std::vector<Link> current_links;
            current_links.reserve(active_links.size());
            for (const auto& kv : active_links) {
                current_links.push_back(kv.second);
            }

            if (has_path(b, a, current_links, static_cast<int>(nodes.size()))) {
                std::cout << prefix << " REFUSE BOUCLE\n";
                continue;
            }

            const std::pair<int, std::string> dst_key{b, in_port};
            const bool replaced = (active_links.find(dst_key) != active_links.end());

            active_links[dst_key] = Link{a, out_port, b, in_port, type_fault};

            const std::string verdict = (type_fault && policy == "SIGNALER") ? "ROUGE" : "ACCEPTE";
            std::cout << prefix << ' ' << verdict;
            if (replaced) {
                std::cout << " REMPLACE";
            }
            std::cout << '\n';
        }
    }

    long long fault_count = 0;
    for (const auto& kv : active_links) {
        if (kv.second.type_fault) {
            ++fault_count;
        }
    }

    const std::size_t link_count = active_links.size();
    const long long signaled_count = (policy == "SIGNALER") ? fault_count : 0;

    std::cout << "LIENS " << link_count << '\n';
    std::cout << "FAUTIFS " << fault_count << '\n';
    std::cout << "SIGNALES " << signaled_count << '\n';

    const std::size_t n = nodes.size();
    if (n == 0) {
        std::cout << "ORDRE AUCUN\n";
    } else {
        std::vector<std::vector<int>> deps(n);
        for (const auto& kv : active_links) {
            const Link& lk = kv.second;
            deps[static_cast<std::size_t>(lk.dst_node)].push_back(lk.src_node);
        }

        std::vector<unsigned char> emitted(n, 0);
        std::vector<int> order;
        order.reserve(n);

        while (order.size() < n) {
            bool progressed = false;
            for (std::size_t i = 0; i < n; ++i) {
                if (emitted[i]) {
                    continue;
                }
                bool ready = true;
                for (int src : deps[i]) {
                    if (static_cast<std::size_t>(src) != i &&
                        !emitted[static_cast<std::size_t>(src)]) {
                        ready = false;
                        break;
                    }
                }
                if (ready) {
                    emitted[i] = 1;
                    order.push_back(static_cast<int>(i));
                    progressed = true;
                }
            }
            if (!progressed) {
                for (std::size_t i = 0; i < n; ++i) {
                    if (!emitted[i]) {
                        emitted[i] = 1;
                        order.push_back(static_cast<int>(i));
                        break;
                    }
                }
            }
        }

        std::cout << "ORDRE";
        for (int idx : order) {
            std::cout << ' ' << nodes[static_cast<std::size_t>(idx)].name;
        }
        std::cout << '\n';
    }

    std::cout << "EXECUTION " << (fault_count > 0 ? "ECHEC" : "OK") << '\n';

    return 0;
}
