# CubeSat_simu

Simulateur minimal en C d'un sous-système d'attitude et de télémétrie pour un CubeSat.

## Contexte et objectif

Ce projet est mon premier projet en C. L'objectif n'est pas de produire un modèle de vol fidèle, mais d'acquérir des bases solides en C (gestion mémoire, structures, modularité, chaîne de compilation) à travers un cas d'application concret plutôt qu'un exercice abstrait.

Le choix du CubeSat n'est pas anodin : je m'intéresse à l'aéronautique/spatial et je construis mes compétences logicielles en les orientant progressivement vers ce domaine (systèmes embarqués, contrôle d'attitude, télémétrie). Ce dépôt est une première brique dans cette démarche, aux côtés d'autres projets personnels en data science, machine learning et planification industrielle.

## Ce que simule le programme

Une boucle de contrôle d'attitude très simplifiée :

- **Télémétrie** (`telemetry.c/h`) : génère un paquet d'état du satellite (roulis, tangage, niveau de batterie, mode de vol) et le fait évoluer pas à pas en fonction d'une commande de couple.
- **Contrôle d'attitude** (`attitude.c/h`) : calcule une commande de couple correctrice de type proportionnel (P) pour ramener le roulis vers une consigne, avec saturation de la commande et bascule en mode sécurité (`MODE_SAFE`) si la batterie passe sous un seuil critique.
- **Boucle principale** (`main.c`) : initialise les sous-systèmes et exécute la simulation sur un nombre de pas fixé, en affichant l'état du satellite à chaque itération.

Trois modes de vol sont modélisés : `STANDBY`, `POINTING`, `SAFE`.

## Structure du projet

```
include/     en-têtes publics (telemetry.h, attitude.h)
src/         implémentation (main.c, telemetry.c, attitude.c)
Makefile     compilation du projet
```

## Compilation et exécution

```bash
make        # compile le projet dans build/
./build/cubesat_sim
make clean  # supprime les fichiers générés
```

Compilé avec `gcc`, standard C17, avertissements stricts (`-Wall -Wextra -Werror`).

## Pistes d'évolution

- Modèle dynamique d'attitude plus réaliste (inertie, perturbations)
- Correcteur PID au lieu d'un simple P
- Tests unitaires
- Journalisation de la télémétrie dans un fichier
