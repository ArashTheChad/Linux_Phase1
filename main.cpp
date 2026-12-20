#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <iomanip>
#include <stdexcept>

using namespace std;
class ShellError : public runtime_error {
public:
    ShellError(const string& message) : runtime_error(message) {}
};
class Node {
public:
    virtual ~Node() {}
    virtual bool isDirectory() const = 0;
    virtual int getSize() const = 0;
};

class File : public Node {
private:
    string content;
public:
    File(const string& text = "") : content(text) {}
    bool isDirectory() const { return false; }
    int getSize() const { return (int)content.size(); }
    string getContent() const { return content; }
    void setContent(const string& text) { content = text; }
};

class Directory : public Node {
private:
    map<string, Node*> children;
    Directory* parent;
public:
    Directory(Directory* p = NULL) : parent(p) {}
    ~Directory() {
        map<string, Node*>::iterator it;
        for (it = children.begin(); it != children.end(); ++it) delete it->second;
    }
    bool isDirectory() const { return true; }
    int getSize() const { return 4096; }
    Directory* getParent() const { return parent; }
    void setParent(Directory* p) { parent = p; }
    map<string, Node*>& getChildren() { return children; }
    const map<string, Node*>& getChildren() const { return children; }
    Node* get(const string& name) const {
        map<string, Node*>::const_iterator it = children.find(name);
        if (it == children.end()) return NULL;
        return it->second;
    }
};

struct Resolved {
    Node* node;
    Directory* parent;
    string name;
    Resolved() : node(NULL), parent(NULL) {}
};
class FileSystem {
private:
    Directory* root;
    Directory* current;
    Directory* home;

    vector<string> split(const string& path) const {
        vector<string> parts;
        string part;
        stringstream stream(path);
        while (getline(stream, part, '/')) if (!part.empty()) parts.push_back(part);
        return parts;
    }
    string expandHome(const string& path) const {
        if (path == "~") return "/home/ali";
        if (path.size() >= 2 && path.substr(0, 2) == "~/") return "/home/ali/" + path.substr(2);
        return path;
    }
    string directoryName(Directory* dir) const {
        if (dir == root) return "";
        Directory* p = dir->getParent();
        if (p == NULL) return "";
        map<string, Node*>::const_iterator it;
        for (it = p->getChildren().begin(); it != p->getChildren().end(); ++it)
            if (it->second == dir) return it->first;
        return "";
    }
    Directory* makeDirectory(Directory* parent, const string& name) {
        Directory* d = new Directory(parent);
        parent->getChildren()[name] = d;
        return d;
    }
    void makeFile(Directory* parent, const string& name, const string& text) {
        parent->getChildren()[name] = new File(text);
    }
public:
    FileSystem() {
        root = new Directory();
        current = root;
        makeDirectory(root, "bin");
        Directory* etc = makeDirectory(root, "etc");
        makeFile(etc, "fstab", "/dev/sda1 / ext4 defaults 0 1\n");
        makeFile(etc, "hosts", "127.0.0.1 localhost\n");
        makeFile(etc, "passwd", "root:x:0:0\nali:x:1000:1000\n");
        Directory* homeRoot = makeDirectory(root, "home");
        home = makeDirectory(homeRoot, "ali");
        makeFile(home, ".bashrc", "# bashrc\n");
        makeDirectory(home, "Desktop");
        Directory* docs = makeDirectory(home, "Documents");
        makeFile(docs, "main.cpp", "int main() {\n    return 0;\n}\n");
        makeFile(docs, "notes.txt", "line 1\nline 2\nline 3\n");
        makeFile(docs, "students.csv", "Name,Age,City\nAli,20,Tehran\nSara,22,Shiraz\nAmir,19,Tabriz\n");
        makeDirectory(home, "Downloads");
        makeDirectory(home, "Pictures");
        Directory* lab = makeDirectory(home, "lab");
        makeFile(lab, ".hidden", ""); makeFile(lab, "Zed.txt", "");
        makeFile(lab, "a.txt", ""); makeFile(lab, "ad12.py", "");
        makeFile(lab, "b.txt", ""); makeFile(lab, "bg9x.py", "");
        makeFile(lab, "main.cpp", ""); makeFile(lab, "name01.txt", "");
        makeFile(lab, "name02.py", ""); makeFile(lab, "nameab.py", "");
        makeFile(lab, "notes.txt", "");
        Directory* src = makeDirectory(lab, "src"); makeFile(src, "x.py", "");
        Directory* milad = makeDirectory(homeRoot, "milad"); makeDirectory(milad, "Downloads");
        Directory* reza = makeDirectory(homeRoot, "reza"); makeDirectory(reza, "Downloads");
        Directory* r = makeDirectory(root, "root"); makeDirectory(r, "Downloads");
        makeDirectory(root, "tmp");
        Directory* usr = makeDirectory(root, "usr"); makeDirectory(usr, "bin");
        Directory* var = makeDirectory(root, "var"); makeDirectory(var, "log");
        current = home;
    }
bool hasWildcard(const string& text) {
    return text.find('*') != string::npos || text.find('?') != string::npos || text.find('[') != string::npos;
}
bool wildcardMatch(const string& pattern, const string& value, size_t p, size_t v) {
    if (p == pattern.size()) return v == value.size();
    if (pattern[p] == '*') {
        if (wildcardMatch(pattern, value, p + 1, v)) return true;
        return v < value.size() && wildcardMatch(pattern, value, p, v + 1);
    }
    if (v == value.size()) return false;
    if (pattern[p] == '?') return wildcardMatch(pattern, value, p + 1, v + 1);
    if (pattern[p] == '[') {
        size_t end = pattern.find(']', p + 1);
        if (end != string::npos) {
            string chars = pattern.substr(p + 1, end - p - 1);
            bool negate = !chars.empty() && chars[0] == '!';
            if (negate) chars = chars.substr(1);
            bool found = chars.find(value[v]) != string::npos;
            if (found != negate) return wildcardMatch(pattern, value, end + 1, v + 1);
            return false;
        }
    }
    return pattern[p] == value[v] && wildcardMatch(pattern, value, p + 1, v + 1);
}
vector<string> expandWildcards(FileSystem& fs, const vector<string>& args) {
    vector<string> result;
    for (size_t i = 0; i < args.size(); ++i) {
        string arg = args[i];
        if (!hasWildcard(arg)) { result.push_back(arg); continue; }
        size_t slash = arg.find_last_of('/');
        string dirPath = slash == string::npos ? "." : (slash == 0 ? "/" : arg.substr(0, slash));
        string pattern = slash == string::npos ? arg : arg.substr(slash + 1);
        // A wildcard is supported only in the last path component.
        try {
            Resolved d = fs.resolve(dirPath);
            if (!d.node->isDirectory()) { result.push_back(arg); continue; }
            Directory* directory = (Directory*)d.node;
            vector<string> matches;
            map<string, Node*>::const_iterator it;
            for (it = directory->getChildren().begin(); it != directory->getChildren().end(); ++it) {
                if (!it->first.empty() && it->first[0] == '.' && (pattern.empty() || pattern[0] != '.')) continue;
                if (wildcardMatch(pattern, it->first, 0, 0)) matches.push_back(it->first);
            }
            if (matches.empty()) result.push_back(arg);
            else for (size_t j = 0; j < matches.size(); ++j) result.push_back(slash == string::npos ? matches[j] : dirPath + "/" + matches[j]);
        } catch (...) { result.push_back(arg); }
    }
    return result;
}
int main() {
    Shell shell;
    shell.run(cin, cout, cerr);
    return 0;
}
