#include <gtest/gtest.h>

// A trivial test that always passes unless something is horribly wrong
TEST(BasicSanity, TrueIsTrue) { EXPECT_TRUE(true); }

// A slightly less trivial test to prove linking + includes work
TEST(HeaderInclude, CanCallSomething) {
    // Replace with any function or struct from yourlib
    // For now, just a dummy compile-only check:
    int x = 1 + 1;
    EXPECT_EQ(x, 2);
}
