//
// Created by felip on 05/10/2026.
//

#include "ShaderProgram.h"
#include <fstream>
#include <sstream>
#include <glm/gtc/type_ptr.hpp>

namespace PAG {

    ShaderProgram::ShaderProgram() : idSP(0) {}

    ShaderProgram::~ShaderProgram() {
        purgar();
    }

    void ShaderProgram::purgar() {
        if (idSP != 0) {
            glDeleteProgram(idSP);
            idSP = 0;
        }
    }

    std::string ShaderProgram::cargarArchivoTexto(const std::string& ruta) {
        std::ifstream archivo(ruta);
        if (!archivo.is_open()) {
            throw std::runtime_error("No se pudo abrir el archivo de shader: " + ruta);
        }
        std::stringstream buffer;
        buffer << archivo.rdbuf();
        return buffer.str();
    }

    void ShaderProgram::compilarYEnlazar(const std::string& nombreBase) {
        std::string rutaVS = nombreBase + "-vs.glsl";
        std::string rutaFS = nombreBase + "-fs.glsl";

        std::string codigoVS = cargarArchivoTexto(rutaVS);
        std::string codigoFS = cargarArchivoTexto(rutaFS);

        GLint exito = 0;
        GLchar infoLog[1024];

        GLuint idVS = glCreateShader(GL_VERTEX_SHADER);
        const GLchar* fuenteVS = codigoVS.c_str();
        glShaderSource(idVS, 1, &fuenteVS, nullptr);
        glCompileShader(idVS);

        glGetShaderiv(idVS, GL_COMPILE_STATUS, &exito);
        if (!exito) {
            glGetShaderInfoLog(idVS, 1024, nullptr, infoLog);
            glDeleteShader(idVS);
            throw std::runtime_error("Error Vertex Shader (" + rutaVS + "):\n" + std::string(infoLog));
        }

        GLuint idFS = glCreateShader(GL_FRAGMENT_SHADER);
        const GLchar* fuenteFS = codigoFS.c_str();
        glShaderSource(idFS, 1, &fuenteFS, nullptr);
        glCompileShader(idFS);

        glGetShaderiv(idFS, GL_COMPILE_STATUS, &exito);
        if (!exito) {
            glGetShaderInfoLog(idFS, 1024, nullptr, infoLog);
            glDeleteShader(idVS);
            glDeleteShader(idFS);
            throw std::runtime_error("Error Fragment Shader (" + rutaFS + "):\n" + std::string(infoLog));
        }

        GLuint nuevoSP = glCreateProgram();
        glAttachShader(nuevoSP, idVS);
        glAttachShader(nuevoSP, idFS);
        glLinkProgram(nuevoSP);

        glGetProgramiv(nuevoSP, GL_LINK_STATUS, &exito);
        if (!exito) {
            glGetProgramInfoLog(nuevoSP, 1024, nullptr, infoLog);
            glDetachShader(nuevoSP, idVS);
            glDetachShader(nuevoSP, idFS);
            glDeleteShader(idVS);
            glDeleteShader(idFS);
            glDeleteProgram(nuevoSP);
            throw std::runtime_error("Error al enlazar Shader Program:\n" + std::string(infoLog));
        }

        glDetachShader(nuevoSP, idVS);
        glDetachShader(nuevoSP, idFS);
        glDeleteShader(idVS);
        glDeleteShader(idFS);

        // Liberar el programa anterior si existía uno compilado
        purgar();
        idSP = nuevoSP;
    }

    void ShaderProgram::activar() const {
        if (idSP != 0) {
            glUseProgram(idSP);
        }
    }

    void ShaderProgram::setUniform(const std::string& nombre, const glm::mat4& matriz) {
        if (idSP != 0) {
            GLint location = glGetUniformLocation(idSP, nombre.c_str());
            if (location != -1) {
                glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matriz));
            }
        }
    }

    void ShaderProgram::setUniform(const std::string& nombre, const glm::vec3& vector) {
        if (idSP != 0) {
            GLint location = glGetUniformLocation(idSP, nombre.c_str());
            if (location != -1) {
                glUniform3fv(location, 1, glm::value_ptr(vector));
            }
        }
    }

    void ShaderProgram::activarSubrutina(GLenum shaderType, const std::string& nombreSubrutina) const {
        if (idSP == 0) return;

        // Verificar si el shader actual tiene subrutinas activas para este stage
        GLint numSubrutinas = 0;
        glGetProgramStageiv(idSP, shaderType, GL_ACTIVE_SUBROUTINE_UNIFORMS, &numSubrutinas);

        // Si el shader no tiene subrutinas (como pag03), no hacemos nada
        if (numSubrutinas <= 0) return;

        GLuint index = glGetSubroutineIndex(idSP, shaderType, nombreSubrutina.c_str());
        if (index != GL_INVALID_INDEX) {
            glUniformSubroutinesuiv(shaderType, 1, &index);
        }
    }

    // Paso de uniforms escalares float
    void ShaderProgram::setUniform(const std::string& nombre, float valor) {
        if (idSP != 0) {
            GLint location = glGetUniformLocation(idSP, nombre.c_str());
            if (location != -1) {
                glUniform1f(location, valor);
            }
        }
    }

    // Comprobación de existencia de subrutina (para retrocompatibilidad con pag04)
    bool ShaderProgram::existeSubrutina(GLenum shaderType, const std::string& nombreSubrutina) const {
        if (idSP == 0) return false;
        GLint numSubrutinas = 0;
        glGetProgramStageiv(idSP, shaderType, GL_ACTIVE_SUBROUTINE_UNIFORMS, &numSubrutinas);
        if (numSubrutinas <= 0) return false;

        GLuint index = glGetSubroutineIndex(idSP, shaderType, nombreSubrutina.c_str());
        return index != GL_INVALID_INDEX;
    }

    // Paso de uniforms enteros
    void ShaderProgram::setUniform(const std::string& nombre, int valor) {
        if (idSP != 0) {
            GLint location = glGetUniformLocation(idSP, nombre.c_str());
            if (location != -1) {
                glUniform1i(location, valor);
            }
        }
    }

    // Selección simultánea de múltiples subrutinas
    void ShaderProgram::activarMultiplesSubrutinas(GLenum shaderType, const std::vector<std::pair<std::string, std::string>>& asignaciones) const {
        if (idSP == 0) return;

        GLint tam = 0;
        glGetProgramStageiv(idSP, shaderType, GL_ACTIVE_SUBROUTINE_UNIFORMS, &tam);
        if (tam <= 0) return;

        std::vector<GLuint> indices(tam, 0);

        for (const auto& par : asignaciones) {
            GLint posUniform = glGetSubroutineUniformLocation(idSP, shaderType, par.first.c_str());
            if (posUniform == -1) {
                throw std::runtime_error("No se ha podido localizar el uniform de subrutina: " + par.first);
            }

            GLuint aux = glGetSubroutineIndex(idSP, shaderType, par.second.c_str());
            if (aux == GL_INVALID_INDEX) {
                throw std::runtime_error("No se ha podido localizar la implementacion de subrutina: " + par.second);
            }

            if (posUniform >= 0 && posUniform < tam) {
                indices[posUniform] = aux;
            }
        }

        glUniformSubroutinesuiv(shaderType, tam, indices.data());
    }
}