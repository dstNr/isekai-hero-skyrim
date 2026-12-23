#pragma once

// One line of Data\SKSE\Plugins\IsekaiHero\shop\*.txt, the optional goods from other mods:
//   Kingsglaive.esp | 0x0089C7 | 45 | shop_phantom_sword.png
// Nothing here may include CommonLibSSE: tests/shop_goods_tests.cpp runs without Skyrim.

#include <algorithm>
#include <array>
#include <charconv>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace Isekai::Shop {

    struct Good {
        std::string   plugin;
        std::uint32_t localID = 0;
        std::int32_t  cost = 0;
        std::string   icon;
    };

    // Blank lines and comments. ParseGood refuses them too; this tells them from a typo.
    [[nodiscard]] inline bool IsGoodsComment(std::string_view a_line) {
        const auto first = a_line.find_first_not_of(" \t\r");
        return first == std::string_view::npos || a_line[first] == ';' || a_line[first] == '#';
    }

    [[nodiscard]] inline std::optional<Good> ParseGood(std::string_view a_line) {
        if (IsGoodsComment(a_line)) {
            return std::nullopt;
        }
        std::array<std::string_view, 4> field;
        for (std::size_t i = 0; i < field.size(); ++i) {
            const auto bar = a_line.find('|');
            if ((bar == std::string_view::npos) != (i + 1 == field.size())) {
                return std::nullopt;  // too few fields, or too many
            }
            auto       f = a_line.substr(0, bar);
            const auto from = f.find_first_not_of(" \t\r");
            if (from == std::string_view::npos) {
                return std::nullopt;
            }
            field[i] = f.substr(from, f.find_last_not_of(" \t\r") - from + 1);
            a_line.remove_prefix(bar == std::string_view::npos ? a_line.size() : bar + 1);
        }

        const auto number = [](std::string_view a_text, int a_base, auto& a_out) {
            const auto* end = a_text.data() + a_text.size();
            const auto  r = std::from_chars(a_text.data(), end, a_out, a_base);
            return r.ec == std::errc{} && r.ptr == end;
        };
        Good good{ .plugin = std::string(field[0]), .icon = std::string(field[3]) };
        if (field[1].starts_with("0x") || field[1].starts_with("0X")) {
            field[1].remove_prefix(2);
        }
        // A price of 0 or less would hand the item out, or pay points for taking it.
        if (!number(field[1], 16, good.localID) || good.localID == 0 || good.localID > 0xFFFFFF ||
            !number(field[2], 10, good.cost) || good.cost <= 0) {
            return std::nullopt;
        }
        // The icon becomes part of a URL in the page: a plain file name and nothing else.
        if (!std::all_of(good.icon.begin(), good.icon.end(), [](char c) {
                return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                       c == '_' || c == '-' || c == '.';
            })) {
            return std::nullopt;
        }
        return good;
    }
}
