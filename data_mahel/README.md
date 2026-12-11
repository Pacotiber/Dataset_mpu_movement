# Données normalisées de Mahel

Ce jeu contient 1 000 enregistrements issus d'un XIAO ESP32-S3 et d'un MPU6050 : 200 répétitions pour chacune des classes `cercle`, `eclair`, `expe`, `huit` et `triangle`.

Les acquisitions source sont à environ 300 Hz. Les copies ci-dessous sont rééchantillonnées à 100 Hz et contiennent 200 lignes sur environ 2 secondes.

## Fichiers

Chaque classe a son dossier et ses fichiers suivent le format `mahel_<classe>_<nnn>_echantillon.csv`.

Colonnes : `t_ms, ax_g, ay_g, az_g, gx_dps, gy_dps, gz_dps`. Les temps vont de 0 à 1990 ms par pas de 10 ms.

## Normalisation et provenance

Chaque enregistrement est normalisé séparément, axe par axe, en z-score. Les moyennes et écarts-types utilisés avant normalisation sont consignés dans `normalization_stats.csv`.

`metadata.csv` distingue les acquisitions réelles des synthétiques et indique le split ainsi que les fichiers source et parent. Les données synthétiques sont réservées à l'entraînement; validation et test ne contiennent que des acquisitions réelles.

`sensor_outlier_corrections.csv` recense les valeurs hors plage interpolées en mémoire avant l'export. Les CSV bruts n'ont pas été modifiés ni inclus.

Cette normalisation par fichier est conforme au format d'export du dépôt. Le pipeline d'entraînement local utilise séparément des statistiques calculées uniquement sur le train; ces exports ne remplacent pas ce protocole d'évaluation.
