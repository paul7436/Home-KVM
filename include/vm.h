#ifndef VM_H
#define VM_H

struct vm {
  int desc;
};

int init(struct vm *vm);

void destroy(struct vm *vm);

#endif /* VM_H */
