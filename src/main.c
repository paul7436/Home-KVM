#include "vcpu.h"
#include "vm.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
  struct vm vm_instance;
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }
    if (init(&vm_instance) < 0) {
    fprintf(stderr, "Failed to initialize VM\n");
    return EXIT_FAILURE;
  }

  struct vcpu vcpu_instance;
  if (init_vcpu(&vcpu_instance, &vm_instance) < 0) {
    destroy(&vm_instance);
    return EXIT_FAILURE;
  }

  printf("Home-KVM: target file: %s\n", argv[1]);

  destroy_vcpu(&vcpu_instance);
  destroy(&vm_instance);
  return EXIT_SUCCESS;
}