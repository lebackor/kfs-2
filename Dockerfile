FROM ubuntu:22.04

# Paquets pour la compilation i386 ET la génération de l'ISO
# gcc, binutils: compilation C/ASM pour i386
# make: build system
# xorriso, mtools, grub-*: génération ISO bootable
RUN apt-get update && apt-get install -y --no-install-recommends \
    make gcc binutils \
    xorriso mtools grub-pc-bin grub-common \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace

CMD ["/bin/bash"]
