//
// Created by felip on 30/11/2026.
//

#ifndef PRACTICA_1_PAG_TEXTURA_H
#define PRACTICA_1_PAG_TEXTURA_H

#include <glad/glad.h>
#include <string>

namespace PAG {
    /**
     * @brief Clase encargada de cargar imágenes PNG mediante LodePNG
     * y gestionar el objeto de textura 2D en OpenGL.
     */
    class Textura {
    private:
        GLuint _idTextura = 0; ///< Identificador de textura en OpenGL
        std::string _ruta;     ///< Ruta del fichero PNG cargado
        unsigned _ancho = 0;   ///< Ancho de la imagen en píxeles
        unsigned _alto = 0;    ///< Alto de la imagen en píxeles

        void purgar();

    public:
        Textura() = default;
        explicit Textura(const std::string& rutaArchivo);
        ~Textura();

        // Evitamos copias superficiales que dupliquen el identificador OpenGL
        Textura(const Textura&) = delete;
        Textura& operator=(const Textura&) = delete;

        void cargarPNG(const std::string& rutaArchivo);
        void activar(GLuint unidadTextura = 0) const;

        GLuint getId() const { return _idTextura; }
        const std::string& getRuta() const { return _ruta; }
        unsigned getAncho() const { return _ancho; }
        unsigned getAlto() const { return _alto; }
    };
}

#endif //PRACTICA_1_PAG_TEXTURA_H
