#version 120

varying vec4 color;

// Separate uniforms for better compatibility
uniform vec3 material_colour;
uniform int material_useColour;
uniform float material_reflectance;

void main()
{
    gl_FragColor = color * vec4(material_colour, 1.0);
}

