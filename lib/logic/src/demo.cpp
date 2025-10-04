#include <cpp-tree-sitter.h>  // must be included before Parse.h (for ts:: types)

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "sg/Parse.h"  // brings parseSpec + extern lang symbol
#include "sg/Spec.h"
#include "sg/Value.h"

static std::string slurp(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

void printWeaponName(const sg::GameSpec& spec) {
    auto it = spec.constants.find("weapons");
    if (it != spec.constants.end() && it->second.isList()) {
        const auto& weapons = it->second.asList();
        if (!weapons.empty() && weapons[0].isMap()) {
            const auto& w0 = weapons[0].asMap();
            auto itName = w0.find("name");
            if (itName != w0.end() && itName->second.isString()) {
                std::cout << "First weapon name: " << itName->second.asString() << "\n";
                return;
            }
        }
    }
    std::cout << "No weapon name found\n";
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: sg_demo <path-to-.game>\n";
        return 1;
    }

    const std::string src = slurp(argv[1]);
    sg::GameSpec spec = sg::parseSpec(src);

    printWeaponName(spec);

    return 0;
}
