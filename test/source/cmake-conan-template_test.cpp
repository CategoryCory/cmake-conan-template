#include <catch2/catch_test_macros.hpp>

#include "lib.hpp"

TEST_CASE("Name is cmake-conan-template", "[library]")
{
  auto const lib = library {};
  REQUIRE(lib.name == "cmake-conan-template");
}
