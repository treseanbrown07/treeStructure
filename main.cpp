#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

struct ConsoleNode
{
 string name;
 string maker;
 int releaseYear;
 vector<unique_ptr<ConsoleNode>> children;

 ConsoleNode(string n, string m, int year)
  : name(move(n)), maker(move(m)), releaseYear(year){}
    ConsoleNode* addChild(string n, string m, int year)
 {
     children.push_back(make_unique<ConsoleNode>(move(n), move(m), year));
     return children.back().get();
 }

};

// traversal
void printAll(const ConsoleNode* node, int depth = 0) {
    if (!node) return;
    cout << string(depth * 2, ' ') << "- " << node->name;
    if (node->releaseYear > 0) {
        cout << " (" << node->releaseYear << ")";
    }
    cout << "\n";

    for (const auto& child : node->children) {
        printAll(child.get(), depth + 1);
    }
}

//prints leaf consoles released on or before maxYear
void printRetroConsoles(const ConsoleNode* node, int maxYear) {
    if (!node) return;
    if (node->children.empty() && node->releaseYear > 0 && node->releaseYear <= maxYear) {
        std::cout << node->name << " [" << node->maker << ", " << node->releaseYear << "]\n";
    }
    for (const auto& child : node->children) {
        printRetroConsoles(child.get(), maxYear);
    }
}

int main() {
    ConsoleNode root("Game Consoles", "All", 0);

    ConsoleNode* nintendo = root.addChild("Nintendo", "Nintendo", 0);
    ConsoleNode* nHome = nintendo->addChild("Home Consoles", "Nintendo", 0);
    nHome->addChild("NES", "Nintendo", 1983);
    nHome->addChild("SNES", "Nintendo", 1990);
    nHome->addChild("GameCube", "Nintendo", 2001);

    ConsoleNode* nPortable = nintendo->addChild("Handheld & Hybrid", "Nintendo", 0);
    nPortable->addChild("Game Boy", "Nintendo", 1989);
    nPortable->addChild("Switch", "Nintendo", 2017);

    ConsoleNode* sony = root.addChild("PlayStation", "Sony", 0);
    sony->addChild("PS1", "Sony", 1994);
    sony->addChild("PS2", "Sony", 2000);
    sony->addChild("PS5", "Sony", 2020);

    cout << "Full tree:\n";
    printAll(&root);

    cout << "\nConsoles released in 2000 or earlier:\n";
    printRetroConsoles(&root, 2000);

    return 0;
}