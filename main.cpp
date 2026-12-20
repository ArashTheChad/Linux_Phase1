#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <iomanip>
#include <stdexcept>

using namespace std;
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
int main() {
    Shell shell;
    shell.run(cin, cout, cerr);
    return 0;
}
