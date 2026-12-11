# Données de Maxime

Enregistrements IMU d'un MPU6050 relié à une XIAO ESP32-S3, échantillonnés à **100 Hz**.

| Classe | Répétitions |
|---|---|
| cercle | 200 |
| eclair | 200 |
| expe | 200 |
| huit | 200 |
| triangle | 200 |

## Organisation

`<classe>/maxime_<classe>_<n>_echantillon.csv` : une répétition par fichier, soit 2 s et 200 lignes.

Colonnes : `t_ms, ax_g, ay_g, az_g, gx_dps, gy_dps, gz_dps` (`t_ms` en ms depuis le début de la répétition).

Repère de la baguette : x vers la gauche, y vers le haut, z vers l'avant.

## À savoir

- Les valeurs sont **normalisées par fichier et par axe** : dans chaque fichier, chacun des 6 axes a une moyenne de 0 et une variance de 1.
- Chaque classe contient de vrais gestes enregistrés et des gestes synthétiques fabriqués à partir de ces vrais gestes.
