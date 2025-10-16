#include "Parse.h"

namespace sg {

class RuleParser {
    /**
     * The parser that owns the data and created this rule parser.
     */
    const Parser& parser;
    /**
     * Rule node
     */
    const ts::Node& node;
    /**
     * The result.
     */
    Rule& rule;

    /**
     * Takes the parser owns the data and generic functionality.
     * And the node that represents the rule to parse.
     * And the rule to parse into.
     */
    explicit RuleParser(const Parser&, const ts::Node&, Rule&) noexcept;

    static std::vector<Rule> parseRuleBlock(const ts::Node&, const Parser& parser);
    /**
     * Parses the children of given node as expressions and add them to the rule.
     */
    void parseChildrenExpressions(const ts::Node& parent);
    void parseFor(bool isParallel);
    void parseInput();
    bool parseVerb();
    void parseMatch();
    void parseAssignment();

    void parse();

    RuleParser(RuleParser&) = delete;

    friend class Parser;
};

}  // namespace sg
