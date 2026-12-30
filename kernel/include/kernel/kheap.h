#ifndef KERNEL_KHEAP_H
#define KERNEL_KHEAP_H

#include <stddef.h>

void kheap_initialise(void);
void *kmalloc(size_t size);

#endif
