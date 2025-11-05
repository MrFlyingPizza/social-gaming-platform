#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "Interpreter.h"
#include "Parse.h"
#include "PrintHelper.h"
#include "Spec.h"

static std::string slurp(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: sg_interpreter_demo <path-to-.game> [--parse-output]\n";
        return 1;
    }

    const std::string src = slurp(argv[1]);
    sg::GameSpec spec;
    sg::Parser(src, spec).parse();

    if (argc > 2 && std::string(argv[2]) == "--parse-output") {
        printers::printAllParse(spec);
    }

    std::cout << "\n=== Interpreter (stub) ===\n";
    interpreter::Interpreter interp(spec, std::cout);
    interp.load();
    interp.run();
    return 0;
}

// int main(int argc, char** argv) {
//     if (argc < 2) {
//         std::cerr << "Usage: sg_interpreter_demo <path-to-.game>\n";
//         return 1;
//     }

//     const std::string src = slurp(argv[1]);
//     sg::GameSpec spec;
//     sg::Parser(src, spec).parse();

//     printers::printAllParse(spec);

//     std::cout << "\n=== Interpreter (stub) ===\n";
//     interpreter::Interpreter interp(spec, std::cout);
//     interp.load();
//     interp.run();
//     return 0;
// }
