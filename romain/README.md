# Dataset MPU6050 : mouvements (données de Romain)

Données IMU de Romain : MPU6050, enregistrées à **300 Hz** et aussi disponibles à **100 Hz**. Ce sont des exemples réels et des exemples synthétiques, mélangés.

| Fréquence | Dossiers |
|---|---|
| **300 Hz** (enregistrement d'origine) | `raw/`, `classes/`, `normalized/` |
| **100 Hz** (sous-échantillonné) | `100hz/raw/`, `100hz/classes/`, `100hz/normalized/` |

Elles viennent de son fichier `dataset-imu-normalise.json`, au format `imu-axis-zscore-300hz-v1`. Elles ont été converties au même format que la branche `data_paco`.

## Classes

| Classe | Répétitions |
|---|---|
| bruit | 39 |
| cercle | 200 |
| eclair | 200 |
| expe | 200 |
| huit | 200 |
| triangle | 200 |

Au total, 1039 répétitions : 313 réelles et 726 synthétiques. Les synthétiques viennent des générateurs `LRF-IMU-VAE-fold01` et `TimeBridge-IMU-VE`. L'origine de chaque répétition est indiquée dans `raw/session_romain.json`, champ `segments[].origin`.

## Organisation

- `raw/session_romain.csv` contient toutes les répétitions à la suite, séparées par 1 s.
- `raw/session_romain.json` contient les métadonnées et la normalisation d'origine (`source_normalization`).
- `classes/<classe>/<classe>_NNN.csv` contient une répétition par fichier, rangée par classe (par exemple `classes/eclair/eclair_001.csv`). Une répétition fait 2 s, soit 600 lignes à 300 Hz et 200 lignes à 100 Hz.
- `classes/correspondance.csv` indique, pour chaque fichier, son numéro de répétition (`segment_id`) dans `raw/session_romain.json`, où se trouve son origine, réelle ou synthétique.

## Colonnes

| Colonne | Contenu |
|---|---|
| `session_id`, `segment_id`, `label`, `sample_idx` | séance, répétition, classe, index de l'échantillon |
| `t` | temps en secondes |
| `ax`, `ay`, `az` | accélération en g |
| `gx`, `gy`, `gz` | vitesse angulaire en °/s |

## Normalisation

Le fichier d'origine était normalisé : chaque valeur était un z-score, (x − moyenne) / écart-type par axe. Ici les valeurs ont été remises en g et °/s avec x = z × écart-type + moyenne, pour être comparables aux autres enregistrements.

| Axe | Moyenne | Écart-type |
|---|---|---|
| ax (g) | 0.27674 | 0.75245 |
| ay (g) | 0.07423 | 0.62756 |
| az (g) | 0.74093 | 0.66059 |
| gx (°/s) | -12.0744 | 114.6053 |
| gy (°/s) | 19.3634 | 85.3334 |
| gz (°/s) | 17.1487 | 118.8914 |

Pour retrouver ses valeurs normalisées, il suffit de recalculer z = (x − moyenne) / écart-type.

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

Sur cette branche, les fichiers normalisés redonnent les z-scores d'origine de Romain, à 10⁻⁵ près.

## Version 100 Hz

`100hz/` contient les mêmes données sous-échantillonnées à **100 Hz**, avec la même organisation :
- `100hz/raw/` : les séances complètes, dont le `.json` indique `measured_hz` ≈ 100 et `downsampled_from_hz` ≈ 300 ;
- `100hz/classes/<classe>/<classe>_NNN.csv` : les répétitions, environ 200 lignes pour 2 s ;
- `100hz/normalized/` : ces répétitions normalisées, avec la même moyenne et le même écart-type qu'au-dessus.

Chaque groupe de 3 échantillons consécutifs d'une même répétition est remplacé par leur moyenne. Cette moyenne sert de filtre passe-bas et limite le repliement de spectre. Le temps `t` est celui de l'échantillon du milieu. Un reste de 1 ou 2 échantillons en fin de répétition est laissé de côté.
