// GLSL 120 Compatible
#version 120

// Inputs from vertex shader
varying vec2 outTexCoord;
varying vec3 mvVertexNormal;
varying vec3 mvVertexPos;
varying float lightIntensity;
uniform vec3 material_colour;
uniform int material_useColour;
uniform float material_reflectance;
uniform vec3 ambientLight;

void main()
{
   float u = clamp(outTexCoord.s,0.0, 1.0);
   float v =clamp(outTexCoord.t, 0.0,1.0);
   float nRows =16.0;
   float row = v *nRows;
   float col =u*nRows;

   vec4 black = vec4(0.0,0.0, 0.0, 1.0);
   vec4 white =vec4(1.0, 1.0,1.0, 1.0);
   vec4 fragColorTemp;
   float rowEven =mod(floor(row),2.0);
   float colEven = mod(floor(col), 2.0);
   float pattern =abs(rowEven-colEven);
   fragColorTemp=mix(black,white,pattern);
   vec4 totalLight =vec4(ambientLight, 1.0);

   totalLight += vec4(lightIntensity, lightIntensity, lightIntensity, 1.0);

   fragColorTemp *= totalLight;
   gl_FragColor = fragColorTemp;
}

