# Données de Valentin

Enregistrements IMU d'un MPU6500 (clone du MPU6050, `WHO_AM_I = 0x70`) relié à une Seeed XIAO ESP32-S3, échantillonnés à **100 Hz**.

| Classe | Répétitions | Réelles | Synthétiques |
|---|---|---|---|
| cercle | 100 | 20 | 80 |
| eclair | 100 | 20 | 80 |
| expe | 100 | 20 | 80 |
| huit | 100 | 20 | 80 |

Pas de classe `triangle` ni `bruit`. La classe `expe` (expelliarmus) s'appelait `fente` dans mes enregistrements d'origine.

## Organisation

`<classe>/valentin_<classe>_<nnn>_echantillon.csv` : une répétition par fichier, soit **2 s et 200 lignes**.

Colonnes : `t_ms, ax_g, ay_g, az_g, gx_dps, gy_dps, gz_dps`. `t_ms` va de 0 à 1990 ms par pas de 10 ms.

Les numéros 001 à 020 sont les gestes réels, et 021 à 100 les gestes synthétiques.

| Fichier | Contenu |
|---|---|
| `metadata.csv` | Pour chaque fichier : classe, `reel` ou `synthetique`, split, geste réel d'origine, nom du fichier d'origine |
| `normalization_stats.csv` | Moyenne et écart-type de chaque axe pour chaque fichier, avant normalisation |

## Acquisition

- **Capteur** : accéléromètre ±8 g, gyroscope ±1000 °/s, filtres passe-bas internes d'environ 41 Hz (registres `0x1A = 0x03` et `0x1D = 0x03`). I2C sur SDA = D4, SCL = D5.
- **Fréquence** : 100 Hz, cadencée par `micros()` sur l'ESP32 et envoyée en série vers une page web (Web Serial).
- **Calibration** : le biais du gyroscope est mesuré baguette immobile, puis soustrait de chaque mesure.
- **Protocole** : la breadboard est tenue à plat et la baguette pointe vers l'écran. Chaque geste part de cette position et y revient. L'enregistrement dure exactement 2 s après un compte à rebours.
- **Repère** : `y` dans l'axe de la baguette (vers l'écran), `z` vers le haut, `x` vers la droite. `gx` correspond à la pointe qui monte ou descend, `gz` à la pointe qui va à gauche ou à droite, et `gy` à une torsion de la baguette.
- **Limite connue** : le `huit` dure souvent un peu plus de 2 s. La fin du geste est alors coupée.

## Gestes synthétiques

Chaque geste réel a servi à fabriquer 4 gestes synthétiques. Le geste réel d'origine est indiqué dans `metadata.csv`, colonne `geste_origine`.

Le geste réel subit plusieurs transformations :

- **Déformation temporelle** : vitesse modifiée localement de ±10 %. Le gyroscope est ajusté à la vitesse locale.
- **Décalage** : ±4 échantillons, soit ±40 ms.
- **Amplitude** : facteur tiré de N(1 ; 0,08).
- **Bruit gaussien** : trois fois le bruit mesuré au repos, soit 0,027 g et 4,9 °/s.

L'amplitude et le bruit ne sont appliqués **que pendant le mouvement**, quand le gyroscope dépasse 30 °/s. Les positions de départ et d'arrivée restent donc celles du geste réel. Aucune rotation n'est ajoutée.

## Normalisation

La normalisation est un **z-score global, axe par axe**. Contrairement à d'autres dossiers du dépôt, elle n'est pas faite fichier par fichier : **une seule moyenne et un seul écart-type par axe** sont appliqués à tous les fichiers.

```
x_norm = (x - moyenne) / ecart_type
```

Ces 12 valeurs sont calculées **uniquement sur les fichiers `train`**, soit 300 fichiers × 200 lignes, puis appliquées telles quelles aux fichiers `test` et `exclu`. Le test n'influence donc pas la normalisation.

| Axe | Moyenne | Écart-type |
|---|---|---|
| ax | -0,145733 g | 0,418973 g |
| ay | -0,101426 g | 0,383574 g |
| az | 0,904969 g | 0,377820 g |
| gx | -6,179447 °/s | 66,065863 °/s |
| gy | -4,853906 °/s | 31,155789 °/s |
| gz | -0,605216 °/s | 80,625555 °/s |

Sur l'ensemble des fichiers `train`, chaque axe a donc une moyenne de 0 et un écart-type de 1. Pris un par un, les fichiers ne sont pas centrés.

Ce choix garde deux informations qu'une normalisation par fichier ferait disparaître :
- **la taille relative des gestes** : un grand cercle reste plus grand qu'un petit ;
- **la gravité** : `az` reste proche de +0,25 au repos.

Il évite aussi de gonfler le bruit des axes qui bougent peu, comme `gy`. Sur l'ESP32, on applique exactement les mêmes 12 valeurs avant de donner un geste au modèle.

Pour retrouver les valeurs brutes, en g et en °/s :

```
x = x_norm * ecart_type + moyenne
```

Les mêmes valeurs sont répétées pour chaque fichier dans `normalization_stats.csv`.

## Split

La colonne `split` de `metadata.csv` indique le rôle de chaque fichier :

| split | Contenu | Nombre |
|---|---|---|
| `test` | 5 gestes réels par classe, tirés au hasard (graine 42) | 20 |
| `train` | Les 15 autres gestes réels de chaque classe et leurs synthétiques | 60 + 240 |
| `exclu` | Les synthétiques fabriqués à partir des gestes de test | 80 |

Les fichiers `exclu` ne doivent pas servir à l'entraînement si l'on évalue sur le `test`. Ce sont des quasi-copies des gestes de test, et le score serait faussé.
