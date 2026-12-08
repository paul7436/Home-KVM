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
  destroy(&vm_instance);

  printf("Home-KVM: target file: %s\n", argv[1]);
  return EXIT_SUCCESS;
}