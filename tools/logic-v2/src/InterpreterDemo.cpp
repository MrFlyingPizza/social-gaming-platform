#include <cpp-tree-sitter.h>

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "Interpreter/Interpreter.h"
#include "Parser/Parse.h"
#include "Parser/Spec.h"
#include "PrintHelper.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <game-spec-file> [--parse-output]\n";
        return 1;
    }

    const std::string src = parser::slurp(argv[1]);
    parser::GameSpec spec;
    parser::Parse(src, spec).parse();

    if (argc > 2 && std::string(argv[2]) == "--parse-output") {
        print_helpers::printAllParse(spec);
    }

    std::cout << "=== Interpreter (visitor demo) ===\n";
    interpreter::Interpreter interp(spec, std::cout);
    interp.load();
    interp.run();
    std::cout << "=== End of visitor demo ===\n";

    return 0;
}
