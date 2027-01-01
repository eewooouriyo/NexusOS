#include <nexus/interrupts.h>
#include <nexus/io.h>
#include <stdint.h>

struct idt_entry {
    uint16_t base_low;
    uint16_t selector;
    uint8_t zero;
    uint8_t flags;
    uint16_t base_high;
} __attribute__((packed));

struct idt_pointer {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

static struct idt_entry idt[256];
static struct idt_pointer idtr;
static irq_handler_t handlers[16];

extern void idt_load(const struct idt_pointer *pointer);
extern void irq0_stub(void);
extern void irq1_stub(void);
extern void irq2_stub(void);
extern void irq3_stub(void);
extern void irq4_stub(void);
extern void irq5_stub(void);
extern void irq6_stub(void);
extern void irq7_stub(void);
extern void irq8_stub(void);
extern void irq9_stub(void);
extern void irq10_stub(void);
extern void irq11_stub(void);
extern void irq12_stub(void);
extern void irq13_stub(void);
extern void irq14_stub(void);
extern void irq15_stub(void);

static void idt_set_gate(uint8_t vector, uintptr_t base)
{
    idt[vector].base_low = (uint16_t)(base & 0xFFFF);
    idt[vector].base_high = (uint16_t)((base >> 16) & 0xFFFF);
    idt[vector].selector = 0x08;
    idt[vector].zero = 0;
    idt[vector].flags = 0x8E;
}

static void pic_remap(void)
{
    uint8_t master_mask = inb(0x21);
    uint8_t slave_mask = inb(0xA1);

    outb(0x20, 0x11); io_wait();
    outb(0xA0, 0x11); io_wait();
    outb(0x21, 0x20); io_wait();
    outb(0xA1, 0x28); io_wait();
    outb(0x21, 0x04); io_wait();
    outb(0xA1, 0x02); io_wait();
    outb(0x21, 0x01); io_wait();
    outb(0xA1, 0x01); io_wait();

    outb(0x21, (uint8_t)(master_mask & ~0x03u));
    outb(0xA1, slave_mask);
}

void interrupts_initialize(void)
{
    static void (*const stubs[16])(void) = {
        irq0_stub, irq1_stub, irq2_stub, irq3_stub,
        irq4_stub, irq5_stub, irq6_stub, irq7_stub,
        irq8_stub, irq9_stub, irq10_stub, irq11_stub,
        irq12_stub, irq13_stub, irq14_stub, irq15_stub
    };

    for (unsigned int i = 0; i < 256; ++i) {
        idt[i].base_low = 0;
        idt[i].base_high = 0;
        idt[i].selector = 0;
        idt[i].zero = 0;
        idt[i].flags = 0;
    }

    for (uint8_t i = 0; i < 16; ++i)
        idt_set_gate((uint8_t)(0x20 + i), (uintptr_t)stubs[i]);

    idtr.limit = (uint16_t)(sizeof(idt) - 1);
    idtr.base = (uint32_t)(uintptr_t)&idt;
    idt_load(&idtr);
    pic_remap();
}

void irq_register_handler(uint8_t irq, irq_handler_t handler)
{
    if (irq < 16)
        handlers[irq] = handler;
}

void irq_dispatch(uint32_t irq)
{
    if (irq >= 16)
        return;

    if (irq == 1) {
        uint8_t scancode = inb(0x60);
        extern void keyboard_handle_scancode(uint8_t scancode);
        keyboard_handle_scancode(scancode);
    }

    if (handlers[irq])
        handlers[irq]();

    if (irq >= 8)
        outb(0xA0, 0x20);
    outb(0x20, 0x20);
}
