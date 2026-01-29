# KFS-2 (Kernel From Scratch - 2)

Un kernel 32-bit x86 minimal écrit en C et Assembly, implémentant la GDT (Global Descriptor Table) et les outils de debug de la stack.

![License](https://img.shields.io/badge/license-MIT-blue.svg)

## 📖 Aperçu

KFS-2 étend KFS-1 en ajoutant la gestion mémoire via la GDT. Ce projet implémente les segments mémoire nécessaires pour séparer le code kernel du code utilisateur, ainsi qu'un outil pour afficher la stack du kernel.

## 🎯 Objectifs KFS-2

| Requis | Description | Status |
|--------|-------------|--------|
| GDT | Global Descriptor Table avec 6 segments + null | ✅ |
| Kernel Code | Segment pour le code exécutable du kernel | ✅ |
| Kernel Data | Segment pour les données du kernel | ✅ |
| Kernel Stack | Segment pour la pile du kernel | ✅ |
| User Code | Segment pour le code utilisateur (ring 3) | ✅ |
| User Data | Segment pour les données utilisateur | ✅ |
| User Stack | Segment pour la pile utilisateur | ✅ |
| Adresse 0x800 | GDT placée à l'adresse mémoire 0x00000800 | ✅ |
| Stack Print | Outil pour afficher la kernel stack | ✅ |

## ✨ Features

### Hérité de KFS-1
- **Multiboot Compliant**: Boot via GRUB
- **VGA Text Mode**: 80x25, 16 couleurs, scrolling
- **printk()**: Printf kernel avec `%s`, `%c`, `%d`, `%x`
- **Clavier PS/2**: Polling, backspace, navigation
- **3 Terminaux Virtuels**: Switch avec F1/F2/F3

### Nouveau dans KFS-2
- **GDT complète**: 7 segments (null + 6 requis)
- **Segments Kernel** (Ring 0): Code, Data, Stack
- **Segments User** (Ring 3): Code, Data, Stack
- **print_stack()**: Affiche le call stack du kernel

## 🛠️ Build Requirements

### Sur Linux
```bash
sudo apt update
sudo apt install build-essential qemu-system-x86 xorriso grub-pc-bin grub-common
```

### Sur Mac (avec Docker)
```bash
# Installer Docker Desktop puis :
brew install qemu
```

## 🚀 Build & Run

### 1. Compiler le Kernel
```bash
make
```

### 2. Créer l'ISO bootable (utilise Docker automatiquement)
```bash
make iso
```

### 3. Lancer dans QEMU
```bash
make qemu
```

### Sur Mac (méthode complète)
```bash
# 1. Installer les dépendances
brew install qemu

# 2. S'assurer que Docker Desktop est lancé

# 3. Build et run
make clean
make iso    # Utilise Docker pour grub-mkrescue
make qemu   # Lance QEMU (natif sur Mac)

# Alternative: tout en une commande
make clean && make iso && make qemu
```

### Mode terminal (sans fenêtre graphique)
```bash
qemu-system-i386 -nographic -serial mon:stdio -cdrom kfs.iso
```

## 📂 Structure du Projet

| Fichier | Description |
|---------|-------------|
| `boot.S` | Point d'entrée ASM, setup stack, charge GDT |
| `kernel.c` | Logique principale, VGA, clavier, printk |
| `gdt.c` | Implémentation GDT et print_stack() |
| `gdt.h` | Structures GDT (gdt_entry, gdtr) |
| `linker.ld` | Script linker (GDT @ 0x800, kernel @ 1MB) |
| `io.h` | Fonctions inb/outb pour les ports |
| `keyboard.h` | Scancode map clavier |

## 🔧 Détails Techniques

### Structure de la GDT

```
Adresse: 0x00000800

Index | Segment      | Base | Limit  | Access | Ring
------|--------------|------|--------|--------|------
  0   | Null         | 0x0  | 0x0    | 0x00   | -
  1   | Kernel Code  | 0x0  | 4 GiB  | 0x9A   | 0
  2   | Kernel Data  | 0x0  | 4 GiB  | 0x92   | 0
  3   | Kernel Stack | 0x0  | 4 GiB  | 0x92   | 0
  4   | User Code    | 0x0  | 4 GiB  | 0xFA   | 3
  5   | User Data    | 0x0  | 4 GiB  | 0xF2   | 3
  6   | User Stack   | 0x0  | 4 GiB  | 0xF2   | 3
```

### Fonction print_stack()
Parcourt les stack frames via les base pointers (EBP) et affiche :
- Adresse EBP de chaque frame
- Adresse de retour (EIP)
- Quelques valeurs sur la stack

## 📝 License

This project is open source.
