#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <kernel/kheap.h>
#include <kernel/paging.h>
#include <kernel/panic.h>
#include <kernel/pmm.h>

#define KERNEL_HEAP_START 0xD0000000U
#define KHEAP_ALIGNMENT 16U

static uint32_t heap_next;
static uint32_t heap_mapped_end;

static void kheap_map_next_page(void)
{
    uint32_t physical_page = pmm_allocate_page();

    paging_map_page(heap_mapped_end, physical_page, PAGING_FLAG_WRITABLE);

    memset((void *)heap_mapped_end, 0, PAGE_SIZE);

    heap_mapped_end += PAGE_SIZE;
}

void *kmalloc(size_t size)
{
    if (size == 0)
    {
        return NULL;
    }

    if (size > UINT32_MAX - (KHEAP_ALIGNMENT - 1U))
    {
        kernel_panic("Kernel heap allocation is too large");
    }

    size_t aligned_size = (size + KHEAP_ALIGNMENT - 1U) & ~(KHEAP_ALIGNMENT - 1U);

    uint32_t allocation_start = heap_next;
    uint32_t allocation_end = allocation_start + aligned_size;

    if (allocation_end < allocation_start)
    {
        kernel_panic("Kernel heap address overflow");
    }

    while (heap_mapped_end < allocation_end)
    {
        kheap_map_next_page();
    }

    heap_next = allocation_end;
    return (void *)allocation_start;
}

void kheap_initialise(void)
{
    heap_next = KERNEL_HEAP_START;
    heap_mapped_end = KERNEL_HEAP_START;
}
