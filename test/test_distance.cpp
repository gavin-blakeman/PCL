#include <gtest/gtest.h>

#include <GCL>

#include <utility>
#include <vector>

#include "include/distance.h"

using PCL::CDistance;
using PCL::DU;

namespace
{
  // Metres in one of each unit (exact international definitions).
  std::vector<std::pair<DU, double>> const metresPerUnit = {
    {DU::METER, 1.0},          {DU::INCH, 0.0254},     {DU::YARD, 0.9144},     {DU::ANGSTOM, 1e-10},
    {DU::FATHOM, 1.8288},      {DU::FOOT, 0.3048},     {DU::LEAGUE, 4828.032}, {DU::MILE, 1609.344},
  };
}

TEST(PCL_distance, defaultUnitIsMetre)
{
  EXPECT_DOUBLE_EQ(CDistance(12.5)(DU::METER), 12.5);
}

TEST(PCL_distance, eachUnitToMetresAndBack)
{
  for (auto const &[unit, metres] : metresPerUnit)
  {
    CDistance const d(3.0, unit);
    EXPECT_DOUBLE_EQ(d(DU::METER), 3.0 * metres) << static_cast<int>(unit);
    EXPECT_DOUBLE_EQ(d(unit), 3.0) << static_cast<int>(unit);
  }
}

TEST(PCL_distance, convertBetweenUnits)
{
  EXPECT_DOUBLE_EQ(CDistance::convert(1.0, DU::MILE, DU::FOOT), 5280.0);
  EXPECT_DOUBLE_EQ(CDistance::convert(1.0, DU::YARD, DU::INCH), 36.0);
  EXPECT_DOUBLE_EQ(CDistance::convert(1.0, DU::FATHOM, DU::FOOT), 6.0);
  EXPECT_DOUBLE_EQ(CDistance::convert(1.0, DU::LEAGUE, DU::MILE), 3.0);
  EXPECT_DOUBLE_EQ(CDistance::convert(1.0, DU::METER, DU::ANGSTOM), 1e10);
  EXPECT_DOUBLE_EQ(CDistance::convert(0.0, DU::MILE, DU::METER), 0.0);
  EXPECT_DOUBLE_EQ(CDistance::convert(-2.0, DU::FOOT, DU::INCH), -24.0);
}

TEST(PCL_distance, invalidUnitsThrow)
{
  EXPECT_THROW(CDistance(1.0, DU::NONE), GCL::runtime_error);
  EXPECT_THROW(CDistance(1.0, static_cast<DU>(99)), GCL::runtime_error);
  CDistance const d(1.0);
  EXPECT_THROW(d(DU::NONE), GCL::runtime_error);
  EXPECT_THROW(d(static_cast<DU>(99)), GCL::runtime_error);
  EXPECT_THROW(CDistance::convert(1.0, DU::METER, DU::NONE), GCL::runtime_error);
}
