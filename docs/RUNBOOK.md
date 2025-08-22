Build & run
===========

Configure & build (Ninja recommended):

```bash
cmake --preset default
cmake --build --preset default
ctest --preset default
```

Run apps:

```bash
./build/default/src/traderd
./build/default/src/replayer
```

