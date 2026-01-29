#include "gdt.h"

// Fonction ASM définie dans boot.S
extern void load_gdt(struct gdtr *gdtr_ptr);

// GDT placée dans une section spéciale qui sera à l'adresse 0x800 via le linker
__attribute__((section(".gdt"))) static struct gdt_entry gdt[7] = {
    0}; // 6 segments sujet + segment null

static struct gdtr gdtr = {0};

struct gdt_entry make_segment_desc(uint32_t base, uint32_t limit, uint8_t flag,
                                   uint8_t access) {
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
  gdtr.gdt_address = (uint32_t)gdt; // Cast explicite pour éviter warning
  gdtr.gdt_limit = 55;              // 7 entrées * 8 octets - 1 = 55

  gdt[0] = make_segment_desc(0x0000, 0x0000, 0x00, 0x00); // Null descriptor
  gdt[1] = make_segment_desc(
      0, 0xFFFFF, 0xC,
      0x9A); // Kernel code -> limit (4GiO), flag (00001100), access (10011010)
  gdt[2] = make_segment_desc(
      0, 0xFFFFF, 0xC,
      0x92); // Kernel Data -> limit (4GiO), flag (00001100), access (10010010)
  gdt[3] = make_segment_desc(
      0, 0xFFFFF, 0xC,
      0x92); // Kernel stack -> limit (4GiO), flag (00001100), access (10010010)
  gdt[4] = make_segment_desc(
      0, 0xFFFFF, 0xC,
      0xFA); // User code -> limit (4GiO), flag (00001100), access (11111010)
  gdt[5] = make_segment_desc(
      0, 0xFFFFF, 0xC,
      0xF2); // User Data -> limit (4GiO), flag (00001100), access (11110010)
  gdt[6] = make_segment_desc(
      0, 0xFFFFF, 0xC,
      0xF2); // User stack -> limit (4GiO), flag (00001100), access (11110010)

  load_gdt(&gdtr);
}

// Déclaration externe de printk (défini dans kernel.c)
void printk(const char *format, ...);

// Affiche la stack du kernel de manière lisible
// Parcourt les stack frames via les base pointers (EBP)
void print_stack(void) {
  uint32_t *ebp;
  uint32_t eip;
  int frame = 0;

  // Récupère le base pointer actuel
  __asm__ volatile("mov %%ebp, %0" : "=r"(ebp));

  printk("\n=== Kernel Stack Trace ===\n");
  printk("Current EBP: 0x%x\n", (uint32_t)ebp);
  printk("--------------------------\n");

  // Parcours des stack frames
  // Chaque frame: [EBP] = ancien EBP, [EBP+4] = adresse de retour (EIP)
  while (ebp != 0 &&
         frame < 20) {         // Limite à 20 frames pour éviter boucle infinie
    uint32_t old_ebp = ebp[0]; // Ancien base pointer
    eip = ebp[1];              // Adresse de retour

    printk("Frame #%d:\n", frame);
    printk("  EBP: 0x%x\n", (uint32_t)ebp);
    printk("  EIP (return addr): 0x%x\n", eip);

    // Affiche quelques valeurs sur la stack pour debug
    printk("  Stack values: ");
    for (int i = 2; i < 6 && ebp + i; i++) {
      printk("0x%x ", ebp[i]);
    }
    printk("\n");

    // Passe au frame précédent
    ebp = (uint32_t *)old_ebp;
    frame++;

    // Vérifie que le pointeur est valide (dans une zone mémoire raisonnable)
    if ((uint32_t)ebp < 0x1000 || (uint32_t)ebp > 0xFFFFFF00) {
      break;
    }
  }

  printk("--------------------------\n");
  printk("Total frames: %d\n", frame);
  printk("=== End Stack Trace ===\n\n");
}