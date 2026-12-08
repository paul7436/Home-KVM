#ifndef VM_H
#define VM_H

#include <stddef.h>

struct vm {
  int desc;
  int vm_desc;
  void *data;
  size_t data_size;
};

int init(struct vm *vm);

void destroy(struct vm *vm);

#endif /* VM_H */
