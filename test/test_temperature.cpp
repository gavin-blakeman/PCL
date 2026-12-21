#include <gtest/gtest.h>

#include <GCL>

#include "include/temperature.h"

using PCL::CTemperature;

TEST(PCL_temperature, defaultUnitIsCelsius)
{
  CTemperature const t(25.0);
  EXPECT_DOUBLE_EQ(t(), 25.0);
  EXPECT_DOUBLE_EQ(t(PCL::TU_K), 298.15);
}

TEST(PCL_temperature, fixedPoints)
{
  // Freezing and boiling points of water in each scale.
  CTemperature const freezing(0.0, PCL::TU_C);
  EXPECT_DOUBLE_EQ(freezing(PCL::TU_K), 273.15);
  EXPECT_NEAR(freezing(PCL::TU_F), 32.0, 1e-12);
  EXPECT_NEAR(freezing(PCL::TU_R), 491.67, 1e-12);

  CTemperature const boiling(212.0, PCL::TU_F);
  EXPECT_NEAR(boiling(PCL::TU_C), 100.0, 1e-12);
  EXPECT_NEAR(boiling(PCL::TU_K), 373.15, 1e-12);

  CTemperature const absoluteZero(0.0, PCL::TU_R);
  EXPECT_DOUBLE_EQ(absoluteZero(PCL::TU_K), 0.0);
  EXPECT_NEAR(absoluteZero(PCL::TU_F), -459.67, 1e-12);
  EXPECT_DOUBLE_EQ(CTemperature(100.0, PCL::TU_K)(PCL::TU_K), 100.0);
}

TEST(PCL_temperature, convert)
{
  EXPECT_NEAR(CTemperature::convert(-40.0, PCL::TU_C, PCL::TU_F), -40.0, 1e-12);
  EXPECT_NEAR(CTemperature::convert(300.0, PCL::TU_K, PCL::TU_C), 26.85, 1e-12);
  EXPECT_NEAR(CTemperature::convert(491.67, PCL::TU_R, PCL::TU_C), 0.0, 1e-12);
}

TEST(PCL_temperature, copyAssignAndEquality)
{
  CTemperature const a(20.0, PCL::TU_C);
  CTemperature b(a);
  EXPECT_TRUE(b == a);
  EXPECT_TRUE(a == 293.15);
  EXPECT_FALSE(a == 20.0);   // Comparison is against the stored kelvin value.

  CTemperature c(0.0, PCL::TU_K);
  EXPECT_FALSE(c == a);
  c = a;
  EXPECT_TRUE(c == a);
}

TEST(PCL_temperature, invalidUnitsThrow)
{
  EXPECT_THROW(CTemperature(1.0, PCL::TU_NONE), GCL::runtime_error);
  EXPECT_THROW(CTemperature(1.0, static_cast<PCL::ETemperatureUnits>(99)), GCL::runtime_error);
  CTemperature const t(1.0);
  EXPECT_THROW(t(PCL::TU_NONE), GCL::runtime_error);
  EXPECT_THROW(t(static_cast<PCL::ETemperatureUnits>(99)), GCL::runtime_error);
}
