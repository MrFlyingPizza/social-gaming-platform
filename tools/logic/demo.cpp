// tools/logic/demo.cpp
#include <cpp-tree-sitter.h>  // must be included before Parse.h (for ts:: types)

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "Parse.h"  // brings parseSpec + extern lang symbol
#include "Spec.h"
#include "Value.h"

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
static void dumpTree(const ts::Node& n,
                     const std::string& src,
                     bool includeUnnamed = false,
                     int depth = 0) {
    const bool printThis = includeUnnamed || n.isNamed();
    if (printThis) {
        for (int i = 0; i < depth; ++i) std::cout << "  ";
        auto type  = std::string(n.getType());
        auto range = n.getByteRange(); // { start, end }
        std::cout << type << "  [" << range.start << "," << range.end << "]";

        // preview a few chars for leaves (helps debugging)
        if (n.getNumNamedChildren() == 0) {
            auto len = std::min<size_t>(range.end - range.start, 24);
            std::string preview = src.substr(range.start, len);
            for (char& c : preview) if (c == '\n' || c == '\r' || c == '\t') c = ' ';
            std::cout << "  \"" << preview << (len == 24 ? "…" : "") << "\"";
        }
        std::cout << "\n";
    }

    const uint32_t childCount = n.getNumChildren();
    for (uint32_t i = 0; i < childCount; ++i) {
        dumpTree(n.getChild(i), src, includeUnnamed, depth + (printThis ? 1 : 0));
    }
}

// ---------- PARSED TREE_SITTER VIEW ----------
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

// Pretty-print any sg::Value recursively
void printValue(const sg::Value& v, int indent = 0) {
    std::string pad(indent * 2, ' ');
    if (v.isNull()) {
        std::cout << pad << "null\n";
    } else if (v.isBool()) {
        std::cout << pad << (std::get<bool>(v.v) ? "true" : "false") << "\n";
    } else if (v.isInt()) {
        std::cout << pad << std::get<int64_t>(v.v) << "\n";
    } else if (v.isDouble()) {
        std::cout << pad << std::get<double>(v.v) << "\n";
    } else if (v.isString()) {
        std::cout << pad << "\"" << v.asString() << "\"\n";
    } else if (v.isPair()){
        std::cout << pad << "\"" << v.asPair().first << " , " << v.asPair().second << "\"\n";
    } else if (v.isList()) {
        std::cout << pad << "[\n";
        for (const auto& item : v.asList()) {
            printValue(item, indent + 1);
        }
        std::cout << pad << "]\n";
    } else if (v.isMap()) {
        std::cout << pad << "{\n";
        for (const auto& [key, val] : v.asMap()) {
            std::cout << pad << "  " << key << ": ";
            if (val.isMap() || val.isList()) {
                std::cout << "\n";
                printValue(val, indent + 2);
            } else {
                printValue(val, 0);
            }
        }
        std::cout << pad << "}\n";
    }
}

void printPairsPretty(const std::string& key, const sg::Value& val){
    std::cout << key << ": ";
    if (val.isMap() || val.isList()) {
        std::cout << "\n";
        printValue(val, 1);
    } else {
        printValue(val, 0);
    }
}
// Print all currently completed parsed statements from the game config
void printAllParse(const sg::GameSpec& spec) {
    if (spec.constants.empty()) {
        std::cout << "No constants found.\n";
    }
    else if (spec.variables.empty()){
        std::cout << "No variables found.\n";
    }
    else if (spec.perPlayer.empty()){
        std::cout << "No per player values found.\n";
    }
    else if (spec.perAudience.empty()){
        std::cout << "No per audience values found.\n";
    }
    else if (spec.config.setupRule.empty()){
        std::cout << "No setup found in config.\n"; 
    }
    for (const auto& [key, val] : spec.constants) {
        std::cout << "Constants:\n";
        printPairsPretty(key,val);
    }
    for (const auto& [key, val] : spec.variables) {
        std::cout << "Variables:\n";
        printPairsPretty(key,val);
    }
    for (const auto& [key, val] : spec.perPlayer) {
        std::cout << "Per player:\n";
        printPairsPretty(key,val);
    }
    for (const auto& [key, val] : spec.perAudience) {
        std::cout << "Per audience:\n";
        printPairsPretty(key,val);
    }
    std::cout<< "Config:\n";
    if (spec.config.name.empty()){
        std::cout << "No config name found in config.\n"; 
    }
    else {
        std::cout << "Name: " << spec.config.name << "\n";
    }
    if (spec.config.playerRange.isNull()){
        std::cout << "No config player range found in config.\n"; 
    }
    else{
        std::cout << "Player range: " << spec.config.playerRange.asString() << "\n";
    }
    if (spec.config.audience.isNull()){
        std::cout << "No config audience found in config.\n"; 
    }
    else{
        std::cout << "Audience: " << std::boolalpha << spec.config.audience.asBool() << "\n";
    }
    for (const auto& [key, val] : spec.config.setupRule) {
        printPairsPretty(key,val);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: sg_demo <path-to-.game> [--sexpr|--raw|--raw-all]\n";
        return 1;
    }

    const std::string path = argv[1];
    bool flagSExpr = false, flagRaw = false, flagRawAll = false;
    for (int i = 2; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--raw")     flagRaw = true;
        else if (a == "--raw-all") flagRawAll = true;
    }

    const std::string src = slurp(path);
    
    // If any raw flag is passed → show raw grammar output
    if (flagRaw || flagRawAll) {
        ts::Tree rawTree = parseWithLanguage(src);
        ts::Node root = rawTree.getRootNode();
        if (flagRaw)     dumpTree(root, src, /*includeUnnamed=*/false);
        if (flagRawAll)  dumpTree(root, src, /*includeUnnamed=*/true);
        return 0;
    }

    // --- Default behaviour: run parsed expression pipeline ---
    sg::GameSpec spec = sg::parseSpec(src);
    // printWeaponName(spec); // example of accessing a specific field
    printAllParse(spec);

    return 0;
}