#include <cstdio>
#include "core/rng.hpp"

int main() {
  core::Xoshiro256ss a(42), b(42);
  for (int i=0;i<1000;i++) {
    auto x=a.next(); auto y=b.next(); if (x!=y) return 1;
  }
  double u = a.next_uniform01();
  if (!(u>=0.0 && u<1.0)) return 2;
  return 0;
}


