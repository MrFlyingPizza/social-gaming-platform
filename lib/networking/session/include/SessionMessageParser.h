#include <expected>
#include <format>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>

namespace networking::session {

/**
 * A message parser exclusive to parsing session-specific messages.
 *
 * A session message takes the form of:
 * "PREFIX CONTENT"
 * or "PREFIX "
 * Always with a space at the end of the prefix.
 */
template <class... Ms>
struct SessionMessageParser {
    struct Error {
        std::string reason;
    };

    using Message = std::variant<Ms...>;
    using Result = std::expected<Message, Error>;
    using ParserFunction = std::function<Result(std::string_view)>;

    SessionMessageParser(
        std::initializer_list<std::pair<const std::string, ParserFunction>> parsers)
        : parsers(parsers) {}

    Result parse(std::string_view raw) const {
        auto prefixEnd = raw.find(" ");
        if (prefixEnd == std::string_view::npos) {
            return std::unexpected(Error{"Malformed prefix"});
        }
        auto prefix = raw.substr(0, prefixEnd);
        auto it = parsers.find(std::string(prefix));
        if (it != parsers.end()) {
            return it->second(raw.substr(prefixEnd + 1));
        }
        return std::unexpected(Error{std::format("No suitable parser for prefix: {}", prefix)});
    }

  private:
    const std::unordered_map<std::string, ParserFunction> parsers;
};

}  // namespace networking::session