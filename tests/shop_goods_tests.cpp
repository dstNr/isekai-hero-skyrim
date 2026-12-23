// Unit tests for src/ShopGoods.h: the lines of the optional goods file, without Skyrim.
// Run with tools/run-unit-tests.ps1.

#include "../src/ShopGoods.h"

#include <cstdio>

namespace {
    int g_failed = 0;
    int g_checks = 0;

    void Expect(bool a_ok, const char* a_what, int a_line) {
        ++g_checks;
        if (!a_ok) {
            ++g_failed;
            std::printf("  FAIL line %d: %s\n", a_line, a_what);
        }
    }
#define EXPECT(cond) Expect((cond), #cond, __LINE__)

    using namespace Isekai::Shop;

    void ReadsALine() {
        const auto g = ParseGood("  My Mod.esp | 0x0089C7 |  45 | spells_40_frame.png \r");
        EXPECT(g.has_value());
        EXPECT(g && g->plugin == "My Mod.esp" && g->localID == 0x89C7 && g->cost == 45 &&
               g->icon == "spells_40_frame.png");
        EXPECT(ParseGood("a.esp|810|1|b.png")->localID == 0x810);  // always hex
    }

    void SkipsComments() {
        for (const auto* line : { "", "   ", "\r", "; note", "  # note | 1 | 2 | 3" }) {
            EXPECT(IsGoodsComment(line));
            EXPECT(!ParseGood(line));
        }
        EXPECT(!IsGoodsComment("a.esp"));
    }

    void RefusesBrokenLines() {
        for (const auto* line : {
                 "a.esp", "a.esp | 0x1 | 5", "a.esp | 0x1 | 5 | i.png | more", " | 0x1 | 5 | i.png",
                 "a.esp | | 5 | i.png", "a.esp | 0x1 | 5 | ",
                 "a.esp | 0x | 5 | i.png", "a.esp | xyz | 5 | i.png", "a.esp | 0 | 5 | i.png",
                 "a.esp | 0x1000000 | 5 | i.png",                      // does not fit a local ID
                 "a.esp | 0x1 | 0 | i.png", "a.esp | 0x1 | -5 | i.png",  // free, or paid to take it
                 "a.esp | 0x1 | 5sp | i.png", "a.esp | 0x1 | 99999999999 | i.png",
                 "a.esp | 0x1 | 5 | ..\\i.png", "a.esp | 0x1 | 5 | x/i.png", "a.esp | 0x1 | 5 | \"i.png" }) {
            Expect(!ParseGood(line), line, __LINE__);
        }
    }
}

int main() {
    ReadsALine();
    SkipsComments();
    RefusesBrokenLines();
    std::printf("shop_goods: %d checks, %d failed\n", g_checks, g_failed);
    return g_failed == 0 ? 0 : 1;
}
