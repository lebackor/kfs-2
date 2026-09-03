kfs.iso est comme un "CD-ROM"
L'ISO est juste un conteneur disque virtuel. À l'intérieur de ce fichier kfs.iso, il y a :

GRUB (le programme d'amorçage).
Le fichier texte grub.cfg (qui dit : "démarre /boot/kfs.bin").
Le noyau compilé kfs.bin.

La machine démarre, lit l'ISO et lance GRUB.
GRUB lit la configuration grub.cfg, trouve kfs.bin à l'intérieur de l'ISO et le copie dans la mémoire vive (RAM) à l'adresse 1 Mo.
GRUB saute ensuite à l'adresse de _start : Le noyau s'exécute alors directement sur le processeur.