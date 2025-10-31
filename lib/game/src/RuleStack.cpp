#include "RuleStack.h"

namespace rule{
    //only push to back
    void RuleStack::push_back(AllRules newRule){
        stack.push_back(newRule);
    };
    //used for adding the body of for loops correctly in order onto the RuleStack
    void RuleStack::pushList(std::vector<AllRules> statementList){
        stack.insert(stack.begin(), statementList.begin(), statementList.end());
    }
    //only remove front elements
    AllRules RuleStack::pop(){
        AllRules headRule = stack.front();
        stack.pop_front();
        return headRule;
    };
    bool RuleStack::empty(){
        return stack.empty();
    }
}