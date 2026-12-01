#include <syscall.h>
#include <stdio.h>
#include <stdint.h>

#define CHECK(condition) do { if (!(condition)) { printf("HEAP FAILURE line %d\n", __LINE__); exit(1); } } while (0)

int main(void) {
  unsigned char* base = sbrk(0);
  CHECK(base != (void*)-1 && ((uintptr_t)base % 4096) == 0);
  CHECK(sbrk(-1) == (void*)-1 && sbrk(0) == base);
  CHECK(sbrk(5000) == base);
  for (int i = 0; i < 5000; ++i) {
    CHECK(base[i] == 0);
    base[i] = (unsigned char)(i + 1);
  }
  CHECK(sbrk(-4999) == base + 5000);
  CHECK(sbrk(0) == base + 1 && base[0] == 1);
  CHECK(sbrk(4999) == base + 1);
  for (int i = 4096; i < 5000; ++i)
    CHECK(base[i] == 0);
  base[0] = 73;
  pid_t child = fork();
  CHECK(child >= 0);
  if (child == 0) {
    CHECK(sbrk(0) == base + 5000 && base[0] == 73);
    CHECK(sbrk(-5000) == base + 5000);
    CHECK(sbrk(-1) == (void*)-1);
    exit(42);
  }
  CHECK(wait(child) == 42 && sbrk(0) == base + 5000 && base[0] == 73);
  /* The workflow supplies 16 MiB RAM: force a genuine partial-allocation rollback. */
  CHECK(sbrk(64 * 1024 * 1024) == (void*)-1);
  CHECK(sbrk(0) == base + 5000 && base[0] == 73);
  CHECK(sbrk(INT32_MAX) == (void*)-1);
  CHECK(sbrk(INT32_MIN) == (void*)-1);
  CHECK(sbrk(4096) == base + 5000);
  base[9095] = 99;
  CHECK(sbrk(-9096) == base + 9096);
  CHECK(sbrk(0) == base);
  CHECK(sbrk(4096) == base);
  for (int i = 0; i < 4096; ++i)
    CHECK(base[i] == 0);
  puts("HEAP CONTRACT PASSED");
  return 0;
}
