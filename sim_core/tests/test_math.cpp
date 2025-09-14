#include "gtest/gtest.h"
#include "racing/core/types.h"

using namespace racing::core;

TEST(Vector, Operations) {
    const auto vector = make_vec2(3, 4);
    EXPECT_EQ(5.0f, length(vector));

    const auto vector2 = make_vec2(5, 4);
    EXPECT_EQ(vector.y, vector2.y);

    const auto vector3 = vector + vector2;
    EXPECT_EQ(vector.x + vector2.x, vector3.x);
    EXPECT_EQ(vector.y + vector2.y, vector3.y);

    EXPECT_EQ(dot(vector, vector3), dot(vector3, vector));
    EXPECT_EQ(length(normalize(vector)), 1.0f);

    const auto vector4 = make_vec2(4, -3);
    EXPECT_EQ(perp_right(vector), vector4);
}
