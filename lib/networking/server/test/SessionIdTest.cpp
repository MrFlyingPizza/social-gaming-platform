#include <gtest/gtest.h>

#include "Session.h"

using namespace networking;

TEST(SessionId, ConstructUniqueness) {
    SessionId id1, id2, id3;
    ASSERT_NE(id1, id2);
    ASSERT_NE(id2, id3);
    ASSERT_NE(id1, id3);
}