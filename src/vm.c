#include "vm.h"

#include <fcntl.h>
#include <linux/kvm.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>

int init(struct vm *vm) {
  vm->desc = -1;
  vm->vm_desc = -1;
  vm->data = NULL;
  vm->data_size = 0;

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
    vm->data = NULL;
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
  vm->data = NULL;
err_close_vm_desc:
  close(vm->vm_desc);
  vm->vm_desc = -1;
err_close_desc:
  close(vm->desc);
  vm->desc = -1;
  vm->data_size = 0;
  return -1;
}

int copy_to_guest(struct vm *vm, uint64_t guest_phys_addr, const void *src,
                  size_t size) {
  if (vm->data == NULL) {
    fprintf(stderr, "copy_to_guest: guest memory is not mapped\n");
    return -1;
  }
  if (guest_phys_addr > vm->data_size ||
      size > vm->data_size - guest_phys_addr) {
    fprintf(stderr,
            "copy_to_guest: range [0x%llx, +0x%zx) exceeds guest memory "
            "(0x%zx bytes)\n",
            (unsigned long long)guest_phys_addr, size, vm->data_size);
    return -1;
  }

  memcpy((uint8_t *)vm->data + guest_phys_addr, src, size);
  return 0;
}

void destroy(struct vm *vm) {
  if (vm->data != NULL) {
    munmap(vm->data, vm->data_size);
    vm->data = NULL;
    vm->data_size = 0;
  }
  if (vm->vm_desc >= 0) {
    close(vm->vm_desc);
    vm->vm_desc = -1;
  }
  if (vm->desc >= 0) {
    close(vm->desc);
    vm->desc = -1;
  }
}
