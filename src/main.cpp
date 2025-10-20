#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <format>
#include <cassert>

struct Tree {
    Tree(std::string name): name(name) {}
    Tree(): name("") {}
    std::string name;
    std::vector<Tree> children;
};

enum Status {
    SUCCESS = 0,
    ERROR
};

class Parser {
    private:
        std::string filename = ""; // Location of tree
        std::ifstream file_handle; // Location of tree
        std::string file_contents;
    public:
        // Configure the parser via command line arguments
        Status parse_arg(std::string argument);
        Tree parse_tree();
        Parser() {};

};

Tree Parser::parse_tree() {
    assert(filename != "");

    Tree root("root");
    file_handle.open(filename);
    if (!file_handle.is_open()) {
        std::cout << std::format("Failed to open file: {}\n", filename);
        // TODO: How do I handle errors properly??
        //throw "FILE_EXCEPTION";
        return root;
    } 

    std::vector<Tree> tree_at_depth = {};
    for (std::string line; std::getline(file_handle, line);) {
        std::string::size_type first_non_tab = line.find_first_not_of("\t");
        if (first_non_tab == std::string::npos) 
            continue;

        unsigned long long tree_depth = static_cast<unsigned long long>(first_non_tab);        
        std::string token = line.substr(tree_depth, line.size());

        //std::cout << std::format("File contents from {}: {}\n", tree_depth, token);

        if (tree_depth+1 > tree_at_depth.size())
            tree_at_depth.resize(tree_depth+1);
        Tree new_tree = Tree(token);

        //std::cout << std::format("tree_at_depth.size(): {}, tree_depth: {}\n", tree_at_depth.size(), tree_depth);
        tree_at_depth[tree_depth] = new_tree;

        Tree parent;
        parent = tree_depth > 0
            ? tree_at_depth[tree_depth-1] : root;
        
        parent.children.push_back(new_tree);
    }

    file_handle.close();
    return root;
}

Status Parser::parse_arg(std::string argument) {
    static int argument_index = 0;
    switch (argument_index++) {
        case 1: { 
            filename = argument;
            std::cout << std::format("Setting filename='{}'\n", argument);
            break;
        }
        default: {
            std::cout << std::format("Argument #{}: {}\n", argument_index, argument);
        }
    }

    return SUCCESS;
}

int main(int argc, char* argv[]) {
    Parser parser = Parser();

    for (std::string argument: std::span{argv, (long unsigned int) argc})
        if (parser.parse_arg(argument) == ERROR)
            return 1;

    parser.parse_tree();
    
    return 0;
}