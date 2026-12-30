#include <stdint.h>
#include <stdio.h>

#include <gdt/gdt.h>
#include <idt/idt.h>
#include <kernel/kheap.h>
#include <kernel/multiboot.h>
#include <kernel/paging.h>
#include <kernel/tty.h>

void kernel_main(uint32_t multiboot_magic, uint32_t multiboot_info_address)
{
    gdt_init(); // Initialises the GDT
    idt_init(); // Initialises the IDT

    terminal_init(); // Initialises the terminal emulator

    printf("Welcome to Newtonix!\n");

    multiboot_initialize(multiboot_magic, multiboot_info_address);

    paging_initialise();
    kheap_initialise();

    uint32_t *number = kmalloc(sizeof(uint32_t));
    uint8_t *buffer = kmalloc(5000);

    *number = 0x12345678;
    buffer[0] = 0xAA;
    buffer[4999] = 0xBB;

    printf("Heap number address: 0x%x\n", (uint32_t)number);
    printf("Heap number value:   0x%x\n", *number);
    printf("Buffer start:        0x%x\n", (uint32_t)buffer);
    printf("Buffer first byte:   0x%x\n", buffer[0]);
    printf("Buffer last byte:    0x%x\n", buffer[4999]);

    printf("Paging enabled.\n");

    printf("Kernel initialisation complete!\n");

    for (;;)
    {
        __asm__ volatile("hlt");
    }
}
