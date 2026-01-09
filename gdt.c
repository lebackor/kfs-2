#include "gdt.h"

static struct gdt_entry gdt[7] = {0}; // 6 segments sujet + segment null
static struct gdtr gdtr = {0};

struct gdt_entry make_segment_desc(uint32_t base, uint32_t limit, uint8_t flag, uint8_t access) {
    struct gdt_entry segment_desc = {0};

    segment_desc.base_low = (uint16_t)base & 0xFFFF;
    segment_desc.base_middle = (uint8_t)((base >> 16) & 0xFF);
    segment_desc.base_high = (uint8_t)((base >> 24) & 0xFF);
    segment_desc.limit_low = (uint16_t)limit & 0xFFFF;
    segment_desc.access_byte = access;
    uint8_t limit_high = (uint8_t)(limit >> 16) & 0xF;
    segment_desc.limit_high_flag = limit_high | (flag << 4);

    return segment_desc;
}

void init_gdt() {
    gdtr.gdt_address = gdt;
    gdtr.gdt_limit = 55;

    gdt[0] = make_segment_desc(0x0000, 0x0000, 0x00, 0x00);
    gdt[1] = make_segment_desc(0, 0xFFFFF, 0xC, 0x9A); // Kernel code ->  limit (4GiO), flag (00001100), access (10011010)
    gdt[2] = make_segment_desc(0, 0xFFFFF, 0xC, 0x92); // Kernel Data -> limit (4GiO), flag (00001100), access (10010010)
    gdt[3] = make_segment_desc(0, 0xFFFFF, 0xC, 0x92); // Kernel stack -> limit (4GiO), flag (00001100), access (10010010)
    gdt[4] = make_segment_desc(0, 0xFFFFF, 0xC, 0xFA); // User code -> limit (4GiO), flag (00001100), access (11111010)
    gdt[5] = make_segment_desc(0, 0xFFFFF, 0xC, 0xF2); // User Data -> limit (4GiO), flag (00001100), access (11110010)
    gdt[6] = make_segment_desc(0, 0xFFFFF, 0xC, 0xF2); // User stack -> limit (4GiO), flag (00001100), access (11110010)

    load_gdt(&gdtr);
}