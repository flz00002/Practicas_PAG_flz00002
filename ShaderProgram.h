//
// Created by felip on 05/10/2026.
//

#ifndef PRACTICA_1_PAG_SHADERPROGRAM_H
#define PRACTICA_1_PAG_SHADERPROGRAM_H

#include <glad/glad.h>
#include <string>
#include <stdexcept>
#include <glm/glm.hpp>

namespace PAG {
    class ShaderProgram {
    private:
        GLuint idSP = 0; ///< Identificador del Shader Program de OpenGL

        std::string cargarArchivoTexto(const std::string& ruta);

    public:
        ShaderProgram();
        ~ShaderProgram();

        void compilarYEnlazar(const std::string& nombreBase);
        void activar() const;
        void purgar();

        void setUniform(const std::string& nombre, const glm::mat4& matriz);
        void setUniform(const std::string& nombre, const glm::vec3& vector);
        void setUniform(const std::string& nombre, float valor);
        void setUniform(const std::string& nombre, int valor);

        // Selección de subrutinas GLSL en tiempo de ejecución
        void activarSubrutina(GLenum shaderType, const std::string& nombreSubrutina) const;
        // Gestión de múltiples subrutinas simultáneas en un mismo shader
        void activarMultiplesSubrutinas(GLenum shaderType, const std::vector<std::pair<std::string, std::string>>& asignaciones) const;
        bool existeSubrutina(GLenum shaderType, const std::string& nombreSubrutina) const;

        GLuint getId() const { return idSP; }
    };
}

#endif // PRACTICA_1_PAG_SHADERPROGRAM_H
