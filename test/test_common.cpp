#include <gtest/gtest.h>

#include "include/common.h"

TEST(PCL_common, versionString)
{
  // yyyy.mm followed by the build number as 4 upper-case hex digits.
  EXPECT_EQ(PCL::getVersionString(), "2015.09000E\n");
  EXPECT_EQ(PCL::PCL_LIBNAME, "PCL");
}
