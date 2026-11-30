//
// Created by felip on 30/11/2026.
//

#include "Textura.h"
#include "lodepng/lodepng.h"
#include <vector>
#include <cstring>
#include <stdexcept>

namespace PAG {

    Textura::Textura(const std::string& rutaArchivo) {
        cargarPNG(rutaArchivo);
    }

    Textura::~Textura() {
        purgar();
    }

    void Textura::purgar() {
        if (_idTextura != 0) {
            glDeleteTextures(1, &_idTextura);
            _idTextura = 0;
        }
        _ancho = 0;
        _alto = 0;
    }

    void Textura::cargarPNG(const std::string& rutaArchivo) {
        std::vector<unsigned char> imagen;
        unsigned ancho = 0, alto = 0;

        unsigned error = lodepng::decode(imagen, ancho, alto, rutaArchivo);
        if (error) {
            throw std::runtime_error("Error al cargar textura PNG (" + rutaArchivo + "): " + lodepng_error_text(error));
        }

        // Volteo vertical de la imagen (PNG tiene Y=0 arriba; OpenGL tiene Y=0 abajo) mediante memcpy
        const size_t bytesPorFila = static_cast<size_t>(ancho) * 4;
        std::vector<unsigned char> filaTemporal(bytesPorFila);

        for (unsigned i = 0; i < alto / 2; ++i) {
            unsigned char* filaSuperior = imagen.data() + i * bytesPorFila;
            unsigned char* filaInferior = imagen.data() + (alto - 1 - i) * bytesPorFila;

            std::memcpy(filaTemporal.data(), filaSuperior, bytesPorFila);
            std::memcpy(filaSuperior, filaInferior, bytesPorFila);
            std::memcpy(filaInferior, filaTemporal.data(), bytesPorFila);
        }

        purgar();
        _ruta = rutaArchivo;
        _ancho = ancho;
        _alto = alto;

        glGenTextures(1, &_idTextura);
        glBindTexture(GL_TEXTURE_2D, _idTextura);

        // Parámetros de wrapping y filtrado lineal con mipmaps
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, static_cast<GLsizei>(_ancho), static_cast<GLsizei>(_alto),
                     0, GL_RGBA, GL_UNSIGNED_BYTE, imagen.data());
        glGenerateMipmap(GL_TEXTURE_2D);

        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void Textura::activar(GLuint unidadTextura) const {
        if (_idTextura != 0) {
            glActiveTexture(GL_TEXTURE0 + unidadTextura);
            glBindTexture(GL_TEXTURE_2D, _idTextura);
        }
    }

}
