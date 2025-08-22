Latency practices
=================

- CPU pinning, NUMA awareness, hugepages.
- Avoid heap allocs in hot loops; use arenas and fixed vectors.
- Build flags: -O3 -march=native -fno-exceptions -fno-rtti -ffast-math (guarded).

