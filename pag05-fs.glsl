#version 410 core

out vec4 colorFragmento;

in salidaVS {
    vec3 posicionV;
    vec3 normalV;
} entrada;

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
uniform vec3 uDirLuz;      // Dirección DESDE la fuente luminosa HACIA la escena
uniform float uCosGamma;   // cos(radians(gamma))
uniform float uExponenteS; // Exponente de suavizado de bordes del foco

subroutine vec4 fCalcularColor();
subroutine uniform fCalcularColor uMetodoColorElegido;

// Modo alambre (Wireframe)
subroutine (fCalcularColor)
vec4 colorRojo() {
    return vec4(1.0, 0.0, 0.0, 1.0);
}

// Luz Ambiente
subroutine (fCalcularColor)
vec4 luzAmbiente() {
    vec3 color = uIa * uKa;
    return vec4(color, 1.0);
}

// Luz Puntual
subroutine (fCalcularColor)
vec4 luzPuntual() {
    vec3 n = normalize(entrada.normalV);
    vec3 l = normalize(uPosLuz - entrada.posicionV);
    vec3 v = normalize(-entrada.posicionV); // Cámara en (0,0,0) en espacio de visión
    vec3 r = reflect(-l, n);

    float diff = max(dot(n, l), 0.0);
    float spec = (diff > 0.0) ? pow(max(dot(r, v), 0.0), uShininess) : 0.0;

    vec3 color = (uId * uKd * diff) + (uIs * uKs * spec);
    return vec4(color, 1.0);
}

// Luz Direccional
subroutine (fCalcularColor)
vec4 luzDireccional() {
    vec3 n = normalize(entrada.normalV);
    vec3 l = normalize(-uDirLuz); // Vector hacia la fuente luminosa
    vec3 v = normalize(-entrada.posicionV);
    vec3 r = reflect(-l, n);

    float diff = max(dot(n, l), 0.0);
    float spec = (diff > 0.0) ? pow(max(dot(r, v), 0.0), uShininess) : 0.0;

    vec3 color = (uId * uKd * diff) + (uIs * uKs * spec);
    return vec4(color, 1.0);
}

// Foco de Luz (Spotlight)
subroutine (fCalcularColor)
vec4 luzFoco() {
    vec3 l = normalize(uPosLuz - entrada.posicionV); // Del fragmento al foco
    vec3 d = normalize(uDirLuz);                     // Dirección hacia donde apunta el foco

    float cosTheta = dot(-l, d);

    // Si está fuera del cono de apertura, no recibe iluminación de este foco
    if (cosTheta < uCosGamma) {
        return vec4(0.0, 0.0, 0.0, 1.0);
    }

    float factorFoco = pow(cosTheta, uExponenteS);

    vec3 n = normalize(entrada.normalV);
    vec3 v = normalize(-entrada.posicionV);
    vec3 r = reflect(-l, n);

    float diff = max(dot(n, l), 0.0);
    float spec = (diff > 0.0) ? pow(max(dot(r, v), 0.0), uShininess) : 0.0;

    vec3 color = factorFoco * ((uId * uKd * diff) + (uIs * uKs * spec));
    return vec4(color, 1.0);
}

void main() {
    colorFragmento = uMetodoColorElegido();
}