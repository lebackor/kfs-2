#include "gdt.h"

// Safe zone pour la GDT a cette adresse rien ne se passe
#define GDT_ADDRESS 0x00000800
static struct gdt_entry *gdt = (struct gdt_entry *)GDT_ADDRESS;
static struct gdtr gdtr = {0};

/*
- base + limit taille du segment
- flag: 
    - bit 7 -> Granularite de 4Ko si 1  limite multiplie par 4096octects pour atteindre 4Go
    - bit 6 -> Mode 32 bits
    - bit 5-4 -> utilise que pour du 64bit
- access:
    - bit 7 -> Present: 1 si le segment est bien present en memoire RAM (toujours 1)
    - bit 6-5 -> DPL (Descriptor Privilege Level, Ring): 00 Ring 0 (Kernel) et 11 Ring 3 (User)
    - bit 4 -> Descriptor Type: 1 si segemnt Code ou Data. 0 segment systeme
    - bit 3 -> Executable: 1 Pour un segment de code (executable par le processeur), 0 pour un segment data / stack (non executable)
    - bit 2 si segment code -> Conforming: 0 le code n'est executer que par son Ring. 1 permet a un Ring inferieur d'executer ce code sans changer de niveau de privilege
    - bit 1 si segment code -> Readable: 1 Lecture autorisee (lire les constante et tables stocke dans le code). 0 Execution seul pas de lecture
    - bit 0 si segment code -> Accessed: Mis a 0 de abse et quand le CPU utilise il le met a 1
    - bit 2 si segment data/stack -> Expand: 0 le segment gramdit vers le haut (normal). 1 le segment grandit vers le bas.
    - bit 1 si segment data/stack ->Writable: 1 ecriture autorise (push sur la pile, modifier les variable). 0 Lecture seule
    - bit 0 si segment data/stack -> Accessed: 0 de base, passe a 1 par le CPU


Octet 0-1 : limit_low (bits 0-15)
Octet 2-3 : base_low (bits 0-15)
Octet 4   : base_middle (bits 16-23)
Octet 5   : access_byte (les droits Ring 0/3, Code/Data)
Octet 6   : flags (4 bits) + limit_high (4 bits)
Octet 7   : base_high (bits 24-31)
*/
struct gdt_entry make_segment_desc(uint32_t base, uint32_t limit, uint8_t flag, uint8_t access) {
    struct gdt_entry segment_desc = {0};

    segment_desc.base_low = (uint16_t)base & 0xFFFF; // Les 16 premiers bits de la base
    segment_desc.base_middle = (uint8_t)((base >> 16) & 0xFF); // Les 8 bits du milieu
    segment_desc.base_high = (uint8_t)((base >> 24) & 0xFF); // Les 8 derniers bits
    segment_desc.limit_low = (uint16_t)limit & 0xFFFF; // Les 16 premiers bits de la limite
    segment_desc.access_byte = access; // L'octet des droits
    uint8_t limit_high = (uint8_t)(limit >> 16) & 0xF; // Les 4 derniers bits de la limite
    segment_desc.limit_high_flag = limit_high | (flag << 4); // Fusionne flags et limite haute

    return segment_desc;
}

void init_gdt() {
    gdtr.gdt_address = GDT_ADDRESS;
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