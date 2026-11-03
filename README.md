# The Venue

**The Venue** est une application développée en C++ dans le cadre d'un projet académique à SUPINFO.

L'objectif est de remplacer la gestion manuelle d'un établissement culturel par une application permettant d'organiser les événements, de gérer les salles, les réservations et d'analyser l'activité de l'établissement.

## Présentation du projet

L'établissement accueille différents types d'événements : concerts, pièces de théâtre, projections de films et potentiellement d'autres catégories.

L'application propose les fonctionnalités suivantes :

- **Gestion des événements :** créer et programmer des événements tout en évitant les conflits horaires dans une même salle.
- **Gestion des salles :** gérer plusieurs salles avec des capacités d'accueil différentes.
- **Réservations :** permettre aux clients de réserver des places dans la limite des capacités disponibles.
- **Administration :** protéger l'accès aux fonctionnalités de gestion par un code d'accès.
- **Statistiques :** calculer les valeurs minimales, maximales et moyennes des prix, des fréquentations et des durées.
- **Persistance des données :** sauvegarder et restaurer les données de l'application entre les sessions.
- **Gestion des erreurs :** détecter les données invalides et signaler précisément les erreurs sans charger un programme incomplet.
- **Extensibilité :** permettre l'ajout de nouveaux types d'événements grâce à une architecture orientée objet.

## Technologies utilisées

- **Langage :** C++
- **Système de compilation :** CMake
- **Interface :** terminal (CLI)

## Structure du projet

```text
./
├── Docs/
│   └── Documentations, diagrammes UML et logigrammes
├── src/
│   └── Code source C++
├── CMakeLists.txt
└── README.md
```

- `Docs/` — Contient les documentations, les diagrammes de classes UML et les schémas logiques du projet.
- `src/` — Contient l'ensemble du code source de l'application.
- `CMakeLists.txt` — Fichier de configuration CMake.
- `README.md` — Présentation générale du projet.

## Contexte académique

Ce projet est réalisé dans le cadre du module **2CCPP à SUPINFO**.