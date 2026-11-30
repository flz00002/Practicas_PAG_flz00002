#version 410 core

out vec4 colorFragmento;

in salidaVS {
    vec3 posicionV;
    vec3 normalV;
    vec2 texCoords;
} entrada;

// Sampler de textura 2D
uniform sampler2D uMuestreador;

// Propiedades del material del modelo
uniform vec3 uKa;
uniform vec3 uKd;
uniform vec3 uKs;
uniform float uShininess;

// Propiedades de la luz activa (en espacio de visión)
uniform vec3 uIa;
uniform vec3 uId;
uniform vec3 uIs;
uniform vec3 uPosLuz;
uniform vec3 uDirLuz;
uniform float uCosGamma;
uniform float uExponenteS;

// --- SUBRUTINA 1: Elección del color base (Material vs Textura) ---
subroutine vec4 elegirColor();
subroutine uniform elegirColor uniformEleccionColor;

subroutine (elegirColor)
vec4 colorMaterial() {
    return vec4(uKd, 1.0);
}

subroutine (elegirColor)
vec4 colorTextura() {
    return texture(uMuestreador, entrada.texCoords);
}

// --- SUBRUTINA 2: Cálculo de iluminación / visualización ---
subroutine vec4 calcularColor(vec4 colorDePartida);
subroutine uniform calcularColor uniformCalculoColor;

subroutine (calcularColor)
vec4 colorAlambre(vec4 colorDePartida) {
    return vec4(1.0, 0.0, 0.0, 1.0);
}

subroutine (calcularColor)
vec4 luzAmbiente(vec4 colorDePartida) {
    // Si tiene textura, modulamos la luz ambiente por el color de la textura; si no, por Ka
    vec3 baseAmb = (colorDePartida.rgb == uKd) ? uKa : colorDePartida.rgb;
    return vec4(uIa * baseAmb, colorDePartida.a);
}

subroutine (calcularColor)
vec4 luzPuntual(vec4 colorDePartida) {
    vec3 n = normalize(entrada.normalV);
    vec3 l = normalize(uPosLuz - entrada.posicionV);
    vec3 v = normalize(-entrada.posicionV);
    vec3 r = reflect(-l, n);

    float diff = max(dot(n, l), 0.0);
    float spec = (diff > 0.0) ? pow(max(dot(r, v), 0.0), uShininess) : 0.0;

    vec3 color = (uId * colorDePartida.rgb * diff) + (uIs * uKs * spec);
    return vec4(color, colorDePartida.a);
}

subroutine (calcularColor)
vec4 luzDireccional(vec4 colorDePartida) {
    vec3 n = normalize(entrada.normalV);
    vec3 l = normalize(-uDirLuz);
    vec3 v = normalize(-entrada.posicionV);
    vec3 r = reflect(-l, n);

    float diff = max(dot(n, l), 0.0);
    float spec = (diff > 0.0) ? pow(max(dot(r, v), 0.0), uShininess) : 0.0;

    vec3 color = (uId * colorDePartida.rgb * diff) + (uIs * uKs * spec);
    return vec4(color, colorDePartida.a);
}

subroutine (calcularColor)
vec4 luzFoco(vec4 colorDePartida) {
    vec3 l = normalize(uPosLuz - entrada.posicionV);
    vec3 d = normalize(uDirLuz);

    float cosTheta = dot(-l, d);
    if (cosTheta < uCosGamma) {
        return vec4(0.0, 0.0, 0.0, colorDePartida.a);
    }

    float factorFoco = pow(cosTheta, uExponenteS);

    vec3 n = normalize(entrada.normalV);
    vec3 v = normalize(-entrada.posicionV);
    vec3 r = reflect(-l, n);

    float diff = max(dot(n, l), 0.0);
    float spec = (diff > 0.0) ? pow(max(dot(r, v), 0.0), uShininess) : 0.0;

    vec3 color = factorFoco * ((uId * colorDePartida.rgb * diff) + (uIs * uKs * spec));
    return vec4(color, colorDePartida.a);
}

void main() {
    vec4 colorBase = uniformEleccionColor();
    colorFragmento = uniformCalculoColor(colorBase);
}