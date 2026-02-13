find src -type f \( \
  -name "*.c" -o \
  -name "*.cxx" -o \
  -name "*.c++" -o \
  -name "*.h" -o \
  -name "*.hpp" -o \
  -name "*.h++" \
\) -exec clang-format -i {} +
