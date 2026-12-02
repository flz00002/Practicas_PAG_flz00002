#include "glad/glad.h"
#include <GL/gl.h>
#include "Renderer.h"
#include <iostream>
#include <fstream>
#include <sstream>

namespace PAG
{
    Renderer* Renderer::instancia = nullptr;
    /**
    * Constructor por defecto
    */
    Renderer::Renderer (){ }
    /**
    * Destructor
    */
    Renderer::~Renderer () {
        _modelos.clear(); // Se destruyen automáticamente todos los objetos Modelo al salir
        _luces.clear();
        _texturas.clear();
    }
    /**
    * Consulta del objeto único de la clase
    * @return La dirección de memoria del objeto
    */
    Renderer& Renderer::getInstancia ()
    {
        if (!instancia){
            instancia = new Renderer;
    }
        return *instancia;
    }

    // Dibuja todos los modelos enviando matrices (Espacio de Visión) y material completo
    void Renderer::dibujarModelos(const glm::mat4& mProyeccion, const glm::mat4& mVision, const std::string& subrutinaCalculo) {
        bool soportaTexturas = _shaderProgram.existeSubrutina(GL_FRAGMENT_SHADER, "colorTextura");

        for (const auto& modelo : _modelos) {
            glm::mat4 mModel     = modelo->getMatrizModelado();
            glm::mat4 mModelView = mVision * mModel;
            glm::mat4 mvp        = mProyeccion * mModelView;
            glm::mat4 mNormal    = glm::transpose(glm::inverse(mModelView));

            _shaderProgram.setUniform("mModelViewProj", mvp);
            _shaderProgram.setUniform("mModelView", mModelView);
            _shaderProgram.setUniform("mNormal", mNormal);

            const auto& mat = modelo->getMaterial();
            _shaderProgram.setUniform("uKa", mat.Ka);
            _shaderProgram.setUniform("uKd", mat.Kd);
            _shaderProgram.setUniform("uKs", mat.Ks);
            _shaderProgram.setUniform("uShininess", mat.shininess);

            if (soportaTexturas && !subrutinaCalculo.empty()) {
                bool aplicarTex = _usarTexturas && modelo->tieneTextura();
                std::string subrutinaColor = aplicarTex ? "colorTextura" : "colorMaterial";

                if (aplicarTex) {
                    mat.textura->activar(0);
                    _shaderProgram.setUniform("uMuestreador", 0);
                }

                _shaderProgram.activarMultiplesSubrutinas(GL_FRAGMENT_SHADER, {
                    {"uniformEleccionColor", subrutinaColor},
                    {"uniformCalculoColor",  subrutinaCalculo}
                });
            }

            modelo->dibujar();
        }
    }

    /**
    * Método para hacer el refresco de la escena
    */
    void Renderer::refrescar (){
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        _shaderProgram.activar();

        glm::mat4 mProyeccion = _camara.getMatrizProyeccion();
        glm::mat4 mVision     = _camara.getMatrizVision();

        bool soportaTexturas = _shaderProgram.existeSubrutina(GL_FRAGMENT_SHADER, "colorTextura");

        // Modo Alambre: 1 sola pasada con subrutina colorRojo
        if (_modoAlambre) {
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            _shaderProgram.activarSubrutina(GL_FRAGMENT_SHADER, "colorRojo");
            dibujarModelos(mProyeccion, mVision);
            return;
        }

        // Modo Sólido
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        // Retrocompatibilidad
        if (_shaderProgram.existeSubrutina(GL_FRAGMENT_SHADER, "colorSolido")) {
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            _shaderProgram.activarSubrutina(GL_FRAGMENT_SHADER, "colorSolido");
            dibujarModelos(mProyeccion, mVision);
            return;
        }

        // Rendering multipasada para fuentes de luz (pag05)
        bool esPrimeraLuz = true;

        for (const auto& luz : _luces) {
            if (!luz.isActiva()) continue;

            // Configuración de función de mezcla según el orden de la pasada
            if (esPrimeraLuz) {
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                esPrimeraLuz = false;
            } else {
                glBlendFunc(GL_SRC_ALPHA, GL_ONE);
            }

            std::string subrutinaLuz;

            // Selección de subrutina y envío de parámetros de la luz en espacio de visión
            switch (luz.getTipo()) {
                case TipoLuz::AMBIENTE:
                    subrutinaLuz = "luzAmbiente";
                    _shaderProgram.activarSubrutina(GL_FRAGMENT_SHADER, "luzAmbiente");
                    _shaderProgram.setUniform("uIa", luz.getIa());
                    break;

                case TipoLuz::PUNTUAL: {
                    subrutinaLuz = "luzPuntual";
                    _shaderProgram.activarSubrutina(GL_FRAGMENT_SHADER, "luzPuntual");
                    _shaderProgram.setUniform("uId", luz.getId());
                    _shaderProgram.setUniform("uIs", luz.getIs());
                    glm::vec3 posV = glm::vec3(mVision * glm::vec4(luz.getPosicion(), 1.0f));
                    _shaderProgram.setUniform("uPosLuz", posV);
                    break;
                }

                case TipoLuz::DIRECCIONAL: {
                    subrutinaLuz = "luzDireccional";
                    _shaderProgram.activarSubrutina(GL_FRAGMENT_SHADER, "luzDireccional");
                    _shaderProgram.setUniform("uId", luz.getId());
                    _shaderProgram.setUniform("uIs", luz.getIs());
                    glm::vec3 dirV = glm::normalize(glm::vec3(mVision * glm::vec4(luz.getDireccion(), 0.0f)));
                    _shaderProgram.setUniform("uDirLuz", dirV);
                    break;
                }

                case TipoLuz::FOCO: {
                    subrutinaLuz = "luzFoco";
                    _shaderProgram.activarSubrutina(GL_FRAGMENT_SHADER, "luzFoco");
                    _shaderProgram.setUniform("uId", luz.getId());
                    _shaderProgram.setUniform("uIs", luz.getIs());
                    glm::vec3 posV = glm::vec3(mVision * glm::vec4(luz.getPosicion(), 1.0f));
                    glm::vec3 dirV = glm::normalize(glm::vec3(mVision * glm::vec4(luz.getDireccion(), 0.0f)));
                    _shaderProgram.setUniform("uPosLuz", posV);
                    _shaderProgram.setUniform("uDirLuz", dirV);
                    _shaderProgram.setUniform("uCosGamma", glm::cos(glm::radians(luz.getGamma())));
                    _shaderProgram.setUniform("uExponenteS", luz.getS());
                    break;
                }
            }

            if (!soportaTexturas) {
                _shaderProgram.activarSubrutina(GL_FRAGMENT_SHADER, subrutinaLuz);
            }
            dibujarModelos(mProyeccion, mVision, subrutinaLuz);
        }

        // Si todas las luces están apagadas, dibujamos una pasada ambiente negra para no ocultar la geometría
        if (esPrimeraLuz) {
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            _shaderProgram.setUniform("uIa", glm::vec3(0.0f));
            if (!soportaTexturas) {
                _shaderProgram.activarSubrutina(GL_FRAGMENT_SHADER, "luzAmbiente");
            }
            dibujarModelos(mProyeccion, mVision, "luzAmbiente");
        }
    }

    void Renderer::setViewport (int width, int height) {
        glViewport(0, 0, width, height);
        if (height > 0) {
            _camara.setViewportRatio((float)width / (float)height);
        }
    }

    float Renderer::getbgRed() {
        return _colorBorrado[0];
    }

    float Renderer::getbgGreen() {
        return _colorBorrado[1];
    }

    float Renderer::getbgBlue() {
        return _colorBorrado[2];
    }

    void Renderer::setbgRed (float bgRed) {
        _colorBorrado[0] = bgRed;
    }
    void Renderer::setbgGreen (float bgGreen) {
        _colorBorrado[1] = bgGreen;
    }
    void Renderer::setbgBlue (float bgBlue) {
        _colorBorrado[2] = bgBlue;
    }

    void Renderer::colorear () {
        glClearColor(_colorBorrado[0],_colorBorrado[1],_colorBorrado[2],_colorBorrado[3]);
    }

    void Renderer::activarTestProfundidad() {
        glEnable(GL_BLEND);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
    }

    void Renderer::informePropiedades() {
        std::cout << glGetString ( GL_RENDERER ) << std::endl
    << glGetString ( GL_VENDOR ) << std::endl
    << glGetString ( GL_VERSION ) << std::endl
    << glGetString ( GL_SHADING_LANGUAGE_VERSION ) << std::endl;
    }

    /**
    * Método para crear, compilar y enlazar el shader program
    * @note No se incluye ninguna comprobación de errores
    */
    void PAG::Renderer::creaShaderProgram(const std::string& nombreBase) {
        _shaderProgram.compilarYEnlazar(nombreBase);
    }

    // Implementación de la gestión dinámica de mallas
    void PAG::Renderer::anadirTrianguloProcedural(const std::string& nombre) {
        auto modelo = std::make_unique<Modelo>(nombre);
        modelo->creaTrianguloProcedural();
        _modelos.push_back(std::move(modelo));
    }

    void PAG::Renderer::cargarModeloOBJ(const std::string& rutaArchivo, const std::string& nombre) {
        auto modelo = std::make_unique<Modelo>(nombre);
        modelo->cargarOBJ(rutaArchivo);
        _modelos.push_back(std::move(modelo));
    }

    void PAG::Renderer::eliminarModelo(size_t indice) {
        if (indice < _modelos.size()) {
            _modelos.erase(_modelos.begin() + indice);
        }
    }

    void PAG::Renderer::vaciarEscena() {
        _modelos.clear();
    }

    // Gestión de luces de la escena
    void PAG::Renderer::anadirLuz(const std::string& nombre, TipoLuz tipo) {
        _luces.emplace_back(nombre, tipo);
    }

    void PAG::Renderer::eliminarLuz(size_t indice) {
        if (indice < _luces.size()) {
            _luces.erase(_luces.begin() + indice);
        }
    }

    // Creación inicial de luces a distintos lados del modelo
    void PAG::Renderer::inicializarLucesPorDefecto() {
        _luces.clear();

        Luz luzAmb("Luz_Ambiente", TipoLuz::AMBIENTE);
        luzAmb.setIa(glm::vec3(0.2f, 0.2f, 0.25f));
        _luces.push_back(luzAmb);

        Luz luzPunt("Luz_Puntual_Izq", TipoLuz::PUNTUAL);
        luzPunt.setPosicion(glm::vec3(-3.0f, 2.0f, 3.0f));
        luzPunt.setId(glm::vec3(0.9f, 0.85f, 0.8f));
        luzPunt.setIs(glm::vec3(1.0f, 1.0f, 1.0f));
        _luces.push_back(luzPunt);

        Luz luzDir("Luz_Direccional_Der", TipoLuz::DIRECCIONAL);
        luzDir.setDireccion(glm::vec3(-1.0f, -0.5f, -0.5f));
        luzDir.setId(glm::vec3(0.3f, 0.5f, 0.9f));
        luzDir.setIs(glm::vec3(0.5f, 0.7f, 1.0f));
        _luces.push_back(luzDir);
    }

    // Carga de imagen PNG y almacenamiento en la biblioteca de texturas
    void PAG::Renderer::cargarTextura(const std::string& rutaArchivo) {
        auto tex = std::make_shared<Textura>(rutaArchivo);
        _texturas.push_back(tex);
    }

    // Vincula una textura de la biblioteca (o nullptr si indiceTextura < 0) al modelo indicado
    void PAG::Renderer::asignarTexturaAModelo(size_t indiceModelo, int indiceTextura) {
        if (indiceModelo >= _modelos.size()) return;

        if (indiceTextura < 0 || indiceTextura >= static_cast<int>(_texturas.size())) {
            _modelos[indiceModelo]->asignarTextura(nullptr);
        } else {
            _modelos[indiceModelo]->asignarTextura(_texturas[indiceTextura]);
        }
    }

    /**
    * Método para inicializar los parámetros globales de OpenGL
    */
    void PAG::Renderer::inicializaOpenGL ( ){
        glClearColor ( _colorBorrado[0], _colorBorrado[1], _colorBorrado[2], _colorBorrado[3] );
        glEnable ( GL_BLEND );
        glEnable ( GL_DEPTH_TEST );
        glDepthFunc ( GL_LEQUAL );
        glEnable ( GL_MULTISAMPLE );
    }


}

