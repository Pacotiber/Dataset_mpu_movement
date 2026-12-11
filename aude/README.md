# Dataset MPU6050 : mouvements (aude)

Enregistrements IMU (accéléromètre + gyroscope) d'un capteur type MPU6050 (clone, WHO_AM_I = 0x70) relié à une
Seeed XIAO ESP32S3 Plus, échantillonnés à **300 Hz**. Une répétition = 600 mesures = 2 s.

## Classes

| Classe | Répétitions |
|---|---|
| cercle | 100 |
| eclair | 100 |
| expe | 100 |
| huit | 100 |
| triangle | 100 |

## Organisation

- `classes/<classe>/<classe>_NNN.csv` : une répétition par fichier.
- `classes/correspondance.csv` : nom du fichier d'origine pour chaque répétition.

## Colonnes

Mêmes colonnes que les autres branches : `session_id`, `segment_id`, `label`, `sample_idx`, `t` (s, depuis le début de la
répétition), `ax`, `ay`, `az` (g), `gx`, `gy`, `gz` (°/s). Valeurs brutes, **non normalisées**.

## À savoir avant de mélanger avec les autres branches

- **Plages du capteur : ±4 g et ±500 °/s** (les branches data_paco et data_romain sont à ±2 g / ±250 °/s).
  Pour mélanger, écrêter tout le monde à ±2 g / ±250 °/s.
- **Tenue du capteur** : breadboard à plat, composants vers le haut, axe Y vers la pointe de la baguette
  (au repos : ax ≈ 0, ay ≈ 0,4, az ≈ 0,9 g, pointe levée d'environ 20°).
  Les orientations diffèrent d'une personne à l'autre : aligner chaque geste sur sa gravité de départ
  (moyenne des 30 premières mesures ramenée sur Z) avant d'entraîner un modèle commun.
- Chaque répétition commence baguette immobile (environ 0,3 s) puis le geste.
