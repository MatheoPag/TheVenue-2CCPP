# The Venue

**The Venue** est une application développée en C++ dans le cadre d'un projet académique à SUPINFO.

L'objectif est de remplacer la gestion manuelle d'un établissement culturel par une application permettant d'organiser les événements, de gérer les salles, les réservations et d'analyser l'activité de l'établissement.

## Présentation du projet

L'établissement accueille différents types d'événements : concerts, pièces de théâtre, projections de films et ateliers. L'architecture permet d'ajouter facilement d'autres catégories.

L'application propose les fonctionnalités suivantes :

- **Programme :** afficher tous les événements triés par date et heure, avec leur salle, leur type et les places restantes.
- **Réservations :** réserver une place pour un événement, dans la limite des places disponibles.
- **Gestion des salles :** créer et modifier des salles avec des capacités d'accueil différentes.
- **Gestion des événements :** créer et modifier des événements, en vérifiant les règles de chaque type, l'unicité du nom, la capacité de la salle et l'absence de chevauchement horaire dans une même salle.
- **Administration :** accès aux fonctionnalités de gestion protégé par un mot de passe.
- **Statistiques :** salles et types d'événements les plus sollicités, chiffre d'affaires par salle, avec classement, moyenne, minimum, maximum et total (dont le total des recettes).
- **Persistance des données :** sauvegarde automatique dans `save.txt` après chaque modification et à la fermeture, puis rechargement au lancement suivant.
- **Gestion des erreurs :** chaque saisie est vérifiée. Au chargement, toutes les erreurs du fichier de sauvegarde sont signalées (fichier et ligne), puis l'application s'arrête proprement sans rien charger : elle ne tourne jamais sur un programme à moitié chargé.
- **Extensibilité :** ajout de nouveaux types d'événements grâce à une architecture orientée objet (héritage et polymorphisme).

## Technologies utilisées

- **Langage :** C++17
- **Système de compilation :** CMake (3.16 minimum)
- **Interface :** terminal (CLI)

## Prérequis

### Windows

- [CMake](https://cmake.org/download/)
- Un compilateur **g++** via [MSYS2 / MinGW-w64](https://www.msys2.org/), avec Ninja :
  ```powershell
  pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-ninja
  ```
  Ajoutez ensuite `C:\msys64\ucrt64\bin` à la variable d'environnement `PATH`.
- Un terminal qui gère les couleurs, comme **Windows Terminal** ou le terminal intégré de VS Code.

### macOS

```bash
xcode-select --install
brew install cmake
```

### Linux (Debian / Ubuntu)

```bash
sudo apt install build-essential cmake
```
## Le Github

[github.com/MatheoPag/TheVenue-2CCPP](https://github.com/MatheoPag/TheVenue-2CCPP)

## Compiler et lancer

Toutes les commandes se lancent **depuis la racine du projet**.

### Windows (PowerShell)

```powershell
cmake -S . -B build -G Ninja
cmake --build build
.\build\Venue.exe
```

### macOS / Linux

```bash
cmake -S . -B build
cmake --build build
./build/Venue
```

La première commande (`cmake -S . -B build`) n'est nécessaire qu'une seule fois. Ensuite, `cmake --build build` suffit pour recompiler après une modification.

Tous les fichiers `.cpp` du dossier `src/` sont compilés automatiquement. Un fichier ajouté est détecté au prochain `cmake --build build`, sans relancer la première commande.

### Choisir le fichier de sauvegarde

Par défaut, l'application utilise `save.txt`. Un autre fichier peut être donné en argument :

```powershell
.\build\Venue.exe mon_fichier.txt     # Windows
```

```bash
./build/Venue mon_fichier.txt         # macOS / Linux
```

Si le fichier n'existe pas, il est créé.

## Utilisation

Au premier lancement, si le fichier de sauvegarde n'existe pas, l'application demande de créer une première salle.

Le menu principal propose :

1. **Afficher le programme :** liste détaillée de tous les événements.
2. **Réserver une place :** choix d'un événement non complet, puis saisie du prénom et du nom.
3. **Administration :** accès protégé par le mot de passe `1234`.
   - **Room :** créer ou modifier une salle.
   - **Event :** créer ou modifier un événement, afficher l'analyse.
4. **Quitter :** sauvegarde puis fermeture.

### Formats de saisie

| Donnée | Format | Exemple |
|---|---|---|
| Date | `YYYY-MM-DD` | `2026-12-11` |
| Heure / durée | `HHhMM` ou `HHh` | `20h30`, `1h45`, `2h` |
| Prix | nombre avec 2 décimales maximum | `15`, `15.5`, `15.50` |

Le caractère `;` est interdit dans les textes (noms, genres, etc.), car il sert de séparateur dans le fichier de sauvegarde.

## Fichier de sauvegarde

Les données sont enregistrées dans le fichier donné en argument, ou dans `save.txt` par défaut. Un chemin relatif part du **dossier depuis lequel le programme est lancé**. `save.txt` est ignoré par Git. Chaque ligne décrit une salle, un événement ou une réservation, et les lignes commençant par `#` sont des commentaires. Les heures et les durées y sont écrites en minutes depuis minuit :

```text
ROOM;Name;Capacity
EVENT;CONCERT;Room;Name;Date;StartTime;Duration;Price;SellableSeats;MusicGenre;SoundCheckStart;SoundCheckDuration
EVENT;PLAY;Room;Name;Date;StartTime;Duration;Price;SellableSeats;ActCount;IntervalAfterAct;IntervalDuration
EVENT;SCREENING;Room;Name;Date;StartTime;Duration;Price;SellableSeats;AgeRating
EVENT;WORKSHOP;Room;Name;Date;StartTime;Duration;Price;SellableSeats;Host;Level;SetupDuration
BOOKING;FirstName;LastName;EventName
```

### Jeu de données de test

Deux fichiers de test sont fournis :

- `save_valid.txt.example` est un jeu de données valide : 3 salles, 7 événements (dont un atelier) et leurs réservations.
- `save_invalide.txt.example` contient les mêmes données plus des lignes volontairement incorrectes, pour tester la gestion des erreurs. L'application affiche toutes les erreurs, avec le fichier et la ligne concernés, puis s'arrête sans rien charger ni modifier le fichier.

Pour partir du jeu de données valide, copiez-le dans `save.txt` avant de lancer le programme :

```powershell
# Windows (PowerShell)
Copy-Item save_valid.txt.example save.txt
```

```bash
# macOS / Linux
cp save_valid.txt.example save.txt
```

Pour tester la gestion des erreurs, donnez directement le fichier incorrect en argument : `.\build\Venue.exe save_invalide.txt.example`. Il n'est pas modifié.

### Test erreur

Deux événements ne peuvent pas occuper la même salle au même moment. Pour un concert, la salle est occupée dès le début du sound check. Pour un atelier, elle est occupée dès le début de l'installation.

Avec `save_valid.txt.example`, voici l'occupation des salles :

| Salle | Date | Occupée par |
|---|---|---|
| Screen 1 | 2026-12-13 | Dune de 14h00 à 16h35, The Matrix de 20h00 à 22h16 |
| Small Hall | 2026-12-11 | Cyrano de 14h00 à 16h40, Hamlet de 19h00 à 21h30 |
| Studio | 2026-12-15 | Acoustic Live de 18h00 (sound check) à 21h30 |
| Studio | 2026-12-16 | Pottery de 09h30 (installation) à 12h00 |

Pour tester, passez par **Administration** (`1234`) -> **Event** -> **Crée un événement**, puis essayez de créer ces événements. Chacun doit être refusé :

| Salle | Type | Date | Début | Durée | Refusé car |
|---|---|---|---|---|---|
| Screen 1 | SCREENING | 2026-12-13 | `15h00` | `1h00` | chevauche Dune |
| Small Hall | PLAY | 2026-12-11 | `21h00` | `1h00` | chevauche Hamlet |
| Studio | SCREENING | 2026-12-15 | `17h30` | `1h00` | chevauche le sound check d'Acoustic Live |
| Screen 1 | CONCERT, sound check `16h00` pendant `0h30` | 2026-12-13 | `17h00` | `1h00` | le concert est libre, mais son sound check chevauche Dune |
| Studio | SCREENING | 2026-12-16 | `09h00` | `0h45` | chevauche l'installation de Pottery |

L'application affiche alors par exemple :

```text
[Error] event [Test] overlaps with [Dune] in room [Screen 1] on 2026-12-13
Création annulée.
```

Un événement qui commence pile à la fin d'un autre est accepté. Par exemple, un événement dans Small Hall le 2026-12-11 à `16h40` pendant `2h00` passe entre Cyrano et Hamlet.

## Ajouter un nouveau type d'événement

1. Créer une classe qui hérite de `Event`, avec un constructeur par défaut, et redéfinir ses méthodes virtuelles (`GetParameters`, `GetParameter`, `SetParameter`, `Validate`, `Clone`, `GetType`, `GetDetail`, `GetExtraRawInfos`). Si un champ horaire est écrit en minutes dans le fichier, redéfinir aussi `IsSavedAsMinutes` pour ce nom.
2. Placer ses fichiers `.hpp` et `.cpp` dans `src/` : CMake compile automatiquement tous les `.cpp` de ce dossier, il n'y a rien à ajouter dans `CMakeLists.txt`.
3. Ajouter la classe dans `GetEventTypes()` (`src/App.cpp`) : elle apparaît dans la création d'événement, et `MakeEvent()` lit ses paramètres tout seul.

En résumé, pour ajouter un nouveau type d'événement, il y a **2 fichiers à créer** (son `.hpp` et son `.cpp`) et **1 seul fichier à modifier** (`App.cpp`).

### Exemple : l'atelier (`Workshop`)

L'atelier a été ajouté en fin de développement pour vérifier cette architecture. Il a son animateur (`Host`), son niveau (`BEGINNER`, `INTERMEDIATE` ou `ADVANCED`) et une durée d'installation (`SetupDuration`) pendant laquelle la salle est déjà occupée.

- Fichiers créés : `src/Workshop.hpp` et `src/Workshop.cpp`.
- Fichier modifié : `src/App.cpp`, 2 lignes (l'`#include` et l'ajout dans `GetEventTypes()`), parce que c'est la liste des types que l'application connaît.
- Aucun changement dans `Data.cpp` (chargement et sauvegarde), `Room.cpp` (collisions) ou `CMakeLists.txt` : la collision pendant l'installation passe par la redéfinition de `GetOccupiedStart()`.

## Décisions de conception

- **Un prototype par type d'événement.** Chaque type est représenté par un objet vide dans `GetEventTypes()`. Le menu de création et le chargement le copient avec `Clone()`, au lieu de tester le type avec des `if` ou un `switch`. Un nouveau type ne touche donc qu'un seul endroit, et on ajoute du code sans modifier l'existant (principe ouvert/fermé).
- **Des paramètres décrits par chaque type.** Chaque type liste ses champs avec `GetParameters()`, les lit avec `GetParameter()` et les remplit avec `SetParameter()`. Le formulaire, la sauvegarde et le chargement n'ont ainsi qu'une seule boucle générique, au lieu d'un code par type.
- **Un seul propriétaire pour chaque objet.** `App` possède les salles, chaque salle possède ses événements, chaque événement possède ses réservations, le tout en `std::unique_ptr`. Le reste du code n'utilise que des références ou des pointeurs bruts, sans possession. Il n'y a donc ni fuite ni double libération, et tout est détruit avec son propriétaire.
- **Un chargement en deux temps.** Le fichier est d'abord lu en entier dans des conteneurs temporaires, et chaque erreur est comptée. On peut ainsi afficher toutes les erreurs d'un coup, avec leur fichier et leur ligne, et pas seulement la première.
- **Les modifications se font sur une copie.** Pour modifier un événement, on travaille sur une copie (`Clone()`), qu'on vérifie avant de remplacer l'original. Une modification refusée ne laisse jamais l'événement dans un état invalide, et on peut afficher l'ancienne et la nouvelle valeur pour demander confirmation.
- **Un fichier texte simple.** La sauvegarde est un fichier texte, une ligne par élément, avec `;` comme séparateur et les heures en minutes. Ce format est simple à gérer dans le code et reste lisible par un humain.
- **Résultat du nouveau type d'événement.** L'atelier (`Workshop`) a demandé 2 fichiers créés et 1 seul fichier modifié (`App.cpp`, 2 lignes). Le détail est dans la section [Exemple : l'atelier](#exemple--latelier-workshop).

## Diagrammes

### Diagramme de classes

![Diagramme de classes](Docs/Diagramme_class_2CCPP.png)

Version SVG : [Diagramme_class_2CCPP.svg](Docs/Diagramme_class_2CCPP.svg)

### Logigramme

![Logigramme](Docs/Diagramme_logique_2CCPP.png)

Version SVG : [Diagramme_logique_2CCPP.svg](Docs/Diagramme_logique_2CCPP.svg)

## Structure du projet

```text
./
├── Docs/
│   ├── Diagramme_class_2CCPP.(xml|svg|png)
│   ├── Diagramme_logique_2CCPP.(xml|svg|png)
│   └── interface_design
├── src/
│   └── Code source C++ (.hpp / .cpp)
├── CMakeLists.txt
├── save_valid.txt.example
├── save_invalide.txt.example
└── README.md
```

- `Docs/` contient le diagramme de classes UML et le logigramme. Les fichiers `.xml` s'ouvrent dans [draw.io](https://app.diagrams.net/).
- `src/` contient l'ensemble du code source de l'application. Chaque `.cpp` de ce dossier est compilé automatiquement.
- `CMakeLists.txt` est le fichier de configuration CMake.
- `save_valid.txt.example` est un jeu de données valide, pour tester l'application.
- `save_invalide.txt.example` est un jeu de données avec des lignes invalides, pour tester la gestion des erreurs.
- `save.txt` est généré au premier lancement. Il n'est pas versionné.