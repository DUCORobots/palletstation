#include <gtest/gtest.h>
#include <pthread.h>

#include "Math/TestVector.h"

int main(int argc, char * argv[])
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
