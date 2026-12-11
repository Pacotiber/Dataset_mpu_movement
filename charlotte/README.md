# Charlotte : baguette magique (IMU)

5 sorts x 100 répétitions + 123 enregistrements de bruit = **623 enregistrements**, enregistrés le 11/12/2026 par une seule personne (Charlotte).

| Classe | Fichiers |
|---|---|
| cercle | `cercle/charlotte_cercle_001.csv` … `_100.csv` |
| eclair | `eclair/charlotte_eclair_001.csv` … `_100.csv` |
| expe | `expe/charlotte_expe_001.csv` … `_100.csv` |
| huit | `huit/charlotte_huit_001.csv` … `_100.csv` |
| triangle | `triangle/charlotte_triangle_001.csv` … `_100.csv` |
| bruit | `bruit/charlotte_bruit_001.csv` … `_123.csv` |

## Format des fichiers

- **1 fichier = 1 geste**, 200 lignes = **2 s à 100 Hz** (une ligne toutes les 10 ms).
- Colonnes : `ax,ay,az` en **g**, `gx,gy,gz` en **°/s**.
- **Données brutes** : ni normalisées, ni filtrées après coup. Le biais du gyroscope n'est **pas** retiré (voir la calibration ci-dessous).
- Pas de colonne de temps : la régularité du pas de 10 ms a été contrôlée pour chaque geste (écart toléré : 1 ms). Si besoin, `t_ms = 10 × numéro de ligne`.

## Repère (convention de la classe)

**X vers la droite, Y vers le haut, Z vers l'arrière** (la pointe de la baguette est du côté −Z).

Vérifié avec 3 tests, baguette immobile :
1. pointe vers le plafond : az ≈ −1 ;
2. baguette horizontale, tenue normalement : ay ≈ +1 ;
3. baguette horizontale, côté droit vers le plafond : ax ≈ +1.

Le module est monté à plat. La conversion vers ce repère est faite dans la carte : X = X capteur, Y = Z capteur, Z = −Y capteur (rotation de 90° autour de X, appliquée à l'accéléromètre et au gyroscope).

## Matériel et réglages

- Carte : Seeed Studio XIAO ESP32-S3 Plus, I2C à 400 kHz.
- Capteur : module GY-521, puce marquée MPU-6050 mais `WHO_AM_I = 0x70` (comportement MPU-6500, probablement un clone).
- Gammes : accéléromètre **±8 g**, gyroscope **±2000 °/s**.
- Filtres passe-bas internes : environ 41 Hz (gyroscope) et 45 Hz (accéléromètre).
- Configuration relue et vérifiée au démarrage, puis toutes les 100 ms.

## Protocole d'enregistrement

Décompte, puis 2 s de geste. Un geste était **rejeté automatiquement et refait** si :
- il n'avait pas exactement 200 mesures, ou le pas de 10 ms n'était pas tenu (à 1 ms près) ;
- le capteur avait redémarré pendant le geste ;
- aucun mouvement n'était détecté (rotation < 30 °/s et accélération < 0,15 g d'écart à la gravité) ;
- la position de départ s'écartait de plus de 30° de la moyenne des départs déjà gardés pour la même classe (vérifié à partir du 3e geste) ;
- le geste n'était pas fini à la fin des 2 s (rotation > 50 °/s dans les 150 dernières ms).

Chaque geste était ensuite validé à l'œil, avec la forme recalculée à partir du gyroscope. Cinq « huit » coupés, enregistrés avant l'ajout du dernier contrôle, ont été supprimés. Les huit ont donc été renumérotés de 001 à 100 (la correspondance avec les noms d'origine est dans `metadata.csv`).

## Classe `bruit`

Tout ce qui n'est **pas un sort**, pour que le modèle puisse répondre « aucun sort ». Les enregistrements ont été variés volontairement : baguette immobile (en main ou posée), gestes du quotidien (poser, reprendre, se gratter, se retourner, marcher), mouvements au hasard de toutes amplitudes, sorts commencés puis abandonnés, et levers de baguette avant un sort.

Pour cette classe, les contrôles « aucun mouvement », « geste fini à la fin des 2 s » et « position de départ » sont **désactivés**, puisque l'immobilité et les mouvements sans fin font partie du bruit. Les contrôles techniques restent actifs : 200 mesures, pas régulier, pas de redémarrage du capteur.

Répartition des 123 enregistrements selon la vitesse de rotation maximale : 14 immobiles (< 30 °/s), 12 lents (30–100 °/s), 41 moyens (100–300 °/s), 54 rapides (300–1000 °/s), 2 très rapides (> 1000 °/s). La classe bruit est un peu plus fournie que les sorts (123 contre 100). Pour un jeu parfaitement équilibré, on peut tirer 100 enregistrements au hasard au moment de l'entraînement.

## Calibration

Le dossier `calibration/` contient les enregistrements faits baguette posée sur la table, en début de session et pendant les pauses (16 au total) : 300 lignes, colonnes `t_us,ax,ay,az,gx,gy,gz`. Le biais du gyroscope est resté stable toute la journée, entre −6,8 et −6,6 / 0,2 et 0,7 / 3,9 et 4,1 °/s. Pour le retirer, on soustrait la moyenne de `gx,gy,gz` de la calibration indiquée pour chaque geste dans `metadata.csv`.

## Contrôles sur le jeu final

- 623 fichiers, 200 lignes chacun, aucune valeur manquante.
- Aucune saturation. Maximums atteints : 7,67 g (expe) et 1214 °/s.
- Aucun geste coupé.

## `metadata.csv`

`fichier, classe, repetition, fichier_original, enregistre_le, calibration` : une ligne par geste, avec l'heure d'enregistrement et la calibration la plus récente à ce moment-là.

## Limites à connaître avant de mélanger avec d'autres dossiers

- **Une seule personne** : taille, vitesse et style des gestes propres à Charlotte.
- **Prise en main différente selon les gestes** : rotation de la baguette sur elle-même au départ, en médiane, cercle −3°, huit 6°, éclair 15°, triangle 32° (expe part pointe vers le haut, donc cette mesure n'a pas de sens pour lui). La gravité ne se répartit donc pas pareil sur ax et ay selon la classe. Un modèle pourrait s'appuyer sur cet indice plutôt que sur le dessin.
- **Unités brutes** (g, °/s), alors que plusieurs autres dossiers sont normalisés : à harmoniser avant de mélanger.
