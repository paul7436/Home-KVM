#include "vm.h"

#include <fcntl.h>
#include <linux/kvm.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>

int init(struct vm *vm) {
  vm->desc = open("/dev/kvm", O_RDWR | O_CLOEXEC);
  if (vm->desc < 0) {
    perror("open /dev/kvm");
    return -1;
  }
  int version = ioctl(vm->desc, KVM_GET_API_VERSION, 0);
  if (version < 0) {
    perror("KVM_GET_API_VERSION");
    goto err_close_desc;
  }
  if (version != KVM_API_VERSION) {
    fprintf(stderr, "unexpected KVM API version: %d (expected %d)\n", version,
            KVM_API_VERSION);
    goto err_close_desc;
  }
  vm->vm_desc = ioctl(vm->desc, KVM_CREATE_VM, 0);
  if (vm->vm_desc < 0) {
    perror("KVM_CREATE_VM");
    goto err_close_desc;
  }
  vm->data_size = 2 * 1024 * 1024;
  vm->data = mmap(NULL, vm->data_size, PROT_READ | PROT_WRITE,
                  MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (vm->data == MAP_FAILED) {
    perror("mmap");
    goto err_close_vm_desc;
  }

  struct kvm_userspace_memory_region region = {
      .slot = 0,
      .guest_phys_addr = 0,
      .memory_size = vm->data_size,
      .userspace_addr = (uint64_t)vm->data,
  };

  if (ioctl(vm->vm_desc, KVM_SET_USER_MEMORY_REGION, &region) < 0) {
    perror("KVM_SET_USER_MEMORY_REGION");
    goto err_munmap;
  }

  return 0;
err_munmap:
  munmap(vm->data, vm->data_size);
err_close_vm_desc:
  close(vm->vm_desc);
err_close_desc:
  close(vm->desc);
  return -1;
}

void destroy(struct vm *vm) {
  if (vm->desc >= 0) {
    munmap(vm->data, vm->data_size);
    close(vm->vm_desc);
    close(vm->desc);
  }
}