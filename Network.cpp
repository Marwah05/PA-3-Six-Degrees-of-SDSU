#include "Network.h"
#include <iostream>

// ===================== GIVEN HELPERS (do not change) =====================

// Reads the next line that is not blank.
// Spaces at the start of the line are removed.
// Returns false when the file has no more lines.
bool Network::nextLine(std::ifstream& in, std::string& line) {
    std::string raw;
    while (std::getline(in, raw)) {
        int start = 0;
        while (start < (int)raw.size() && (raw[start] == ' ' || raw[start] == '\t')) {
            start++;
        }
        line = raw.substr(start);
        // Files saved on Windows can end each line with an extra '\r'.
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line = line.substr(0, line.size() - 1);
        }
        if (!line.empty()) {
            return true;
        }
    }
    return false;
}

// Splits a line at its first space.
// splitFirst("FRIENDS Ava Ben", first, rest) gives first = "FRIENDS", rest = "Ava Ben".
// If there is no space, rest is "".
void Network::splitFirst(const std::string& line, std::string& first, std::string& rest) const {
    int space = (int)line.find(' ');
    if (space < 0) {
        first = line;
        rest = "";
        return;
    }
    first = line.substr(0, space);
    rest = line.substr(space + 1);
}

// made to conver lowercase and upper case to the same so that
// Ava = AVA = AvA = aVA etc.
static std::string toLower(const std::string& s) {
    std::string out = s;
    for (int i = 0; i < (int)out.size(); i++) {
        out[i] = (char)std::tolower((unsigned char)out[i]);
    }
    return out;
}

// The vertex number for name, or -1 if name is not in the network.
// Uses count and at, not [], because [] would ADD name if it is missing.
int Network::indexOf(const std::string& name) const {
    std::string key = toLower(name);
    if (index_.count(key) == 0) {
        return -1;
    }
    return index_.at(key);
}

// ===================== SETUP =====================

// TODO 6: make people_ an array of MAX_PEOPLE pointers, all nullptr.
// graph_ needs room for MAX_PEOPLE vertices.
Network::Network() : people_(nullptr), graph_(MAX_PEOPLE) {
    people_ = new Person*[MAX_PEOPLE];
    for (int i = 0; i < MAX_PEOPLE; i++) {
        people_[i] = nullptr;
    }
}

// TODO 7: free every Person and the people_ array.
// (graph_ and index_ clean up after themselves.)
Network::~Network() {
    for (int i = 0; i < MAX_PEOPLE; i++) {
        delete people_[i];
    }
    delete[] people_;
}

// TODO 8: open the network file and build the network.
//   The file has two kinds of lines:
//     PERSON <name> <bio>     name is one word. bio is the rest of the line.
//     FRIENDS <name> <name>
//   - If the file will not open, print exactly:
//       Error: could not open file <fileName>
//   - For PERSON: if the name is already in the network, print exactly:
//       Error: <name> is listed twice.
//     Otherwise add a vertex, make the Person, and store name -> vertex in index_.
//   - For FRIENDS: if either name is not in the network, print exactly:
//       Error: <name> is not in the network.
//     If the friendship is to yourself or is listed twice, print exactly:
//       Error: bad friendship <name> <name>.
//   - Any other line: print exactly:
//       Error: unknown line: <line>
//   - Return false right after printing any error. Return true at the end.
bool Network::load(const std::string& fileName) {
    std::ifstream in(fileName);
    if (!in.is_open()) {
        std::cout << "Error: could not open file " << fileName << std::endl;
        return false;
    }

    std::string line;
    while (nextLine(in, line)) {
        std::string kind;
        std::string rest;
        splitFirst(line, kind, rest);

        if (kind == "PERSON") {
            std::string name;
            std::string bio;
            splitFirst(rest, name, bio);
            if (name.empty()) {
                std::cout << "Error: unknown line: " << line << std::endl;
                return false;
            }
            std::string key = toLower(name);
            if (index_.count(key) > 0) {
                std::cout << "Error: " << name << " is listed twice." << std::endl;
                return false;
            }
            int v = graph_.addVertex();
            if (v < 0) {
                return false;
            }
            people_[v]= new Person(name, bio);
            index_[name] = v;
        } else if (kind == "FRIENDS") {
            std::string nameA;
            std::string nameB;
            splitFirst(rest, nameA, nameB);

            int a = indexOf(nameA);
            if (a < 0) {
                std::cout << "Error: " << nameA << " is not in the network." << std::endl;
                return false;
            }
            int b = indexOf(nameB);
            if (b < 0) {
                std::cout << "Error: " << nameB << " is not in the network." << std::endl;
                return false;
            }
            if (!graph_.addEdge(a, b)) {
                std::cout << "Error: bad friendship " << nameA << " " << nameB << "." << std::endl;
                return false;
            }
        } else {
            std::cout << "Error: unknown line: " << line << std::endl;
            return false;
        }
    }
    return true;
}

// ===================== SEARCHING =====================

// TODO 9: breadth-first search from start.
//   When it finishes:
//     dist[v]   is the fewest friendships from start to v, or -1 if v cannot be reached.
//     parent[v] is the vertex BFS came from to reach v, or -1 for start and unreached vertices.
//   - Use Queue<int>. enqueue(new int(v)). Every pointer you dequeue, you delete.
//   - Visit neighbors in the order neighbors() gives them.
void Network::bfs(int start, int* parent, int* dist) const {
    int n = graph_.numVertices();
    for (int i = 0; i < n; i++) {
        dist[i] = -1;
        parent[i] = -1;
    }
    Queue<int> q;
    dist[start] = 0;
    q.enqueue(new int(start));

    while (!q.isEmpty()) {
        int* ptr = q.dequeue();
        int u = *ptr;
        delete ptr;

        for (Node<int>* current = graph_.neighbors(u); current != nullptr; current = current->next) {
            int v = *(current->data);
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                parent[v] = u;
                q.enqueue(new int(v));
            }
        }
    }
}

// TODO 10: print how a and b are connected.
//   - If a name is not in the network, print exactly (check a first):
//       Error: <name> is not in the network.
//   - If a and b are the same person, print exactly:
//       That is the same person.
//   - If there is no path, print exactly:
//       <a> and <b> are not connected.
//   - Otherwise print exactly two lines:
//       Degrees of separation: <d>
//       Path: <a> -> <name> -> ... -> <b>
//   Hint: parent[] walks the path BACKWARD, from b to a.
void Network::degreesOfSeparation(const std::string& a, const std::string& b) const {
    int start = indexOf(a);
    if (start < 0) {
        std::cout << "Error: " << a << " is not in the network." << std::endl;
        return;
    }
    int goal = indexOf(b);
    if (goal < 0) {
        std::cout << "Error: " << b << " is not in the network." << std::endl;
        return;
    }
    if (start == goal) {
        std::cout << "That is the same person." << std::endl;
        return;
    }

    int n = graph_.numVertices();
    int* parent = new int[n];
    int* dist = new int[n];
    bfs(start, parent, dist);

    if (dist[goal] < 0) {
        std::cout << a << " and " << b << " are not connected." << std::endl;
    } else {
        int steps = dist[goal];
        int* path = new int[steps + 1];
        int current = goal;
        for (int i = steps; i >= 0; i--) {
            path[i] = current;
            current = parent[current];
        }

        std::cout << "Degrees of separation: " << steps << std::endl;
        std::cout << "Path: ";
        for (int i = 0; i <= steps; i++) {
            std::cout << people_[path[i]]->getName();
            if (i < steps) {
                std::cout << " -> ";
            }
        }
        std::cout << std::endl;

        delete[] path;
    }
    delete[] parent;
    delete[] dist;
}

// TODO 11: suggest new friends for name: friends of friends who are not
// already friends with name, and are not name.
//   - If name is not in the network, print exactly:
//       Error: <name> is not in the network.
//   - Otherwise print:
//       Friend suggestions for <name>:
//     then one line per suggestion, in vertex order (the order people appear in the file):
//         <suggestion> (<k> mutual)
//     where k is how many friends they share with name.
//     If there are none, print:
//         (none)
void Network::suggestFriends(const std::string& name) const {
    int person = indexOf(name);
    if (person < 0) {
        std::cout << "Error: " << name << " is not in the network." << std::endl;
        return;
    }

    int n = graph_.numVertices();
    bool* isDirectFriend = new bool[n];
    int* mutualCount = new int[n];
    for (int i = 0; i < n; i++) {
        isDirectFriend[i] = false;
        mutualCount[i] = 0;
    }
        for (Node<int>* current = graph_.neighbors(person); current != nullptr; current = current->next) {
            isDirectFriend[*(current->data)] = true;
        }

        for (Node<int>* current = graph_.neighbors(person); current != nullptr; current = current->next) {
            int friendVertex = *(current->data);
            for (Node<int>* fof = graph_.neighbors(friendVertex); fof != nullptr; fof = fof->next) {
                int candidate = *(fof->data);
                if (candidate != person && !isDirectFriend[candidate]) {
                    mutualCount[candidate]++;
                }
            }
        }

        std::cout << "Friend suggestions for " << name << ":" << std::endl;
        bool foundAny = false;
        for (int v = 0; v < n; v++) {
            if (mutualCount[v] > 0) {
                std::cout << "  " << people_[v]->getName() << " (" << mutualCount[v] << " mutual)" << std::endl;
                foundAny = true;
            }
        }
        if (!foundAny) {
            std::cout << "  (none)" << std::endl;
        }

        delete[] isDirectFriend;
        delete[] mutualCount;
    }

// ===================== GROUPS =====================

// TODO 12: depth-first search. Give v and everyone reachable from v the same groupNumber.
//   - Must be recursive.
//   - group[w] is 0 if w has not been given a group yet.
void Network::markGroup(int v, int* group, int groupNumber) const {
    group[v] = groupNumber;
    for (Node<int>* current = graph_.neighbors(v); current != nullptr; current = current->next) {
        int w = *(current->data);
        if (group[w] == 0) {
            markGroup(w, group, groupNumber);
        }
    }
}

// TODO 13: print every friend group.
//   - Groups are numbered 1, 2, 3, ... Start a new group at the first person,
//     in vertex order, who does not have a group yet.
//   - Print exactly:
//       Friend groups: <count>
//     then one line per group:
//       Group <g> (<size>): <name>, <name>, ...
//     with names in vertex order.
void Network::friendGroups() const {
    int n = graph_.numVertices();
    int* group = new int[n];
    for (int i = 0; i < n; i++) {
        group[i] = 0;
    }

    int groupCount = 0;
    for (int v = 0; v < n; v++) {
        if (group[v] == 0) {
            groupCount++;
            markGroup(v, group, groupCount);
        }
    }

    std::cout << "Friend groups: " << groupCount << std::endl;
    for (int g = 1; g <= groupCount; g++) {
        int size = 0;
        for (int v = 0; v < n; v++) {
            if (group[v] == g) {
                size++;
            }
        }

        std::cout << "Group " << g << " (" << size << "): ";
        bool printedFirst = false;
        for (int v = 0; v < n; v++) {
            if (group[v] == g) {
                if (printedFirst) {
                    std::cout << ", ";
                }
                std::cout << people_[v]->getName();
                printedFirst = true;
            }
        }
        std::cout << std::endl;
    }
    delete[] group;
}

// ===================== STATS =====================

// GIVEN. Uses your Graph.
void Network::printStats() const {
    int n = graph_.numVertices();
    std::cout << "People: " << n << std::endl;
    std::cout << "Friendships: " << graph_.numEdges() << std::endl;
    int best = -1;
    for (int v = 0; v < n; v++) {
        if (best == -1 || graph_.degree(v) > graph_.degree(best)) {
            best = v;
        }
    }
    if (best != -1) {
        std::cout << "Most friends: " << *people_[best] << " with " << graph_.degree(best) << std::endl;
    }
    std::cout << "Names in index: " << index_.size() << std::endl;
}

// EXTRA CREDIT. Replace the line below. See the assignment PDF, Section 9.
void Network::hashReport() const {
    int n = graph_.numVertices();
    int buckets = (int)index_.bucket_count();

    std::cout << "Names: " << index_.size() << std::endl;
    std::cout << "Buckets: " << buckets << std::endl;
    std::cout << "Load factor: " << index_.load_factor() << std::endl;

    int longest = 0;
    for (int b = 0; b < buckets; b++) {
        int size = (int)index_.bucket_size(b);
        if (size == 0) {
            continue;   // only print buckets that are not empty
        }
        if (size > longest) {
            longest = size;
        }
        std::cout << "Bucket " << b << ": ";
        for (int i = 0; i < size; i++) {
            std::cout << "#";
        }
        // Names in vertex order: walk the people and keep the ones that hash to bucket b.
        for (int v = 0; v < n; v++) {
            std::string name = people_[v]->getName();
            std::string key =toLower(name);
            if (index_.count(key) > 0 && (int)index_.bucket(key) == b) {
                std::cout << " " << name;
            }
        }
        std::cout << std::endl;
    }
    std::cout << "Longest chain: " << longest << std::endl;
}
