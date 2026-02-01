# TP Ray Tracing - R6.05

**Auteur :** ittaq62

---

## ⚠️ Note importante

L'architecture des fichiers a été réorganisée en sous-dossiers. Pour compiler et exécuter les fichiers, il faudra :

- Soit copier les fichiers `.hxx` et `.ply` dans le même dossier que le `.cxx`
- Soit modifier les chemins d'inclusion dans les fichiers `.cxx`

---

## 📁 Structure du projet

```
TP/
├── cxx/                    # Fichiers source
├── hxx/                    # Headers
├── fichiers ply/           # Meshes 3D
├── images_ppm/             # Images générées (format PPM)
└── images_png/             # Images converties (format PNG)
```

---

## 📄 Liste des fichiers

### Fichiers source (.cxx)


| Fichier                              | Description                      |
| ------------------------------------ | -------------------------------- |
| main0.cxx                            | Image PPM gradient de base       |
| main1.cxx                            | Premier test                     |
| main1color.cxx                       | Utilisation de la classe color   |
| **main2sphere_rouge.cxx**           | Sphère rouge                    |
| **main3sphere_normale.cxx**         | Sphère avec normales colorées  |
| main4triangle_rouge.cxx              | Triangle rouge                   |
| **main4triangle_normale.cxx**       | Triangle avec normales colorées |
| main4triangle_normale_profondeur.cxx | Triangle avec profondeur         |
| main5world.cxx                       | Architecture orientée objet     |
| main6cube.cxx                        | Import mesh cube.ply             |
| main7bunny.cxx                       | Import mesh bunny.ply            |
| main8moomoo.cxx                      | Import mesh moomoo.ply           |
| main9heptoroid.cxx                   | Import mesh heptoroid.ply        |
| main10antialiasing.cxx               | Antialiasing (multi-sampling)    |
| main11diffus.cxx                     | Matériaux diffus                |
| main12parallel.cxx                   | Parallélisation OpenMP          |

### Headers (.hxx)


| Fichier           | Description                          |
| ----------------- | ------------------------------------ |
| vec3.hxx          | Classe vecteur 3D                    |
| color.hxx         | Classe couleur                       |
| ray.hxx           | Classe rayon                         |
| rtweekend.hxx     | Constantes et fonctions utilitaires  |
| interval.hxx      | Classe intervalle                    |
| hittable.hxx      | Classe abstraite objet intersectable |
| hittable_list.hxx | Liste d'objets                       |
| sphere.hxx        | Classe sphère                       |
| triangle.hxx      | Classe triangle (Möller-Trumbore)   |

---

## 🔧 Compilation

### Standard

```bash
g++ -o main mainXXX.cxx
./main > image.ppm
```

### Avec parallélisation (OpenMP)

```bash
g++ -fopenmp -o main main12parallel.cxx
./main > image.ppm
```

---

## 🖼️ Images générées

### Gradient de base

![image0](images_png/image0.png)

### Gradient avec classe color

![image1color](images_png/image1color.png)

### Sphère rouge

![image2sphere_rouge](images_png/image2sphere_rouge.png)

### Sphère avec normales

![image3sphere_normale](images_png/image3sphere_normale.png)

### Triangle rouge

![image4triangle_rouge](images_png/image4triangle_rouge.png)

### Triangle avec normales

![image4triangle_normale](images_png/image4triangle_normale.png)

### Deux sphères (world)

![image5world](images_png/image5world.png)

### Cube importé

![image6cube](images_png/image6cube.png)

### Bunny importé

![image7bunny](images_png/image7bunny.png)

### Moomoo importé

![image8moomoo](images_png/image8moomoo.png)

### Heptoroid importé

![image9heptoroid](images_png/image9heptoroid.png)

### Antialiasing

![image10antialiasing](images_png/image10antialiasing.png)

### Matériaux diffus

![image11diffus](images_png/image11diffus.png)

### Parallélisation

![image12parallel](images_png/image12parallel.png)
