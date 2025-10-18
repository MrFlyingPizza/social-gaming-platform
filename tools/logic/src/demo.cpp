// tools/logic/src/demo.cpp
#include <cpp-tree-sitter.h>  // must be included before Parse.h (for ts:: types)

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "Parse.h" 
#include "PrintHelper.h"

static std::string slurp(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

// ---------- RAW TREE-SITTER VIEW ----------
// Build a parse tree using the raw language (ignores Value/Spec mapping)
static ts::Tree parseWithLanguage(const std::string& source) {
    ts::Language lang = tree_sitter_socialgaming();
    ts::Parser parser{lang};
    return parser.parseString(source);
}

// Dump a readable tree; set includeUnnamed=true to include punctuation/keywords too.
static void dumpTree(const ts::Node& n, const std::string& src, bool includeUnnamed = false,
                     int depth = 0) {
    const bool printThis = includeUnnamed || n.isNamed();
    if (printThis) {
        for (int i = 0; i < depth; ++i)
            std::cout << "  ";
        auto type = std::string(n.getType());
        auto range = n.getByteRange();  // { start, end }
        std::cout << type << "  [" << range.start << "," << range.end << "]";

        // preview a few chars for leaves (helps debugging)
        if (n.getNumNamedChildren() == 0) {
            auto len = std::min<size_t>(range.end - range.start, 24);
            std::string preview = src.substr(range.start, len);
            for (char& c : preview)
                if (c == '\n' || c == '\r' || c == '\t')
                    c = ' ';
            std::cout << "  \"" << preview << (len == 24 ? "…" : "") << "\"";
        }
        std::cout << "\n";
    }

    const uint32_t childCount = n.getNumChildren();
    for (uint32_t i = 0; i < childCount; ++i) {
        dumpTree(n.getChild(i), src, includeUnnamed, depth + (printThis ? 1 : 0));
    }
}

// ---------- MAIN ----------
int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: sg_parser_demo <path-to-.game> [--raw|--raw-all]\n";

        return 1;
    }

    const std::string path = argv[1];
    bool flagRaw = false, flagRawAll = false;
    for (int i = 2; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--raw")
            flagRaw = true;
        else if (a == "--raw-all")
            flagRawAll = true;
    }

    const std::string src = slurp(path);

    // If any raw flag is passed -> show raw grammar output
    if (flagRaw || flagRawAll) {
        ts::Tree rawTree = parseWithLanguage(src);
        ts::Node root = rawTree.getRootNode();
        if (flagRaw)
            dumpTree(root, src, /*includeUnnamed=*/false);
        if (flagRawAll)
            dumpTree(root, src, /*includeUnnamed=*/true);
        return 0;
    }

    // --- Default behaviour: run parsed expression pipeline ---
    sg::GameSpec spec;
    sg::Parser(src, spec).parse();
    
    printers::printAllParse(spec);
    // printers::printConfig(spec.config);
}