// lib/logic/include/Value.h
#pragma once

#include <string>
#include <unordered_map>
#include <variant>
#include <vector>
#include "Expression.h"

namespace sg {

struct Value;

using List = std::vector<Value>;
using Map = std::unordered_map<std::string, Value>;

struct Value {
    // monostate represents null/empty
    using Var = std::variant<std::monostate, bool, int64_t, double, std::string, List, Map,
                             std::pair<int64_t, int64_t>, Expression>;
    Var v;
    std::string getType() const {
        if (isNull()) {
            return "NULL";
        } else if (isBool()) {
            return "BOOLEAN";
        } else if (isInt()) {
            return "INTEGER";
        } else if (isDouble()) {
            return "DOUBLE";
        } else if (isString()) {
            return "STRING";
        } else if (isList()) {
            return "LIST";
        } else if (isMap()) {
            return "MAP";
        } else if (isPair()) {
            return "PAIR";
        } else if (isExpr()){
            return "EXPRESSION";
        } else {
            return "ERROR. TYPE NOT FOUND";
        }
    }
    // isXxx() → type check
    // asXxx() → typed access
    bool isNull() const {
        return std::holds_alternative<std::monostate>(v);
    }
    bool isBool() const {
        return std::holds_alternative<bool>(v);
    }
    bool isInt() const {
        return std::holds_alternative<int64_t>(v);
    }
    bool isDouble() const {
        return std::holds_alternative<double>(v);
    }
    bool isString() const {
        return std::holds_alternative<std::string>(v);
    }
    bool isList() const {
        return std::holds_alternative<List>(v);
    }
    bool isMap() const {
        return std::holds_alternative<Map>(v);
    }
    bool isPair() const {
        return std::holds_alternative<std::pair<int64_t, int64_t>>(v);
    }
    bool isExpr() const {
        return std::holds_alternative<Expression>(v);
    }
    const std::string& asString() const {
        return std::get<std::string>(v);
    }
    const List& asList() const {
        return std::get<List>(v);
    }
    const Map& asMap() const {
        return std::get<Map>(v);
    }
    const int64_t asInt() const {
        return std::get<int64_t>(v);
    }

    const std::pair<int64_t, int64_t> asPair() const {
        return std::get<std::pair<int64_t, int64_t>>(v);
    }

    std::pair<int64_t, int64_t> asPair() {
        return std::get<std::pair<int64_t, int64_t>>(v);
    }

    int64_t asInt() {
        return std::get<int64_t>(v);
    }
    std::string& asString() {
        return std::get<std::string>(v);
    }
    List& asList() {
        return std::get<List>(v);
    }
    Map& asMap() {
        return std::get<Map>(v);
    }
    bool asBool() const {
        return std::get<bool>(v);
    }
    Expression& asExpr() {
        return std::get<Expression>(v);
    }
};

}  // namespace sg