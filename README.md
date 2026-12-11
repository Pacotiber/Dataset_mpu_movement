# Dataset MPU6050 : mouvements

Enregistrements IMU (accéléromètre + gyroscope) d'un MPU6050 relié à un ESP32. La fréquence dépend de la branche : voir le tableau ci-dessous.

Les classes sont : bruit, cercle, eclair, expe, huit et triangle.

Les données sont rangées par personne, une branche chacune :

| Branche | Contenu |
|---|---|
| [`data_paco`](../../tree/data_paco) | enregistrements de Paco : 10 séances, 713 répétitions, à 300 Hz et à 100 Hz (dossier `100hz/`) |
| [`data_romain`](../../tree/data_romain) | données de Romain : 1039 répétitions, réelles et synthétiques, à 300 Hz et à 100 Hz (dossier `100hz/`) |
| [`data_maxime`](../../tree/data_maxime) | données de Maxime : 5 classes x 200 répétitions, à 100 Hz, normalisées |
| [`data_jolann`](../../tree/data_jolann) | données de Jolann : 6 classes x 100 répétitions (dossier `data-jolann/`) |
| [`data_aude`](../../tree/data_aude) | données d'Aude : 5 classes x 100 répétitions |
| [`data_oscar`](../../tree/data_oscar) | données d'Oscar : 6 classes, à 100 Hz, réelles et synthétiques (dossier `oscar/classes/`) |
| [`data_mahel`](../../tree/data_mahel) | données de Mahel : 5 classes x 200 répétitions, à 100 Hz, normalisées (dossier `data_mahel/`) |

Les branches `data_paco` et `data_romain` ont le même format :
- `raw/` contient les séances complètes à 300 Hz, en CSV avec leur fichier JSON de métadonnées ;
- `classes/<classe>/` contient une répétition par fichier, à 300 Hz ;
- `normalized/` contient les répétitions normalisées ;
- `100hz/` contient les mêmes dossiers sous-échantillonnés à 100 Hz, par moyenne de 3 échantillons consécutifs.

Les colonnes sont `session_id, segment_id, label, sample_idx, t, ax, ay, az, gx, gy, gz`. Les accélérations sont en g et les vitesses angulaires en °/s.

Pour récupérer une branche :

```
git clone -b data_paco https://github.com/Pacotiber/Dataset_mpu_movement.git
```
