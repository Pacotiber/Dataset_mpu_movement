# Dataset MPU6050 : mouvements (Paul)

Enregistrements IMU (accéléromètre + gyroscope) d'un MPU6050 relié à une XIAO ESP32S3, échantillonnés à **100 Hz**.

## Classes

| Classe | Répétitions |
|---|---|
| cercle | 100 |
| eclair | 100 |
| expe | 100 |
| huit | 100 |
| triangle | 100 |

Pas de classe `bruit` dans ce jeu.

## Organisation

- `raw/session_<date>_<heure>.csv` contient une séance d'enregistrement complète : une séance par classe, enregistrée en blocs. On y trouve les 100 répétitions telles qu'enregistrées, y compris les 3 ratées.
- `raw/session_<date>_<heure>.json` contient les métadonnées de la séance : fréquence, plages du capteur, liste des répétitions.
- `classes/<classe>/paul_<classe>_NNN.csv` contient une répétition par fichier, rangée par classe. `NNN` = numéro de la répétition dans la séance (`segment_id` + 1).
- `classes/correspondance.csv` donne, pour chaque fichier, sa séance (`session_id`), son numéro de répétition (`segment_id`), le split train/test utilisé pour l'IA, et s'il s'agit d'une répétition synthétique.

| Séance | Classe |
|---|---|
| session_20261211_101154 | cercle |
| session_20261211_102150 | eclair |
| session_20261211_103240 | triangle |
| session_20261211_105320 | huit |
| session_20261211_111758 | expe |

Une répétition dure exactement 2 s, soit **200 lignes**. La fenêtre est comptée par la carte : pas de répétition de longueur variable.

## Colonnes

| Colonne | Contenu |
|---|---|
| `session_id` | identifiant de la séance (`synthetique` pour une répétition fabriquée, voir plus bas) |
| `segment_id` | numéro de la répétition dans la séance (à partir de 0) |
| `label` | classe |
| `sample_idx` | index de l'échantillon dans la répétition (0 à 199) |
| `t` | temps en secondes depuis le début de la séance (précision de la seconde pour le début de chaque répétition, puis pas de 0,01 s) |
| `ax`, `ay`, `az` | accélération en g (**plage ±4 g**) |
| `gx`, `gy`, `gz` | vitesse angulaire en °/s (**plage ±500 °/s**), gyroscope calibré au démarrage |

Filtre passe-bas interne du MPU6050 réglé à 44 Hz. Axe `y` du capteur = axe de la baguette.

## Différences avec `raw/`

Les fichiers de `classes/` sont **non normalisés**, comme `raw/`, mais nettoyés :

- **3 répétitions ratées** (presque aucun mouvement) ont été remplacées par des répétitions **synthétiques**, fabriquées à partir d'une vraie répétition de la même classe : légère déformation du temps, décalage, amplitude ±10 %, bruit du capteur. Il s'agit de `paul_triangle_029`, `paul_triangle_040` et `paul_expe_052`. Leur `session_id` vaut `synthetique`, et la colonne `source` de `correspondance.csv` indique de quelle répétition chacune est copiée. **Ne pas les utiliser pour évaluer un modèle.**
- Les 497 autres répétitions sont identiques à `raw/`.

Défauts connus, signalés dans `scripts/data_clean/gestures.csv` (détail dans `scripts/nettoyage.ipynb`) : `expe` sature le gyroscope dans 47 répétitions sur 100, `huit` n'est pas fini à 2 s dans environ 40 répétitions, `expe` commence parfois avant le signal.

## Données normalisées

`normalized/classes/<classe>/paul_<classe>_NNN.csv` contient les mêmes répétitions, avec les mêmes noms de fichiers, normalisées par axe : z = (x − moyenne) / écart-type.

La normalisation utilisée est la **normalisation commune du groupe** (celle du dataset de Romain, la même que sur `data_paco`). Les jeux sont donc comparables entre eux. Les valeurs sont dans `normalized/normalization.json` :

| Axe | Moyenne | Écart-type |
|---|---|---|
| ax (g) | 0.27674 | 0.75245 |
| ay (g) | 0.07423 | 0.62756 |
| az (g) | 0.74093 | 0.66059 |
| gx (°/s) | -12.0744 | 114.6053 |
| gy (°/s) | 19.3634 | 85.3334 |
| gz (°/s) | 17.1487 | 118.8914 |

## ⚠ Avant de mélanger avec les autres jeux du groupe

| | Paul | Paco |
|---|---|---|
| Fréquence | 100 Hz (200 lignes) | 300 Hz (≈ 600 lignes) |
| Plage accéléro | ±4 g | ±2 g |
| Plage gyroscope | ±500 °/s | ±250 °/s |

Une normalisation commune ne suffit pas : il faut d'abord ramener tous les jeux à la **même fréquence** (par exemple 100 Hz), et tenir compte des **plages différentes**. Une valeur au-delà de ±2 g ou ±250 °/s existe chez Paul, mais elle est écrêtée chez Paco.
