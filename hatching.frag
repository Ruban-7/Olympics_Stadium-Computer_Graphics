#version 120

varying vec2 outTexCoord;
varying vec3 mvVertexNormal;
varying vec3 mvVertexPos;
varying float intensity;

// Separate uniforms for better compatibility
uniform vec3 material_colour;
uniform int material_useColour;
uniform float material_reflectance;
uniform vec3 ambientLight;

void main()
{
    float u = clamp(outTexCoord.s, 0.0, 1.0);
    float v = clamp(outTexCoord.t, 0.0, 1.0);
    int nRows = 64;
    
    int row = int(v * float(nRows));
    int col = int(u * float(nRows));
    
    // GLSL 1.20 fallback – no dFdx/dFdy available
    float freq = 8.0;
    
    float sawtooth = fract(u * freq * freq);
    float triangle = abs(2.0 * sawtooth - 1.0);
    float square = step(0.5, triangle);
    
    vec4 hatch = vec4(vec3(square), 1.0) * intensity;
    
    gl_FragColor = hatch * vec4(material_colour, 1.0);
}

