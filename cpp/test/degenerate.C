#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

#include "Seb.h"

template <std::size_t N>
bool check_ball(const char* name, const double (&coords)[N][3], double expected)
{
  std::vector<Seb::Point<double>> points;
  for (const auto& row : coords)
    points.emplace_back(3, row);

  Seb::Smallest_enclosing_ball<double> ball(3, points);
  const double radius = ball.radius();
  auto center = ball.center_begin();
  double farthest = 0.0;
  for (const auto& row : coords) {
    double squared = 0.0;
    for (std::size_t i = 0; i < 3; ++i) {
      const double delta = row[i] - center[i];
      squared += delta * delta;
    }
    farthest = std::max(farthest, std::sqrt(squared));
  }

  const double tolerance = 1e-10;
  if (std::abs(radius - expected) <= tolerance &&
      farthest <= radius + tolerance)
    return true;

  std::cerr << name << ": expected radius " << expected << ", got "
            << radius << " with farthest point " << farthest << '\n';
  return false;
}

int main()
{
  const double x = std::sqrt(0.75);
  const double cap[][3] = {
    {x, 0, 0.5}, {-x / 2, 0.75, 0.5}, {-x / 2, -0.75, 0.5}, {0, 0, 1}
  };
  const double rounded_boundary[][3] = {
    {-1, -4, -4}, {0, -4, 4}, {-1, -5, 4}, {-4, -1, 4}
  };
  const double duplicate[][3] = {
    {3, -2, 2}, {-5, 4, -2}, {5, -5, 1}, {2, 1, 0}, {5, -3, 5}, {-5, 4, -2}
  };

  bool ok = check_ball("cospherical cap", cap, x);
  ok &= check_ball("rounded boundary", rounded_boundary, std::sqrt(4059.0) / 14);
  ok &= check_ball("duplicate support point", duplicate, 7.069188957624294);
  return ok ? 0 : 1;
}
