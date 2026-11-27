//
// Created by felip on 27/11/2026.
//

#ifndef PRACTICA_1_PAG_LUZ_H
#define PRACTICA_1_PAG_LUZ_H

#include <glm/glm.hpp>
#include <string>

namespace PAG {

    /**
     * @brief Enumeración de los cuatro tipos de fuentes luminosas soportadas.
     */
    enum class TipoLuz {
        AMBIENTE = 0,
        PUNTUAL,
        DIRECCIONAL,
        FOCO
    };

    /**
     * @brief Clase única que encapsula los atributos de cualquier tipo de luz.
     */
    class Luz {
    private:
        std::string _nombre = "Luz";
        TipoLuz _tipo = TipoLuz::PUNTUAL;
        bool _activa = true;

        // Intensidades de color
        glm::vec3 _Ia = glm::vec3(0.2f, 0.2f, 0.2f); ///< Color ambiente
        glm::vec3 _Id = glm::vec3(0.8f, 0.8f, 0.8f); ///< Color difuso
        glm::vec3 _Is = glm::vec3(1.0f, 1.0f, 1.0f); ///< Color especular

        // Parámetros geométricos
        glm::vec3 _posicion  = glm::vec3(2.0f, 2.0f, 2.0f);   ///< Posición (Puntual y Foco)
        glm::vec3 _direccion = glm::vec3(-1.0f, -1.0f, -1.0f); ///< Dirección desde la fuente hacia la escena (Direccional y Foco)

        // Parámetros específicos de foco (Spotlight)
        float _gamma = 25.0f; ///< Ángulo de apertura del cono en grados
        float _s     = 16.0f; ///< Exponente para bordes suaves del cono

    public:
        Luz() = default;
        Luz(const std::string& nombre, TipoLuz tipo);
        Luz(const Luz& otra) = default;
        Luz& operator=(const Luz& otra) = default;
        ~Luz() = default;

        // Getters y Setters
        const std::string& getNombre() const { return _nombre; }
        void setNombre(const std::string& nombre) { _nombre = nombre; }

        TipoLuz getTipo() const { return _tipo; }
        void setTipo(TipoLuz tipo) { _tipo = tipo; }

        bool isActiva() const { return _activa; }
        void setActiva(bool activa) { _activa = activa; }

        const glm::vec3& getIa() const { return _Ia; }
        void setIa(const glm::vec3& ia) { _Ia = ia; }

        const glm::vec3& getId() const { return _Id; }
        void setId(const glm::vec3& id) { _Id = id; }

        const glm::vec3& getIs() const { return _Is; }
        void setIs(const glm::vec3& is) { _Is = is; }

        const glm::vec3& getPosicion() const { return _posicion; }
        void setPosicion(const glm::vec3& pos) { _posicion = pos; }

        const glm::vec3& getDireccion() const { return _direccion; }
        void setDireccion(const glm::vec3& dir) { _direccion = dir; }

        float getGamma() const { return _gamma; }
        void setGamma(float gamma) { _gamma = gamma; }

        float getS() const { return _s; }
        void setS(float s) { _s = s; }
    };

}

#endif // PRACTICA_1_PAG_LUZ_H
