# Normalisation des données de Julien

Les CSV de ce dossier sont obtenus à partir de `../classes/`. La normalisation
est faite séparément pour chaque classe, mais jamais séparément pour chaque
fichier : toutes les mesures de tous les fichiers d'une même classe sont
regroupées pour calculer les statistiques de chacun des six axes.

Pour chaque valeur `x` d'un axe et d'une classe :

```
x_normalise = (x - moyenne_classe_axe) / ecart_type_classe_axe
```

L'écart-type utilisé est l'écart-type de population (division par le nombre
total de mesures de la classe). Les valeurs ci-dessous sont les statistiques
des fichiers de `../classes/` **avant** cette normalisation. Elles ont été
calculées sur 200 mesures par fichier.

## Statistiques avant normalisation

| Classe | Fichiers | Mesures |
|---|---:|---:|
| `bruit` | 100 | 20 000 |
| `cercle` | 200 | 40 000 |
| `eclair` | 100 | 20 000 |
| `expe` | 100 | 20 000 |
| `huit` | 100 | 20 000 |
| `triangle` | 100 | 20 000 |

### `bruit`

| Axe | Moyenne | Écart-type |
|---|---:|---:|
| `ax_z` | -0.000000001 | 1.000000003 |
| `ay_z` | 0.000000004 | 0.999999992 |
| `az_z` | 0.000000003 | 1.000000002 |
| `gx_z` | -0.000000001 | 1.000000001 |
| `gy_z` | 0.000000001 | 1.000000000 |
| `gz_z` | -0.000000001 | 0.999999997 |

### `cercle`

| Axe | Moyenne | Écart-type |
|---|---:|---:|
| `ax_z` | 0.000000001 | 1.000000000 |
| `ay_z` | -0.000000000 | 0.999999999 |
| `az_z` | 0.000000001 | 1.000000003 |
| `gx_z` | -0.000000000 | 1.000000001 |
| `gy_z` | -0.000000001 | 0.999999999 |
| `gz_z` | 0.000000000 | 1.000000003 |

### `eclair`

| Axe | Moyenne | Écart-type |
|---|---:|---:|
| `ax_z` | -0.000000000 | 1.000000002 |
| `ay_z` | -0.000000001 | 0.999999999 |
| `az_z` | -0.000000000 | 1.000000000 |
| `gx_z` | -0.000000004 | 1.000000003 |
| `gy_z` | 0.000000002 | 1.000000001 |
| `gz_z` | 0.000000002 | 1.000000005 |

### `expe`

| Axe | Moyenne | Écart-type |
|---|---:|---:|
| `ax_z` | -0.000000001 | 0.943398117 |
| `ay_z` | -0.000000004 | 0.943398113 |
| `az_z` | -0.000000002 | 0.943398112 |
| `gx_z` | 0.000000004 | 0.943398111 |
| `gy_z` | 0.000000006 | 0.943398119 |
| `gz_z` | 0.000000001 | 0.943398109 |

### `huit`

| Axe | Moyenne | Écart-type |
|---|---:|---:|
| `ax_z` | -0.000000002 | 0.999999999 |
| `ay_z` | -0.000000003 | 1.000000001 |
| `az_z` | 0.000000000 | 0.999999999 |
| `gx_z` | 0.000000003 | 1.000000002 |
| `gy_z` | -0.000000003 | 1.000000001 |
| `gz_z` | -0.000000003 | 0.999999997 |

### `triangle`

| Axe | Moyenne | Écart-type |
|---|---:|---:|
| `ax_z` | -0.000000001 | 1.000000001 |
| `ay_z` | 0.000000003 | 1.000000001 |
| `az_z` | -0.000000003 | 0.999999998 |
| `gx_z` | -0.000000001 | 0.999999999 |
| `gy_z` | -0.000000000 | 1.000000004 |
| `gz_z` | 0.000000001 | 0.999999999 |

Après transformation, pour chaque classe et chaque axe du dossier
`normalized/`, la moyenne globale est approximativement égale à 0 et
l'écart-type global approximativement égal à 1. Les très faibles écarts sont
dus à l'arrondi des CSV à six décimales.
