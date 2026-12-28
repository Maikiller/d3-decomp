// Leitor de .ini (implementação). Contrato: include/d3priv/ini.hpp.

#include "d3priv/ini.hpp"

#include <cctype>
#include <cstdio>
#include <vector>

namespace d3priv {

const std::map<std::string, std::string> Ini::kEmpty;

namespace {
std::string lower(std::string_view s) {
    std::string o;
    o.reserve(s.size());
    for (char c : s) o.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    return o;
}
std::string_view trim(std::string_view s) {
    auto sp = [](char c) { return std::isspace(static_cast<unsigned char>(c)) != 0; };
    while (!s.empty() && sp(s.front())) s.remove_prefix(1);
    while (!s.empty() && sp(s.back())) s.remove_suffix(1);
    return s;
}
}  // namespace

Ini Ini::parse(std::string_view text) {
    Ini ini;
    std::string cur;  // seção corrente (minúscula)
    std::size_t i = 0;
    while (i < text.size()) {
        std::size_t e = text.find('\n', i);
        if (e == std::string_view::npos) e = text.size();
        std::string_view line = trim(text.substr(i, e - i));
        i = e + 1;
        if (line.empty() || line.front() == ';' || line.front() == '#') continue;
        if (line.front() == '[') {
            const auto close = line.find(']');
            if (close != std::string_view::npos) cur = lower(trim(line.substr(1, close - 1)));
            continue;
        }
        const auto eq = line.find('=');
        if (eq == std::string_view::npos) continue;
        ini.data_[cur][lower(trim(line.substr(0, eq)))] = std::string(trim(line.substr(eq + 1)));
    }
    return ini;
}

std::optional<Ini> Ini::from_file(const char* path) {
    std::FILE* f = std::fopen(path, "rb");
    if (!f) return std::nullopt;
    std::string s;
    char buf[4096];
    std::size_t n;
    while ((n = std::fread(buf, 1, sizeof buf, f)) > 0) s.append(buf, n);
    const bool ok = std::ferror(f) == 0;
    std::fclose(f);
    if (!ok) return std::nullopt;
    return parse(s);
}

std::optional<std::string> Ini::get(std::string_view section, std::string_view key) const {
    const auto s = data_.find(lower(section));
    if (s == data_.end()) return std::nullopt;
    const auto k = s->second.find(lower(key));
    if (k == s->second.end()) return std::nullopt;
    return k->second;
}

std::string Ini::get_or(std::string_view section, std::string_view key, std::string_view def) const {
    const auto v = get(section, key);
    return v ? *v : std::string(def);
}

long Ini::get_long(std::string_view section, std::string_view key, long def) const {
    const auto v = get(section, key);
    if (!v || v->empty()) return def;
    try {
        std::size_t pos = 0;
        const long r = std::stol(*v, &pos, 0);
        return pos ? r : def;
    } catch (...) {
        return def;
    }
}

bool Ini::get_bool(std::string_view section, std::string_view key, bool def) const {
    const auto v = get(section, key);
    if (!v) return def;
    const std::string s = lower(*v);
    if (s == "1" || s == "true" || s == "sim" || s == "yes" || s == "on") return true;
    if (s == "0" || s == "false" || s == "nao" || s == "não" || s == "no" || s == "off") return false;
    return def;
}

const std::map<std::string, std::string>& Ini::section(std::string_view name) const {
    const auto s = data_.find(lower(name));
    return s == data_.end() ? kEmpty : s->second;
}

}  // namespace d3priv
