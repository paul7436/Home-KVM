#ifndef VCPU_H
#define VCPU_H

#include "vm.h"

#include <linux/kvm.h>
#include <stddef.h>

struct vcpu {
  int desc;
  struct kvm_run *run;
  size_t run_size;
};

int init_vcpu(struct vm *vm, struct vcpu *vcpu);
void destroy_vcpu(struct vcpu *vcpu);

#endif /*VCPU_H*/