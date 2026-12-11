# Dataset MPU6050 : mouvements

Enregistrements IMU (accéléromètre + gyroscope) d'un MPU6050 relié à un ESP32, échantillonnés à **300 Hz**.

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

- `raw/session_<date>_<heure>.csv` contient une séance d'enregistrement complète.
- `raw/session_<date>_<heure>.json` contient les métadonnées de la séance : fréquence mesurée, mode, statut et liste des répétitions.
- `classes/<classe>/<classe>_NNN.csv` contient une répétition par fichier, rangée par classe (par exemple `classes/bruit/bruit_001.csv`).
- `classes/correspondance.csv` indique, pour chaque fichier, sa séance (`session_id`) et son numéro de répétition (`segment_id`). Ces deux informations sont aussi dans les colonnes du CSV.

Une répétition dure environ 2 s, soit environ 600 lignes.

## Colonnes

| Colonne | Contenu |
|---|---|
| `session_id` | identifiant de la séance |
| `segment_id` | numéro de la répétition dans la séance |
| `label` | classe |
| `sample_idx` | index de l'échantillon dans la répétition |
| `t` | temps en secondes depuis le début de la séance |
| `ax`, `ay`, `az` | accélération en g (plage ±2 g) |
| `gx`, `gy`, `gz` | vitesse angulaire en °/s (plage ±250 °/s), gyroscope calibré au démarrage |

Les fichiers de `raw/` et `classes/` sont bruts, **non normalisés**.

## Données normalisées

`normalized/classes/<classe>/<classe>_NNN.csv` contient les mêmes répétitions, avec les mêmes noms de fichiers, normalisées par axe : z = (x − moyenne) / écart-type.

La normalisation utilisée est celle du dataset de Romain, la même sur les branches `data_paco` et `data_romain`. Les deux jeux sont donc directement comparables et peuvent être mélangés. Les valeurs sont dans `normalized/normalization.json` :

| Axe | Moyenne | Écart-type |
|---|---|---|
| ax (g) | 0.27674 | 0.75245 |
| ay (g) | 0.07423 | 0.62756 |
| az (g) | 0.74093 | 0.66059 |
| gx (°/s) | -12.0744 | 114.6053 |
| gy (°/s) | 19.3634 | 85.3334 |
| gz (°/s) | 17.1487 | 118.8914 |
