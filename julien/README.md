# Données de Julien

Enregistrements de mouvements IMU répartis dans six classes. Chaque répétition
contient 200 mesures et les fichiers ne comportent que les six axes déjà
standardisés : `ax_z`, `ay_z`, `az_z`, `gx_z`, `gy_z` et `gz_z`.

## Classes

| Classe | Répétitions |
|---|---:|
| `bruit` | 100 |
| `cercle` | 200 |
| `eclair` | 100 |
| `expe` | 100 |
| `huit` | 100 |
| `triangle` | 100 |

## Organisation

- `classes/<classe>/julien_<classe>_NNN.csv` : fichiers source, une répétition
  par fichier.
- `normalized/<classe>/julien_<classe>_NNN.csv` : mêmes répétitions,
  normalisées classe par classe.

Les CSV ont six colonnes, dans cet ordre : `ax_z`, `ay_z`, `az_z`, `gx_z`,
`gy_z`, `gz_z`. Ils ne contiennent ni horodatage ni unité physique exploitable
(`g` ou `°/s`) : le suffixe `_z` indique que les données reçues étaient déjà
standardisées.

## Normalisation

Le dossier `normalized/` est produit à partir de `classes/` par un z-score,
axe par axe :

```
x_norm = (x - moyenne_classe) / ecart_type_classe
```

Pour une classe donnée, la moyenne et l'écart-type sont calculés sur **toutes
les mesures de tous ses fichiers**, puis réemployés pour chaque fichier de la
classe. Il n'y a donc pas de normalisation indépendante fichier par fichier.
Les paramètres sont distincts entre les classes.

Les sources portant déjà des valeurs `_z`, cette opération ne permet pas de
retrouver les unités brutes ni l'amplitude relative perdue lors de leur
standardisation initiale. Elle garantit en revanche que chaque classe du
dossier `normalized/` a une moyenne globale nulle et un écart-type global de
un sur chacun de ses axes.

## Qualité des données

La classe `eclair` est potentiellement moins propre ou plus hétérogène que les
autres. Il est recommandé de la contrôler visuellement, de vérifier ses
étiquettes et d'envisager de retirer les séquences aberrantes avant un
entraînement sensible à la qualité des annotations.
