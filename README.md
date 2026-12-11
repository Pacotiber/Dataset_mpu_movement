# Dataset MPU6050 : mouvements (données de Paul)

Enregistrements IMU (accéléromètre + gyroscope) d'un MPU6050 relié à une XIAO ESP32S3, enregistrés directement à **100 Hz**.

| Fréquence | Dossiers |
|---|---|
| **100 Hz** (enregistrement d'origine, pas de version 300 Hz) | `100hz/classes/`, `100hz/normalized/` |

Les dossiers sont rangés comme sur les branches `data_paco` et `data_romain` : on peut charger `100hz/normalized/classes/` de la même façon.

## Classes

| Classe | Répétitions |
|---|---|
| cercle | 100 |
| eclair | 100 |
| expe | 100 |
| huit | 100 |
| triangle | 100 |

Pas de classe `bruit`.

Au total, 500 répétitions : 497 réelles et 3 synthétiques. Les 3 répétitions synthétiques remplacent des essais ratés (presque aucun mouvement) : `paul_triangle_029`, `paul_triangle_040`, `paul_expe_052`. Chacune est fabriquée à partir d'une vraie répétition de la même classe : légère déformation du temps, décalage, amplitude ±10 % et bruit du capteur. L'origine de chaque répétition (`reel` ou `synthetique`) et sa source sont indiquées dans `100hz/classes/correspondance.csv`. **Ne pas utiliser les synthétiques pour évaluer un modèle.**

## Organisation

- `100hz/classes/<classe>/paul_<classe>_NNN.csv` contient une répétition par fichier, rangée par classe (par exemple `100hz/classes/cercle/paul_cercle_001.csv`). Une répétition fait exactement 2 s, soit **200 lignes**. La fenêtre est comptée par la carte.
- `100hz/classes/correspondance.csv` indique, pour chaque fichier, sa séance d'enregistrement (`session_id`), son numéro de répétition dans la séance (`segment_id`), son origine (`origine`) et, pour une synthétique, la répétition dont elle est copiée (`source`).

## Colonnes

Chaque fichier contient uniquement les 6 axes du capteur, une ligne par échantillon, sans horodatage. La classe est dans le nom du fichier.

| Colonne | Contenu |
|---|---|
| `ax`, `ay`, `az` | accélération en g (plage **±4 g**) |
| `gx`, `gy`, `gz` | vitesse angulaire en °/s (plage **±500 °/s**), gyroscope calibré au démarrage |

Filtre passe-bas interne du MPU6050 réglé à 44 Hz. L'axe `y` du capteur est l'axe de la baguette.

Les fichiers de `100hz/classes/` sont bruts, **non normalisés**.

## Données normalisées

`100hz/normalized/classes/<classe>/paul_<classe>_NNN.csv` contient les mêmes répétitions, avec les mêmes noms de fichiers, normalisées par axe : z = (x − moyenne) / écart-type.

La normalisation utilisée est celle du dataset de Romain, la même que sur `data_paco` et `data_romain`. Les jeux sont donc directement comparables et peuvent être mélangés. Les valeurs sont dans `100hz/normalized/normalization.json` :

| Axe | Moyenne | Écart-type |
|---|---|---|
| ax (g) | 0.27674 | 0.75245 |
| ay (g) | 0.07423 | 0.62756 |
| az (g) | 0.74093 | 0.66059 |
| gx (°/s) | -12.0744 | 114.6053 |
| gy (°/s) | 19.3634 | 85.3334 |
| gz (°/s) | 17.1487 | 118.8914 |

## À savoir avant de mélanger avec les autres branches

- **Plages différentes** : ±4 g / ±500 °/s ici, contre ±2 g / ±250 °/s chez Paco et Romain. Une valeur au-delà de ±2 g ou ±250 °/s existe ici, mais elle est écrêtée chez eux.
- **Orientation du capteur** : un modèle entraîné sur ces données reconnaît 35 % des gestes de Paco tels quels, et 70 % si on inverse les axes x et y de Paco (capteur tourné de 180° autour de z). Les deux capteurs ne sont probablement pas montés dans le même sens sur la baguette : à vérifier avant de mélanger les jeux.
- **Défauts connus** : `expe` sature le gyroscope (±500 °/s) dans 47 répétitions sur 100 ; `huit` n'est pas terminé à 2 s dans environ 40 répétitions.
