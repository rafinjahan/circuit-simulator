Building problems:

- cmake broken

- readme doesn't mention submodule update


working build instructions:

```bash
git clone git@version.aalto.fi:cpp-2025/circuit-simulator-3.git
cd circuit-simulator-3
git checkout toikkah2-fix-build-for-grading
git submodule update --init --recursive
cmake -B build -S .
cmake --build build -- -j 8
```
