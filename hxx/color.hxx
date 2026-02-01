#ifndef COLOR_HXX
#define COLOR_HXX

#include <iostream>
#include "vec3.hxx"

using color = vec3;

// Écrit la couleur d'un pixel vers le flux de sortie
// Convertit les valeurs réelles [0.0, 1.0] en entiers [0, 255]
void write_color(std::ostream &out, color pixel_color) {
    out << static_cast<int>(255.999 * pixel_color.x()) << ' '
        << static_cast<int>(255.999 * pixel_color.y()) << ' '
        << static_cast<int>(255.999 * pixel_color.z()) << '\n';
}

#endif