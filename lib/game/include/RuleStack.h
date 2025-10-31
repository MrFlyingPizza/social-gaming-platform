#include <deque>
#include "Rule.h"
#include "Rules.h"

namespace rule{
    //custom stack implementation so that our rulestack cannot be misused
    class RuleStack{
        public:
        void push_back(AllRules newRule);
        AllRules pop();
        void pushList(std::vector<AllRules> statementList);
        bool empty();
        private:
        std::deque<AllRules> stack;
    };
}