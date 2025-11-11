#include <gtest/gtest.h>

#include "Session.h"

using namespace networking::session;

TEST(SessionId, ConstructUniqueness) {
    Session::Id id1, id2, id3;
    ASSERT_LT(id1, id2);
    ASSERT_LT(id2, id3);
    ASSERT_LT(id1, id3);
}
