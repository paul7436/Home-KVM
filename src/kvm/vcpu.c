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

int setup_regs(struct vcpu *vcpu, uint64_t entry) {
  struct kvm_sregs sregs;
  if (ioctl(vcpu->desc, KVM_GET_SREGS, &sregs) < 0) {
    perror("KVM_GET_SREGS");
    return -1;
  }
  sregs.cs.base = 0;
  sregs.cs.selector = 0;
  if (ioctl(vcpu->desc, KVM_SET_SREGS, &sregs) < 0) {
    perror("KVM_SET_SREGS");
    return -1;
  }

  struct kvm_regs regs = {
      .rip = entry,
      .rflags = 0x2,
  };
  if (ioctl(vcpu->desc, KVM_SET_REGS, &regs) < 0) {
    perror("KVM_SET_REGS");
    return -1;
  }
  return 0;
}
