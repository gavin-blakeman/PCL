#include <gtest/gtest.h>

#include <GCL>

#include "include/velocity.h"

using PCL::CVelocity;

TEST(PCL_velocity, defaultUnitIsMetresPerSecond)
{
  EXPECT_DOUBLE_EQ(CVelocity(12.0)(PCL::VU_MPS), 12.0);
}

TEST(PCL_velocity, kilometresPerHour)
{
  EXPECT_DOUBLE_EQ(CVelocity(36.0, PCL::VU_KPH)(PCL::VU_MPS), 10.0);
  EXPECT_DOUBLE_EQ(CVelocity(10.0, PCL::VU_MPS)(PCL::VU_KPH), 36.0);
  EXPECT_DOUBLE_EQ(CVelocity(80.0, PCL::VU_KPH)(PCL::VU_KPH), 80.0);
}

TEST(PCL_velocity, milesPerHour)
{
  // 1 mph = 1609.344 / 3600 m/s exactly.
  EXPECT_DOUBLE_EQ(CVelocity(1.0, PCL::VU_MPH)(PCL::VU_MPS), 1609.344 / 3600.0);
  EXPECT_DOUBLE_EQ(CVelocity(60.0, PCL::VU_MPH)(PCL::VU_MPH), 60.0);
  EXPECT_DOUBLE_EQ(CVelocity::convert(100.0, PCL::VU_KPH, PCL::VU_MPH), 100.0 / 1.609344);
  EXPECT_DOUBLE_EQ(CVelocity::convert(60.0, PCL::VU_MPH, PCL::VU_KPH), 60.0 * 1.609344);
}

TEST(PCL_velocity, invalidUnitsThrow)
{
  EXPECT_THROW(CVelocity(1.0, PCL::VU_NONE), GCL::runtime_error);
  EXPECT_THROW(CVelocity(1.0, static_cast<PCL::EVelocityUnit>(99)), GCL::runtime_error);
  CVelocity const v(1.0);
  EXPECT_THROW(v(PCL::VU_NONE), GCL::runtime_error);
  EXPECT_THROW(v(static_cast<PCL::EVelocityUnit>(99)), GCL::runtime_error);
}
