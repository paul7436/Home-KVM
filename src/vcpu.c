#include "vcpu.h"

#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>

int init_vcpu(struct vm *vm, struct vcpu *vcpu) {
  vcpu->desc = -1;
  vcpu->run = NULL;
  vcpu->run_size = 0;

  int size = ioctl(vm->desc, KVM_GET_VCPU_MMAP_SIZE, 0);
  if (size < 0) {
    perror("KVM_GET_VCPU_MMAP_SIZE");
    return -1;
  }
  vcpu->run_size = size;

  vcpu->desc = ioctl(vm->vm_desc, KVM_CREATE_VCPU, 0);
  if (vcpu->desc < 0) {
    perror("KVM_CREATE_VCPU");
    vcpu->run_size = 0;
    return -1;
  }

  vcpu->run = mmap(NULL, vcpu->run_size, PROT_READ | PROT_WRITE, MAP_SHARED,
                   vcpu->desc, 0);
  if (vcpu->run == MAP_FAILED) {
    perror("mmap kvm_run");
    vcpu->run = NULL;
    goto err_close_desc;
  }

  return 0;

err_close_desc:
  close(vcpu->desc);
  vcpu->desc = -1;
  vcpu->run_size = 0;
  return -1;
}

void destroy_vcpu(struct vcpu *vcpu) {
  if (vcpu->run != NULL) {
    munmap(vcpu->run, vcpu->run_size);
    vcpu->run = NULL;
    vcpu->run_size = 0;
  }
  if (vcpu->desc >= 0) {
    close(vcpu->desc);
    vcpu->desc = -1;
  }
}
