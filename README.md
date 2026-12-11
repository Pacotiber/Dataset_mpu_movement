# Dataset MPU6050 : mouvements

Enregistrements IMU (accéléromètre + gyroscope) d'un MPU6050 relié à un ESP32, échantillonnés à **300 Hz**.

Les classes sont : bruit, cercle, eclair, expe, huit et triangle.

Les données sont rangées par personne, une branche chacune :

| Branche | Contenu |
|---|---|
| [`data_paco`](../../tree/data_paco) | enregistrements de Paco : 10 séances, 713 répétitions |
| [`data_romain`](../../tree/data_romain) | données de Romain : 1039 répétitions, réelles et synthétiques |

Les deux branches ont le même format :
- `raw/` contient les séances complètes, en CSV avec leur fichier JSON de métadonnées ;
- `classes/<classe>/` contient une répétition par fichier.

Les colonnes sont `session_id, segment_id, label, sample_idx, t, ax, ay, az, gx, gy, gz`. Les accélérations sont en g et les vitesses angulaires en °/s.

Pour récupérer une branche :

```
git clone -b data_paco https://github.com/Pacotiber/Dataset_mpu_movement.git
```
Aude : données à venir sur data_aude
