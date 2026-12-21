#include <gtest/gtest.h>

#include <GCL>

#include <utility>
#include <vector>

#include "include/pressure.h"

using PCL::CPressure;
using PCL::PU;

TEST(PCL_pressure, defaultUnitIsPascal)
{
  CPressure const p(101325.0);
  EXPECT_DOUBLE_EQ(p(), 101325.0);
  EXPECT_DOUBLE_EQ(p(PU::PA), 101325.0);
}

TEST(PCL_pressure, eachUnitToPascalsAndBack)
{
  // Pascals per unit as defined in PCL constants.
  std::vector<std::pair<PU, double>> const pascalsPerUnit = {
    {PU::PA, 1.0},      {PU::BAR, 1e5},   {PU::ATM, 101325.0},
    {PU::TORR, 133.322}, {PU::PSI, 6894.757293168361}, {PU::INHG, 3386.389},
  };
  for (auto const &[unit, pascals] : pascalsPerUnit)
  {
    CPressure const p(2.0, unit);
    EXPECT_DOUBLE_EQ(p(PU::PA), 2.0 * pascals) << static_cast<int>(unit);
    EXPECT_DOUBLE_EQ(p(unit), 2.0) << static_cast<int>(unit);
  }
}

TEST(PCL_pressure, convertBetweenUnits)
{
  EXPECT_DOUBLE_EQ(CPressure::convert(1.0, PU::ATM, PU::BAR), 1.01325);
  EXPECT_NEAR(CPressure::convert(1.0, PU::ATM, PU::TORR), 760.0, 0.01);
  EXPECT_NEAR(CPressure::convert(1.0, PU::ATM, PU::PSI), 14.696, 0.001);
  EXPECT_NEAR(CPressure::convert(1.0, PU::ATM, PU::INHG), 29.921, 0.001);
}

TEST(PCL_pressure, equality)
{
  CPressure const a(1.0, PU::BAR);
  CPressure const b(100000.0, PU::PA);
  CPressure const c(1.0, PU::ATM);
  EXPECT_TRUE(a == b);
  EXPECT_FALSE(a == c);
  EXPECT_TRUE(a == 100000.0);
  EXPECT_FALSE(a == 1.0);
}

TEST(PCL_pressure, invalidUnitsThrow)
{
  EXPECT_THROW(CPressure(1.0, PU::NONE), GCL::runtime_error);
  EXPECT_THROW(CPressure(1.0, static_cast<PU>(99)), GCL::runtime_error);
  CPressure const p(1.0);
  EXPECT_THROW(p(PU::NONE), GCL::runtime_error);
  EXPECT_THROW(p(static_cast<PU>(99)), GCL::runtime_error);
}
