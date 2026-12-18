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

void destroy(struct vm *vm);

int copy_to_guest(struct vm *vm, uint64_t guest_addr, const void *src,
                  size_t size);

#endif /* VM_H */
