*This project has been created as part of the 42 curriculum by hrhalmi.*

# 📄 get_next_line

## 📖 Description

**get_next_line** est un projet du cursus 42 dont l'objectif est de coder une fonction capable de lire et retourner une ligne entière depuis un descripteur de fichier (`file descriptor`), appel après appel.

Ce projet permet de maîtriser la gestion fine de la mémoire dynamique en C (`malloc`, `free`), l'utilisation des appels système de bas niveau (`read`) et surtout le fonctionnement des **variables statiques** (`static`), indispensables pour conserver l'état de lecture entre deux exécutions de la fonction sans recourir à des variables globales.

### 🎯 Prototype et comportement

```c
char *get_next_line(int fd);
```

* **Valeur de retour :** Retourne la ligne lue (incluant le caractère `\n` final, sauf si la fin du fichier est atteinte sans retour à la ligne). Retourne `NULL` lorsqu'il n'y a plus rien à lire ou en cas d'erreur.
* **Sources supportées :** Fonctionne aussi bien sur des fichiers classiques que sur l'entrée standard (`stdin`, `fd = 0`).
* **Gestion multi-FD (Bonus) :** Capable de lire simultanément sur plusieurs descripteurs de fichiers (ex. `fd = 3`, `fd = 4`, `fd = 5`) en conservant le curseur de lecture propre à chacun via un tableau de variables statiques (`static char *stash[OPEN_MAX]`).

---

## ⚙️ Algorithme et Justification Technique

### 1. Rôle de la variable statique (`stash`)

L'appel système `read(fd, buf, BUFFER_SIZE)` lit un bloc fixe d'octets défini à la compilation (`BUFFER_SIZE`), indépendamment de la position des retours à la ligne (`\n`). Un seul appel à `read()` peut donc :
* Ne contenir aucun `\n` (si la ligne est plus longue que `BUFFER_SIZE`).
* Contenir un `\n` suivi du début de la ligne suivante (le surplus).

Pour ne pas perdre les octets lus au-delà du `\n` lors de l'appel suivant, l'algorithme utilise une **variable statique** (`stash`) qui persiste dans la section data/bss de la mémoire pendant toute la durée d'exécution du programme.

### 2. Déroulement de l'algorithme en 3 étapes

```mermaid
flowchart TD
    Start(["get_next_line(fd)"]) --> Check{"fd < 0 ou BUFFER_SIZE <= 0 ?"}
    Check -- Oui --> Err["return NULL"]
    Check -- Non --> ReadLoop{"stash contient '\\n' ?"}
    ReadLoop -- Non --> SysRead["read(fd, buffer, BUFFER_SIZE)"]
    SysRead --> ReadRes{"Octets lus > 0 ?"}
    ReadRes -- "Oui" --> Join["stash = ft_strjoin(stash, buffer)"]
    Join --> ReadLoop
    ReadRes -- "0 (EOF)" --> Extract
    ReadRes -- "-1 (Erreur)" --> FreeErr["free(stash) & return NULL"]
    ReadLoop -- Oui --> Extract["Extraction de la ligne jusqu'au '\\n'"]
    Extract --> Clean["Mise à jour de stash<br/>(conservation du reste après '\\n')"]
    Clean --> Return(["return line"])
```

1. **Lecture et accumulation (`read_and_stash`) :** Tant que `stash` ne contient pas de caractère `\n`, la fonction lit par blocs de `BUFFER_SIZE` octets et les concatène progressivement à `stash`. La boucle s'arrête dès qu'un `\n` est détecté ou que la fin du fichier (`EOF`, `read == 0`) est atteinte — évitant ainsi de charger inutilement l'intégralité d'un fichier volumineux en mémoire.
2. **Extraction de la ligne (`extract_line`) :** Une fois un `\n` trouvé (ou à l'EOF si `stash` n'est pas vide), une nouvelle chaîne est allouée à la taille exacte jusqu'au `\n` inclus, puis copiée pour être retournée à l'appelant.
3. **Nettoyage et sauvegarde du surplus (`clean_stash`) :** Les caractères situés après le `\n` sont déplacés dans une nouvelle allocation assignée à `stash`, tandis que l'ancienne mémoire est immédiatement libérée (`free`). Si la fin du fichier est atteinte, `stash` est libéré et remis à `NULL` pour éviter toute fuite mémoire (*memory leak*).

### Justification des choix
* **Indépendance vis-à-vis de `BUFFER_SIZE` :** Cette approche fonctionne de manière identique que `BUFFER_SIZE` vaille `1`, `42` ou `10000000`, car la boucle d'accumulation s'adapte dynamiquement à la longueur réelle de chaque ligne.
* **Respect des contraintes du sujet :** Aucun appel à `lseek()` ni aucune variable globale n'est utilisé, et chaque allocation est strictement contrôlée.

---

## 🛠️ Instructions

### 1. Compilation

Le projet ne nécessite pas de `Makefile` obligatoire mais se compile directement avec `cc` en définissant la taille du buffer via le flag `-D BUFFER_SIZE=n` (une valeur par défaut est définie dans `get_next_line.h` si le flag est omis) :

* **Partie obligatoire :**
  ```bash
  cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
  ```

* **Partie bonus (multi-descripteurs de fichiers) :**
  ```bash
  cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
  ```

### 2. Exemple d'utilisation

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

```bash
./gnl
```

---

## 📚 Resources

### 📖 Documentation & Références
* **Pages de manuel Linux (`man`) :** `man 2 read`, `man 2 open`, `man 3 malloc`, `man 3 free`.
* **Descripteurs de fichiers et I/O en C :** Fonctionnement de la table des descripteurs de fichiers sous UNIX/Linux et gestion des flux (`stdin`, `stdout`, `stderr`).
* **Variables statiques en C :** Cycle de vie, portée et stockage dans le segment mémoire BSS/Data.

### 🤖 Utilisation de l'IA
* **Compréhension des concepts :** Assimilation de la persistance en mémoire des variables `static` et de la gestion des descripteurs de fichiers multiples.
* **Débogage et gestion de la mémoire :** Vérification des cas limites (*edge cases* : fichiers vides, fichiers sans `\n` final, `BUFFER_SIZE = 1`, erreur de retour `read() == -1`) et traque des fuites mémoire avec `valgrind`.