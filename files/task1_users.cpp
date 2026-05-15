#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <algorithm>

class Group;

class User {
public:
    User(int id, std::string name) : m_id(id), m_name(std::move(name)), m_group(nullptr) {}
    int id() const { return m_id; }
    const std::string& name() const { return m_name; }
    Group* group() const { return m_group; }
    void setGroup(Group* g) { m_group = g; }
    void print() const;
private:
    int m_id;
    std::string m_name;
    Group* m_group;
};

class Group {
public:
    explicit Group(int id) : m_id(id) {}
    int id() const { return m_id; }
    const std::vector<User*>& users() const { return m_users; }
    void addUser(User* u) {
        if (std::find(m_users.begin(), m_users.end(), u) == m_users.end())
            m_users.push_back(u);
    }
    void removeUser(User* u) {
        m_users.erase(std::remove(m_users.begin(), m_users.end(), u), m_users.end());
    }
    void print() const {
        std::cout << "Group #" << m_id << "\n";
        for (auto* u : m_users) { std::cout << "  "; u->print(); }
    }
private:
    int m_id;
    std::vector<User*> m_users;
};

void User::print() const {
    std::cout << "User #" << m_id << " " << m_name;
    if (m_group) std::cout << " group=" << m_group->id();
    std::cout << "\n";
}

static std::map<int, User*>  users;
static std::map<int, Group*> groups;

static std::vector<std::string> split(const std::string& s) {
    std::istringstream iss(s);
    std::vector<std::string> out;
    std::string t;
    while (iss >> t) out.push_back(t);
    return out;
}

int main() {
    std::string line;
    while (std::cout << "> ", std::getline(std::cin, line)) {
        auto a = split(line);
        if (a.empty()) continue;
        const std::string& c = a[0];

        if (c == "createUser") {
            int id = std::stoi(a[1]);
            if (users.count(id)) { std::cout << "exists\n"; continue; }
            users[id] = new User(id, a[2]);
            if (a.size() > 3) {
                int gid = std::stoi(a[3]);
                auto git = groups.find(gid);
                if (git != groups.end()) {
                    git->second->addUser(users[id]);
                    users[id]->setGroup(git->second);
                }
            }
        }
        else if (c == "deleteUser") {
            int id = std::stoi(a[1]);
            auto it = users.find(id);
            if (it == users.end()) { std::cout << "no\n"; continue; }
            if (it->second->group()) it->second->group()->removeUser(it->second);
            delete it->second;
            users.erase(it);
        }
        else if (c == "allUsers")  { for (auto& [_, u] : users) u->print(); }
        else if (c == "getUser") {
            auto it = users.find(std::stoi(a[1]));
            if (it == users.end()) std::cout << "no\n"; else it->second->print();
        }
        else if (c == "createGroup") {
            int id = std::stoi(a[1]);
            if (groups.count(id)) { std::cout << "exists\n"; continue; }
            groups[id] = new Group(id);
        }
        else if (c == "deleteGroup") {
            int id = std::stoi(a[1]);
            auto it = groups.find(id);
            if (it == groups.end()) { std::cout << "no\n"; continue; }
            for (auto* u : it->second->users()) u->setGroup(nullptr);
            delete it->second;
            groups.erase(it);
        }
        else if (c == "allGroups") { for (auto& [_, g] : groups) g->print(); }
        else if (c == "getGroup") {
            auto it = groups.find(std::stoi(a[1]));
            if (it == groups.end()) std::cout << "no\n"; else it->second->print();
        }
        else if (c == "exit") break;
    }

    for (auto& [_, u] : users)  delete u;
    for (auto& [_, g] : groups) delete g;
}
