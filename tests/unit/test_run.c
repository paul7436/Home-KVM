#include "run.h"
#include "vcpu.h"
#include "vm.h"

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define ENTRY 0x1000

static struct vm g_vm;
static struct vcpu g_vcpu;
static int g_started = 0;

static void start_guest(const uint8_t *code, size_t size) {
  if (access("/dev/kvm", R_OK | W_OK) != 0)
    cr_skip_test("/dev/kvm is not available");

  cr_assert_eq(init(&g_vm), 0);
  cr_assert_eq(init_vcpu(&g_vm, &g_vcpu), 0);
  g_started = 1;
  cr_assert_eq(copy_to_guest(&g_vm, ENTRY, code, size), 0);
  cr_assert_eq(setup_regs(&g_vcpu, ENTRY), 0);
}

static void stop_guest(void) {
  if (g_started) {
    destroy_vcpu(&g_vcpu);
    destroy(&g_vm);
  }
}

Test(vcpu, setup_regs_sets_entry_point, .fini = stop_guest) {
  const uint8_t code[] = {0xf4}; /* hlt */
  start_guest(code, sizeof(code));

  struct kvm_regs regs;
  cr_assert_eq(ioctl(g_vcpu.desc, KVM_GET_REGS, &regs), 0);
  cr_assert_eq(regs.rip, ENTRY);
  cr_assert_eq(regs.rflags, 0x2);
}

Test(run, hlt_stops_cleanly, .fini = stop_guest) {
  const uint8_t code[] = {0xf4}; /* hlt */
  start_guest(code, sizeof(code));

  cr_assert_eq(run_vcpu(&g_vcpu), 0);
}

Test(run, serial_prints_one_char, .init = cr_redirect_stdout,
     .fini = stop_guest) {
  const uint8_t code[] = {0xba, 0xf8, 0x03, 0xb0, 'A', 0xee, 0xf4};
  start_guest(code, sizeof(code));

  cr_assert_eq(run_vcpu(&g_vcpu), 0);
  fflush(stdout);
  cr_assert_stdout_eq_str("A");
}

Test(run, serial_prints_several_chars, .init = cr_redirect_stdout,
     .fini = stop_guest) {
  const uint8_t code[] = {0xba, 0xf8, 0x03, 0xb0, 'O',
                          0xee, 0xb0, 'K',  0xee, 0xf4};
  start_guest(code, sizeof(code));

  cr_assert_eq(run_vcpu(&g_vcpu), 0);
  fflush(stdout);
  cr_assert_stdout_eq_str("OK");
}

Test(run, unknown_port_is_rejected, .fini = stop_guest) {
  const uint8_t code[] = {0xba, 0x80, 0x00, 0xb0, 0x01, 0xee, 0xf4};
  start_guest(code, sizeof(code));

  cr_assert_eq(run_vcpu(&g_vcpu), -1);
}

Test(run, port_read_is_rejected, .fini = stop_guest) {
  const uint8_t code[] = {0xba, 0xf8, 0x03, 0xec, 0xf4};
  start_guest(code, sizeof(code));

  cr_assert_eq(run_vcpu(&g_vcpu), -1);
}