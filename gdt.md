# Global Descriptor Table (GDT)

Ce document explique **clairement et proprement** la structure d’un **descripteur de segment x86 (32 bits)**, son rôle, et la signification exacte de chacun de ses champs.

---

## 1. Rôle de la GDT

La **GDT (Global Descriptor Table)** est une table utilisée par le CPU x86 pour :

- définir les **segments** (code, données, stack, système)
- gérer les **niveaux de privilège** (ring 0 / ring 3)
- autoriser ou interdire les **transitions kernel ↔ user**
- fournir les métadonnées nécessaires au CPU (TSS, LDT)

> La GDT **ne protège pas directement la mémoire** : elle définit les **règles de privilège et d’exécution**.

---

## 2. Structure générale d’un descripteur

Un **descripteur de segment** fait exactement **8 octets (64 bits)**.

```
Bits  0–15   : Limit (0–15)
Bits 16–31   : Base (0–15)
Bits 32–39   : Base (16–23)
Bits 40–47   : Access Byte
Bits 48–51   : Limit (16–19)
Bits 52–55   : Flags (G, D/B, L, AVL)
Bits 56–63   : Base (24–31)
```

### Base

- Adresse de départ du segment
- En pratique : **0** (segmentation plate)

### Limit

- Taille du segment (20 bits au total)
- Si `G = 1` :

```
Taille réelle = (Limit + 1) × 4 KiB
```

Avec `Limit = 0xFFFFF` et `G = 1` → **4 Go**

---

## 3. Access Byte (bits 40–47)

C’est le champ **le plus important** du descripteur.

```
 7     6 5     4     3 2 1 0
+-----+-------+-----+---------+
|  P  |  DPL  |  S  |  TYPE   |
+-----+-------+-----+---------+
```

### P — Present (bit 7)

- `1` : segment présent en mémoire (toujours le cas pour declarer une GDT)
- `0` : segment non présent → exception `#NP`

---

### DPL — Descriptor Privilege Level (bits 5–6)

Définit **le ring minimum autorisé** pour utiliser ce segment :

| Valeur | Ring            |
| ------ | --------------- |
| `00`   | Kernel (ring 0) |
| `11`   | User (ring 3)   |

---

### S — Descriptor Type (bit 4)

| Valeur | Signification                         |
| ------ | ------------------------------------- |
| `1`    | Segment **Code ou Data**              |
| `0`    | Segment **Système** (TSS, LDT, gates) |

👉 Le bit `S` détermine **comment interpréter TYPE**.

---

## 4. TYPE quand `S = 1` (Code / Data)

Quand `S = 1`, les bits `TYPE` ont un **sens individuel**.

### 4.1 Segment Code (`X = 1`)

```
TYPE bits : X C R A
```

- **X** : Exécutable (doit être 1)
- **C** : Conforming (règles spéciales de privilège si 1 autorise l'execution depuis un ring moins privilegie)
- **R** : Lisible (0 = Lisible, 1 = Executable + Lisible)
- **A** : Accessed (mis à 1 automatiquement par le CPU)

Exemple (code kernel) :

```
X=1 C=0 R=1 A=0 → 1010b → 0xA
```

---

### 4.2 Segment Data / Stack (`X = 0`)

```
TYPE bits : X E W A
```

- **E** : Expand-down (utilisé pour les stacks)
- **W** : Writable (Indique si le segment est modifiable)
- **A** : Accessed (Indique si le segment a deja ete utilise)

Exemple (data RW) :

```
X=0 E=0 W=1 A=0 → 0010b → 0x2
```

---

## 5. TYPE quand `S = 0` (Segments système)

Quand `S = 0` :

> Les bits `TYPE` **n’ont aucun sens individuel**.
> C’est **la valeur complète (0–15)** qui identifie un **mécanisme matériel x86**.

### Exemples importants

| TYPE (binaire) | Hex | Signification                |
| -------------- | --- | ---------------------------- |
| `0101`         | 0x5 | **TSS 32 bits – disponible** |
| `0111`         | 0x7 | **TSS 32 bits – occupée**    |
| `0010`         | 0x2 | LDT                          |

👉 Modifier un seul bit change **entièrement le type de segment**.

---

## 6. Flags (bits 52–55)

```
Bit 55 : G   (Granularity si 0 Limit exprime en octect si 1 limite exprime en bloc de 4KiB)
Bit 54 : D/B (Default operand size 0 = 16bits et 1 = 32bits omn mettra 32 bits c'est indispensable dans notre cas)
Bit 53 : L   (Indique si le segment contient du code 64bits)
Bit 52 : AVL (Inutile)
```

### Détails

- **G** :

  - `0` → limite en octets
  - `1` → limite en blocs de 4 KiB

- **D/B** :

  - `1` → segment 32 bits

- **L** :

  - `1` → code 64 bits (doit être `0` en 32 bits)

- **AVL** :

  - libre pour l’OS

---

## 7. Exemples d’Access Byte courants

| Segment     | Access Byte |
| ----------- | ----------- |
| Code kernel | `0x9A`      |
| Data kernel | `0x92`      |
| Code user   | `0xFA`      |
| Data user   | `0xF2`      |
| TSS 32 bits | `0x85`      |

---

## 8. Points clés à retenir

- Un descripteur = **8 octets strictement définis**
- `S = 1` → TYPE = flags indépendants
- `S = 0` → TYPE = identifiant de mécanisme CPU
- La GDT définit les **règles**, pas l’exécution
- Le CPU consulte la GDT **uniquement lors des transitions**

---

## 9. Phrase finale

> **La GDT est un contrat matériel entre le noyau et le CPU :
> elle définit ce qui est autorisé, jamais ce qui est exécuté.**
