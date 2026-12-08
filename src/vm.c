#include "vm.h"

#include <fcntl.h>
#include <linux/kvm.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

int init(struct vm *vm) {
  vm->desc = open("/dev/kvm", O_RDWR | O_CLOEXEC);
  int version = ioctl(vm->desc, KVM_GET_API_VERSION, 0);
  if (version < 0) {
    perror("KVM_GET_API_VERSION");
    close(vm->desc);
    return -1;
  }
  if (version != KVM_API_VERSION) {
    fprintf(stderr, "unexpected KVM API version: %d (expected %d)\n", version,
            KVM_API_VERSION);
    close(vm->desc);
    return -1;
  }
  return 0;
}

void destroy(struct vm *vm) {
  if (vm->desc >= 0) {
    close(vm->desc);
  }
}