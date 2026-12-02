//
// Created by felip on 21/09/2026.
//

#ifndef PRACTICA_1_PAG_RENDERER_H
#define PRACTICA_1_PAG_RENDERER_H

#include <glad/glad.h>
#include <iostream>
#include <memory>

#include "ShaderProgram.h"
#include "Camara.h"
#include "Modelo.h"
#include "Luz.h"
#include "Textura.h"

/**
* Espacio de nombres para las prácticas de Programación de Aplicaciones Gráficas
*/
namespace PAG
{
    /**
    * @brief Clase encargada de encapsular la gestión del área de dibujo
    * OpenGL
    *
    * Esta clase coordina el renderizado de las escenas OpenGL. Se implementa
    * aplicando el patrón de diseño Singleton. Está pensada para que las
    * funciones callback hagan llamadas a sus métodos
    */
    class Renderer
    {
    private:
        static Renderer* instancia; ///< Puntero al único objeto
        Renderer ();

        ShaderProgram _shaderProgram;
        Camara _camara;

        std::vector<std::unique_ptr<Modelo>> _modelos; // Vector dinámico de modelos en la escena
        std::vector<Luz> _luces; // Colección de fuentes luminosas de la escena
        std::vector<std::shared_ptr<Textura>> _texturas; // Biblioteca de texturas cargadas

        bool _modoAlambre = true; // Control de renderizado en alambre para visualizar geometrías sin iluminación
        bool _usarTexturas = true; // Control global para mostrar/ocultar texturas en la escena
        float _colorBorrado[4]={0.2f,0.3f,0.3f,1.0f};

        // Método auxiliar para enviar los uniforms de un modelo y dibujarlo
        void dibujarModelos(const glm::mat4& mProyeccion, const glm::mat4& mVision, const std::string& subrutinaCalculo = "");
    public:
        virtual ~Renderer ();
        static Renderer& getInstancia ();

        void refrescar ();
        void setViewport(int width, int height);
        void colorear();
        float getbgRed ();
        float getbgGreen ();
        float getbgBlue ();
        void setbgRed (float bgRed);
        void setbgGreen (float bgGreen);
        void setbgBlue (float bgBlue);

        void activarTestProfundidad();
        void informePropiedades();

        void creaShaderProgram(const std::string& nombreBase="pag03");

        // Métodos de gestión de la colección de modelos
        void anadirTrianguloProcedural(const std::string& nombre = "Triangulo"); // Añade una malla triangular predefinida
        void cargarModeloOBJ(const std::string& rutaArchivo, const std::string& nombre); // Carga un archivo OBJ mediante Assimp
        void eliminarModelo(size_t indice); // Elimina un modelo de la escena por su índice
        void vaciarEscena(); // Borra todos los modelos

        // Métodos de gestión de luces
        void anadirLuz(const std::string& nombre, TipoLuz tipo);
        void eliminarLuz(size_t indice);
        std::vector<Luz>& getLuces() { return _luces; }
        void inicializarLucesPorDefecto();

        // Gestión de biblioteca de texturas y asignación a modelos
        void cargarTextura(const std::string& rutaArchivo);
        void asignarTexturaAModelo(size_t indiceModelo, int indiceTextura); // -1 para quitar textura
        std::vector<std::shared_ptr<Textura>>& getTexturas() { return _texturas; }
        bool getUsarTexturas() const { return _usarTexturas; }
        void setUsarTexturas(bool usar) { _usarTexturas = usar; }

        std::vector<std::unique_ptr<Modelo>>& getModelos() { return _modelos; } // Getter de los modelos
        bool getModoAlambre() const { return _modoAlambre; } // Consulta del modo alambre
        void setModoAlambre(bool alambre) { _modoAlambre = alambre; } // Modificador del modo alambre

        void creaModelo();

        void inicializaOpenGL();

        Camara& getCamara() { return _camara; }
    };
}


#endif //PRACTICA_1_PAG_RENDERER_H
