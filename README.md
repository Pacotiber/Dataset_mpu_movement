# Dataset MPU6050 : mouvements

Enregistrements IMU (accéléromètre + gyroscope) d'un MPU6050 relié à un ESP32. Ils ont été enregistrés à **300 Hz** et sont aussi disponibles à **100 Hz** :

| Fréquence | Dossiers |
|---|---|
| **300 Hz** (enregistrement d'origine) | `classes/`, `normalized/` |
| **100 Hz** (sous-échantillonné) | `100hz/classes/`, `100hz/normalized/` |

## Classes

| Classe | Répétitions |
|---|---|
| bruit | 203 |
| cercle | 100 |
| eclair | 100 |
| expe | 100 |
| huit | 100 |
| triangle | 110 |

La classe `bruit` regroupe les passages où aucun geste n'est fait : capteur immobile ou petits mouvements parasites, dans différentes positions.

## Organisation

- `classes/<classe>/<classe>_NNN.csv` contient une répétition par fichier, rangée par classe (par exemple `classes/bruit/bruit_001.csv`).
- `classes/correspondance.csv` indique, pour chaque fichier, sa séance d'enregistrement (`session_id`) et son numéro de répétition dans la séance (`segment_id`).

Une répétition dure environ 2 s, soit environ 600 lignes à 300 Hz et 200 lignes à 100 Hz.

## Colonnes

Chaque fichier contient uniquement les 6 axes du capteur, une ligne par échantillon, sans horodatage. La classe est dans le nom du fichier.

| Colonne | Contenu |
|---|---|
| `ax`, `ay`, `az` | accélération en g (plage ±2 g) |
| `gx`, `gy`, `gz` | vitesse angulaire en °/s (plage ±250 °/s) |

Les fichiers de `classes/` et `100hz/classes/` sont bruts, **non normalisés**.

## Données normalisées

`normalized/classes/<classe>/<classe>_NNN.csv` contient les mêmes répétitions, avec les mêmes noms de fichiers, normalisées par axe : z = (x − moyenne) / écart-type. `100hz/normalized/` contient la même chose à 100 Hz.

La normalisation utilisée est celle du dataset de Romain, la même sur les branches `data_paco` et `data_romain`. Les deux jeux sont donc directement comparables et peuvent être mélangés. Les valeurs sont dans `normalized/normalization.json` :

| Axe | Moyenne | Écart-type |
|---|---|---|
| ax (g) | 0.27674 | 0.75245 |
| ay (g) | 0.07423 | 0.62756 |
| az (g) | 0.74093 | 0.66059 |
| gx (°/s) | -12.0744 | 114.6053 |
| gy (°/s) | 19.3634 | 85.3334 |
| gz (°/s) | 17.1487 | 118.8914 |

## Version 100 Hz

`100hz/` contient les mêmes données sous-échantillonnées à **100 Hz**, avec la même organisation :
- `100hz/classes/<classe>/<classe>_NNN.csv` : les répétitions, environ 200 lignes pour 2 s ;
- `100hz/normalized/` : ces répétitions normalisées, avec la même moyenne et le même écart-type qu'au-dessus.

Chaque groupe de 3 échantillons consécutifs d'une même répétition est remplacé par leur moyenne. Cette moyenne sert de filtre passe-bas et limite le repliement de spectre. Un reste de 1 ou 2 échantillons en fin de répétition est laissé de côté.
