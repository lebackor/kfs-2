#include <stdint.h>

// Pour limit et base on a plusieurs variable car pas assez de place dans une
// pour mettre la valeurs total. Pour limit on a 2 octect pour la valeur basse
// et plus loin un demi octect pour completer Pour base on a 2 octect pour la
// valeur basse + 1 octect milieu + plus loin 1 octect fin ce qui nous donne
// l'adresse complete sur 32bit (4octets) du debut du segment
// __attribute__((packed)) pour eviter que le compilateur ajoute du padding
// entre les variables (avec uint8_t a et uint32_t b le compilateur poourrais
// ajouter 3octects de padding apres a)
struct __attribute__((packed)) gdt_entry {
  uint16_t
      limit_low;     // Taille du segment bas (en octects si G = 0 sinon * 4KiB)
  uint16_t base_low; // Emplacement bas de l'adresse memoire du debut du segment
  uint8_t base_middle; // Emplacement middle de l'adresse memoire du debut du
                       // segment
  uint8_t access_byte; // Bits qui definisse les acces, type du segment
  uint8_t limit_high_flag; // flags (4 bits haut) + limit_high (4 bits bas)
  uint8_t
      base_high; // Emplacement haut de l'adresse memoire du debut du segment
};

// Pointeur qui a 2 champs et qui decrit la gdt, avec sa taille en octect et son
// adress en memoire
struct __attribute__((packed)) gdtr {
  uint16_t gdt_limit;   // taille de la GDT en octect - 1 donc tableau de 7 de 8
                        // octects -1 soit 55 octect
  uint32_t gdt_address; // adresse en memoire de la GDT
};

void init_gdt(void);
void print_stack(void);