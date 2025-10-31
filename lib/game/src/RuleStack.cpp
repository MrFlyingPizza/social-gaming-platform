#include "RuleStack.h"

namespace rule{
    //only push to back
    void ruleStack::push_back(AllRules newRule){
        stack.push_back(newRule);
    };
    //used for adding the body of for loops correctly in order onto the ruleStack
    void ruleStack::pushList(std::vector<AllRules> statementList){
        stack.insert(stack.begin(), statementList.begin(), statementList.end());
    }
    //only remove front elements
    AllRules ruleStack::pop(){
        AllRules headRule = stack.front();
        stack.pop_front();
        return headRule;
    };
    bool ruleStack::empty(){
        return stack.empty();
    }
}