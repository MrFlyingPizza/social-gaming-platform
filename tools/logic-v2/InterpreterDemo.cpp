#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "PrintHelper.h"
#include "Interpreter/Interpreter.h"
#include "Parse.h"
#include "Spec.h"

static std::string slurp(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <game-spec-file> [--parse-output]\n";
        return 1;
    }

    const std::string src = slurp(argv[1]);
    sg::GameSpec spec;
    sg::Parser(src, spec).parse();

    if (argc > 2 && std::string(argv[2]) == "--parse-output") {
        printers::printAllParse(spec);
    }

    std::cout << "=== Interpreter (visitor demo) ===\n";
    interpreter::Interpreter interp(spec, std::cout);
    interp.load();
    interp.run();
    std::cout << "=== End of visitor demo ===\n";

    return 0;
}
