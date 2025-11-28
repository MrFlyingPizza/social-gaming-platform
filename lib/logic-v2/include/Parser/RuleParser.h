#include <cpp-tree-sitter.h>

#include "Parser/Parse.h"
#include "Parser/Spec.h"

namespace parser {

class RuleParser {
  private:
    const Parse& parser;
    const ts::Node& node;
    Rule& rule;

  public:
    RuleParser(const Parse& owner, const ts::Node& ruleNode, Rule& outRule) noexcept;

    void parse();

    static std::vector<Rule> parseRuleBlock(const ts::Node& blockNode, const Parse& parser);

  private:
    // Control Structures
    void parseFor(bool isParallel);
    void parseWhile();
    void parseInParallel();
    void parseMatch();

    // Timing
    void parseTimer();

    // Input
    void parseInput();

    // List Operations
    void parseDeal();

    // Assignment
    void parseAssignment();

    bool parseVerb();
    void parseChildrenExpressions(const ts::Node& node);
};

}  // namespace parser
