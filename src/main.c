#include "vcpu.h"
#include "vm.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define GUEST_ENTRY 0x1000

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  struct vm vm_instance;
  if (init(&vm_instance) < 0) {
    fprintf(stderr, "Failed to initialize VM\n");
    return EXIT_FAILURE;
  }

  struct vcpu vcpu_instance;
  if (init_vcpu(&vm_instance, &vcpu_instance) < 0)
    goto err_destroy_vm;

  const uint8_t code[] = {0xba, 0xf8, 0x03, 0xb0, 'A', 0xee, 0xf4};
  if (copy_to_guest(&vm_instance, GUEST_ENTRY, code, sizeof(code)) < 0)
    goto err_destroy_vcpu;

  if (setup_regs(&vcpu_instance, GUEST_ENTRY) < 0)
    goto err_destroy_vcpu;

  printf("Home-KVM: target file: %s\n", argv[1]);

  destroy_vcpu(&vcpu_instance);
  destroy(&vm_instance);
  return EXIT_SUCCESS;

err_destroy_vcpu:
  destroy_vcpu(&vcpu_instance);
err_destroy_vm:
  destroy(&vm_instance);
  return EXIT_FAILURE;
}