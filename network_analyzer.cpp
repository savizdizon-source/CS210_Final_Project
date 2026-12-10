#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <list>
#include <stack>
#include <queue>
#include <unordered_map>
#include <set>
#include <memory>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Packet {
    string number, time, source, destination, protocol, info;
    int length = 0;
};
struct IPStats {
    long long sent = 0, received = 0, bytesSent = 0;
    set<string> destinations;
};
// Binary search tree: one node per distinct packet length.
struct Node {
    int length, count = 1;
    unique_ptr<Node> left, right;
    Node(int n) : length(n) {}
};
void insert(unique_ptr<Node>& root, int length) {
    auto* link = &root;
    while (*link) {
        if (length == (*link)->length) { ++(*link)->count; return; }
        link = length < (*link)->length ? &(*link)->left : &(*link)->right;
    }
    *link = make_unique<Node>(length);
}
void printTree(const Node* root) {
    if (!root) return;
    printTree(root->left.get());
    cout << root->length << " bytes: " << root->count << " packets\n";
    printTree(root->right.get());
}
// Handles quoted CSV fields, embedded commas and escaped double quotes.
bool splitCSV(const string& line, vector<string>& fields) {
    string field; bool quoted = false;
    fields.clear();
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            if (quoted && i + 1 < line.size() && line[i+1] == '"') {
                field += '"'; ++i;
            } else quoted = !quoted;
        } else if (c == ',' && !quoted) {
            fields.push_back(field); field.clear();
        } else if (c != '\r') field += c;
    }
    fields.push_back(field);
    return !quoted;
}
void printPacket(const Packet& p) {
    cout << p.number << " | " << p.time << " | " << p.source << " -> "
         << p.destination << " | " << p.protocol << " | " << p.length
         << " bytes | " << p.info << '\n';
}
int main(int argc, char* argv[]) {
    string filename = argc > 1 ? argv[1] : "network_traffic.csv";
    ifstream file(filename);
    if (!file) { cerr << "Cannot open " << filename << '\n'; return 1; }
    list<Packet> packets;
    queue<Packet> pending;
    stack<Packet> recent;
    unordered_map<string, IPStats> stats;
    unordered_map<string, set<string>> graph;
    unordered_map<string, int> protocols;
    set<string> blocked;
    unique_ptr<Node> tree;
    string line; vector<string> fields;
    if (!getline(file, line) || !splitCSV(line, fields)) {
        cerr << "Missing or invalid CSV header\n"; return 1;
    }
    if (!fields.empty() && fields[0].compare(0, 3, "\xEF\xBB\xBF") == 0)
        fields[0].erase(0, 3);
    unordered_map<string, size_t> columns;
    for (size_t i = 0; i < fields.size(); ++i) columns[fields[i]] = i;
    vector<string> required = {"No.", "Time", "Source", "Destination", "Protocol", "Length", "Info"};
    for (const auto& name : required) if (!columns.count(name)) {
        cerr << "Missing CSV column: " << name << '\n'; return 1;
    }
    size_t skipped = 0, width = fields.size();
    while (getline(file, line)) {
        if (!splitCSV(line, fields) || fields.size() != width) { ++skipped; continue; }
        auto get = [&](const string& name) { return fields[columns.at(name)]; };
        Packet p{get("No."), get("Time"), get("Source"), get("Destination"), get("Protocol"), get("Info"), 0};
        try {
            string s = get("Length"); size_t used;
            p.length = stoi(s, &used);
            if (used != s.size() || p.length < 0 || p.source.empty() || p.destination.empty()) {
                ++skipped; continue;
            }
        } catch (const exception&) { ++skipped; continue; }
        packets.push_back(p); pending.push(p);
    }
    long long totalBytes = 0;
    // FIFO processing builds the indexes and LIFO packet history.
    while (!pending.empty()) {
        Packet p = pending.front(); pending.pop();
        recent.push(p);
        ++stats[p.source].sent;
        stats[p.source].bytesSent += p.length;
        stats[p.source].destinations.insert(p.destination);
        ++stats[p.destination].received;
        graph[p.source].insert(p.destination);
        graph[p.destination];
        ++protocols[p.protocol]; totalBytes += p.length;
        insert(tree, p.length);
    }
    cout << "Loaded " << packets.size() << " packets; skipped " << skipped << " rows.\n";
    while (true) {
        cout << "\nNETWORK SECURITY ANALYZER\n"
             << "1. Summary\n2. All packets\n3. Recent packets\n4. Search address\n"
             << "5. Packet length tree\n6. Communication graph\n7. Traffic alerts\n"
             << "8. Add simulated block rule\n9. Remove block rule\n10. Firewall simulation\n0. Exit\nChoice: ";
        string choice; if (!getline(cin, choice) || choice == "0") break;
        if (choice == "1") {
            cout << "Packets: " << packets.size() << "\nBytes: " << totalBytes
                 << "\nUnique endpoints: " << stats.size() << '\n';
            for (const auto& entry : protocols) cout << entry.first << ": " << entry.second << '\n';
        } else if (choice == "2") {
            for (const auto& p : packets) printPacket(p);
        } else if (choice == "3") {
            auto copy = recent;
            for (int i = 0; i < 10 && !copy.empty(); ++i) { printPacket(copy.top()); copy.pop(); }
        } else if (choice == "4") {
            cout << "Address: "; string ip; getline(cin, ip);
            auto it = stats.find(ip);
            if (it == stats.end()) cout << "Address not found\n";
            else cout << "Sent: " << it->second.sent << "\nReceived: " << it->second.received
                      << "\nBytes sent: " << it->second.bytesSent << '\n';
        } else if (choice == "5") printTree(tree.get());
        else if (choice == "6") {
            for (const auto& entry : graph) {
                cout << entry.first << " -> ";
                for (const auto& dest : entry.second) cout << dest << ' ';
                cout << '\n';
            }
        } else if (choice == "7") {
            bool found = false;
            for (const auto& entry : stats) {
                if (entry.second.sent >= 100 || entry.second.destinations.size() >= 10) {
                    cout << "Review " << entry.first << ": " << entry.second.sent
                         << " sent packets, " << entry.second.destinations.size() << " distinct destinations\n";
                    found = true;
                }
            }
            if (!found) cout << "No threshold alerts\n";
            cout << "Heuristic only: 100 sent packets or 10 destinations per capture; not proof of attack.\n";
        } else if (choice == "8" || choice == "9") {
            cout << "Address: "; string ip; getline(cin, ip);
            if (ip.empty()) cout << "Empty address rejected\n";
            else if (choice == "8") { blocked.insert(ip); cout << "Block rule saved\n"; }
            else cout << (blocked.erase(ip) ? "Rule removed\n" : "Rule not found\n");
        } else if (choice == "10") {
            size_t denied = 0;
            for (const auto& p : packets) {
                if (blocked.count(p.source) || blocked.count(p.destination)) {
                    ++denied; cout << "BLOCK: "; printPacket(p);
                }
            }
            cout << "Simulated blocked: " << denied << "\nSimulated allowed: " << packets.size()-denied << '\n';
        } else cout << "Invalid choice\n";
    }
    return 0;
}
