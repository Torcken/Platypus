#ifndef PLATYPUS_UTIL_STRING_HPP
#define PLATYPUS_UTIL_STRING_HPP

#include <algorithm>
#include <cstddef>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace platypus::util {

/// Accept non-empty bounded text without C0 control characters or DEL.
inline bool is_safe_text(std::string_view text, std::size_t maximum_bytes) {
    return !text.empty() && text.size() <= maximum_bytes &&
           std::none_of(text.begin(), text.end(), [](unsigned char character) {
               return character < 0x20 || character == 0x7f;
           });
}

/// Accept a complete lowercase SHA-1 or SHA-256 Git object ID, never a revision expression.
inline bool is_git_object_id(std::string_view id) {
    return (id.size() == 40 || id.size() == 64) &&
           std::all_of(id.begin(), id.end(), [](char character) {
               return (character >= '0' && character <= '9') ||
                      (character >= 'a' && character <= 'f');
           });
}

class StringUtils {
  public:
    static std::string trim(const std::string &s) {
        auto first = s.find_first_not_of(" \t\n\r");
        if (std::string::npos == first)
            return "";
        auto last = s.find_last_not_of(" \t\n\r");
        return s.substr(first, (last - first + 1));
    }

    static std::string join(const std::vector<std::string> &elements,
                            const std::string &delimiter) {
        std::stringstream ss;
        for (size_t i = 0; i < elements.size(); ++i) {
            ss << elements[i];
            if (i < elements.size() - 1)
                ss << delimiter;
        }
        return ss.str();
    }

    static std::string to_lower(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        return s;
    }
};

} // namespace platypus::util

#endif // PLATYPUS_UTIL_STRING_HPP
