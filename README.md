# Dataset MPU6050 : mouvements

Enregistrements IMU (accéléromètre + gyroscope) de capteurs MPU6050 reliés à des ESP32, faits par plusieurs personnes. Les classes sont : bruit, cercle, eclair, expe, huit et triangle.

Toutes les données sont sur `main`, avec un dossier par personne. Chaque dossier garde le format d'origine de son auteur : la fréquence et l'organisation varient d'un dossier à l'autre.

| Dossier | Personne | Contenu |
|---|---|---|
| [`paco/`](paco) | Paco | 10 séances, 713 répétitions (bruit, cercle, eclair, expe, huit, triangle). 300 Hz dans `classes/` et `normalized/` ; 100 Hz dans `100hz/`. Colonnes `ax..gz` seulement |
| [`romain/`](romain) | Romain | 1039 répétitions réelles et synthétiques, 6 classes. 300 Hz dans `classes/` et `normalized/` ; 100 Hz dans `100hz/`. Colonnes `ax..gz` seulement |
| [`maxime/`](maxime) | Maxime | 5 classes x 200 répétitions, 100 Hz, normalisées (`<classe>/`) |
| [`jolann/`](jolann) | Jolann | 6 classes x 100 répétitions (`jolann_<classe>_NNN.csv`) |
| [`aude/`](aude) | Aude | 5 classes x 100 répétitions, 300 Hz (`classes/`) |
| [`oscar/`](oscar) | Oscar | 6 classes, 100 Hz, réelles et synthétiques, normalisées (z-score par axe, colonnes `ax..gz`) (`classes/`) |
| [`mahel/`](mahel) | Mahel | 5 classes x 200 répétitions, 100 Hz, normalisées (`<classe>/`) |
| [`julien/`](julien) | Julien | 700 répétitions : bruit, cercle, eclair, expe, huit et triangle. Fichiers de 200 mesures, colonnes `ax_z..gz_z`, normalisés par classe dans `normalized/` |

Chaque dossier qui a un `README.md` y décrit ses colonnes, ses unités et sa normalisation. Avant de mélanger plusieurs dossiers, vérifie qu'ils sont à la même fréquence et dans la même unité (brutes ou normalisées).

Les branches `data_<personne>` existent toujours. Elles contiennent les mêmes données avec leur historique.

Pour tout récupérer :

```
git clone https://github.com/Pacotiber/Dataset_mpu_movement.git
```
