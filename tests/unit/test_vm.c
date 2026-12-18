#include "vm.h"

#include <criterion/criterion.h>
#include <stdint.h>

#define RAM_SIZE 0x2000

Test(copy_to_guest, in_bounds) {
  uint8_t ram[RAM_SIZE] = {0};
  struct vm vm = {.data = ram, .data_size = RAM_SIZE};
  const uint8_t code[] = {0xf4};

  cr_assert_eq(copy_to_guest(&vm, 0x1000, code, sizeof(code)), 0);
  cr_assert_eq(ram[0x1000], 0xf4);
}

Test(copy_to_guest, up_to_last_byte) {
  uint8_t ram[RAM_SIZE] = {0};
  struct vm vm = {.data = ram, .data_size = RAM_SIZE};
  const uint8_t code[] = {0xaa, 0xbb};

  cr_assert_eq(copy_to_guest(&vm, RAM_SIZE - 2, code, sizeof(code)), 0);
  cr_assert_eq(ram[RAM_SIZE - 1], 0xbb);
}

Test(copy_to_guest, past_end_fails) {
  uint8_t ram[RAM_SIZE] = {0};
  struct vm vm = {.data = ram, .data_size = RAM_SIZE};
  const uint8_t code[] = {0xaa, 0xbb};

  cr_assert_eq(copy_to_guest(&vm, RAM_SIZE - 1, code, sizeof(code)), -1);
  cr_assert_eq(ram[RAM_SIZE - 1], 0);
}

Test(copy_to_guest, address_overflow_fails) {
  uint8_t ram[RAM_SIZE] = {0};
  struct vm vm = {.data = ram, .data_size = RAM_SIZE};
  const uint8_t code[] = {0xaa, 0xbb};

  cr_assert_eq(copy_to_guest(&vm, UINT64_MAX, code, sizeof(code)), -1);
}