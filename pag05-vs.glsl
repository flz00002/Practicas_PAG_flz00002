#version 410 core

layout (location = 0) in vec3 posicion;
layout (location = 1) in vec3 normal;

uniform mat4 mModelViewProj;
uniform mat4 mModelView;
uniform mat4 mNormal;

out salidaVS {
    vec3 posicionV;
    vec3 normalV;
} salida;

void main() {
    // Transformación de vértice y normal al espacio de visión
    salida.posicionV = vec3(mModelView * vec4(posicion, 1.0));
    salida.normalV   = normalize(vec3(mNormal * vec4(normal, 0.0)));

    gl_Position = mModelViewProj * vec4(posicion, 1.0);
}