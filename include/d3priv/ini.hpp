#pragma once

// Minimal .ini reader (sections [x], key=value, comments ; and #), for
// d3priv.ini. Keys and sections are case-insensitive; values preserved and
// trimmed at the ends.

#include <map>
#include <optional>
#include <string>
#include <string_view>

namespace d3priv {

class Ini {
public:
    [[nodiscard]] static Ini parse(std::string_view text);
    [[nodiscard]] static std::optional<Ini> from_file(const char* path);

    [[nodiscard]] std::optional<std::string> get(std::string_view section, std::string_view key) const;
    [[nodiscard]] std::string get_or(std::string_view section, std::string_view key, std::string_view def) const;
    [[nodiscard]] long get_long(std::string_view section, std::string_view key, long def) const;
    [[nodiscard]] bool get_bool(std::string_view section, std::string_view key, bool def) const;
    // All keys of a section (names already lowercased), for the function registry.
    [[nodiscard]] const std::map<std::string, std::string>& section(std::string_view name) const;

private:
    std::map<std::string, std::map<std::string, std::string>> data_;
    static const std::map<std::string, std::string> kEmpty;
};

}  // namespace d3priv
