#include "run.h"

#include <stdio.h>
#include <sys/ioctl.h>

#define SERIAL_PORT 0x3f8

static int handle_io(struct kvm_run *run) {
  if (run->io.direction != KVM_EXIT_IO_OUT || run->io.port != SERIAL_PORT ||
      run->io.size != 1 || run->io.count != 1) {
    fprintf(stderr, "unhandled I/O on port 0x%x\n", run->io.port);
    return -1;
  }
  putchar(*((char *)run + run->io.data_offset));
  return 0;
}

static void report_fatal_exit(struct kvm_run *run) {
  switch (run->exit_reason) {
  case KVM_EXIT_SHUTDOWN:
    fprintf(stderr, "KVM_EXIT_SHUTDOWN (triple fault?)\n");
    break;
  case KVM_EXIT_FAIL_ENTRY:
    fprintf(stderr, "KVM_EXIT_FAIL_ENTRY: reason 0x%llx\n",
            (unsigned long long)run->fail_entry.hardware_entry_failure_reason);
    break;
  case KVM_EXIT_INTERNAL_ERROR:
    fprintf(stderr, "KVM_EXIT_INTERNAL_ERROR: suberror 0x%x\n",
            run->internal.suberror);
    break;
  default:
    fprintf(stderr, "unexpected exit reason %u\n", run->exit_reason);
  }
}

int run_vcpu(struct vcpu *vcpu) {
  for (;;) {
    if (ioctl(vcpu->desc, KVM_RUN, 0) < 0) {
      perror("KVM_RUN");
      return -1;
    }

    switch (vcpu->run->exit_reason) {
    case KVM_EXIT_IO:
      if (handle_io(vcpu->run) < 0)
        return -1;
      break;
    case KVM_EXIT_HLT:
      return 0;
    default:
      report_fatal_exit(vcpu->run);
      return -1;
    }
  }
}