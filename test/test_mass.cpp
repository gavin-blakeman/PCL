#include <gtest/gtest.h>

#include <GCL>

#include "include/mass.h"

using PCL::CMass;

TEST(PCL_mass, kilograms)
{
  EXPECT_DOUBLE_EQ(CMass(7.5, PCL::MU_KG)(PCL::MU_KG), 7.5);
}

TEST(PCL_mass, pounds)
{
  // 1 lb = 0.45359237 kg exactly.
  EXPECT_DOUBLE_EQ(CMass(1.0, PCL::MU_LB)(PCL::MU_KG), 0.45359237);
  EXPECT_DOUBLE_EQ(CMass(10.0, PCL::MU_LB)(PCL::MU_LB), 10.0);
  EXPECT_DOUBLE_EQ(CMass::convert(0.45359237, PCL::MU_KG, PCL::MU_LB), 1.0);
  EXPECT_DOUBLE_EQ(CMass::convert(2000.0, PCL::MU_LB, PCL::MU_KG), 907.18474);
}

TEST(PCL_mass, invalidUnitsThrow)
{
  EXPECT_THROW(CMass(1.0, PCL::MU_NONE), GCL::runtime_error);
  EXPECT_THROW(CMass(1.0, static_cast<PCL::EMassUnit>(99)), GCL::runtime_error);
  CMass const m(1.0, PCL::MU_KG);
  EXPECT_THROW(m(PCL::MU_NONE), GCL::runtime_error);
  EXPECT_THROW(m(static_cast<PCL::EMassUnit>(99)), GCL::runtime_error);
}
