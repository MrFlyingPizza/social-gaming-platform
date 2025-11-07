#include "Parse.h"
#include "Spec.h"
#include <cpp-tree-sitter.h>

namespace sg {

    class RuleParser {
    private:
        const Parser& parser;
        const ts::Node& node;
        Rule& rule;

    public:
        RuleParser(const Parser& owner, const ts::Node& ruleNode, Rule& outRule) noexcept;

        void parse();

        static std::vector<Rule> parseRuleBlock(const ts::Node& blockNode, const Parser& parser);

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
        void parseSort();

        // Assignment
        void parseAssignment();

        bool parseVerb();
        void parseChildrenExpressions(const ts::Node& node);
    };

}  // namespace sg
