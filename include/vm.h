#ifndef VM_H
#define VM_H

#include <stddef.h>
#include <stdint.h>

struct vm {
  int desc;
  int vm_desc;
  void *data;
  size_t data_size;
};

int init(struct vm *vm);

int copy_to_guest(struct vm *vm, uint64_t guest_phys_addr, const void *src,
                  size_t size);

void destroy(struct vm *vm);

#endif /* VM_H */
