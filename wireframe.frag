#version 120

varying vec3 vBC;
varying float lightIntensity;

uniform vec3 material_colour;

uniform int material_useColour;

uniform float material_reflectance;

uniform vec3 ambientLight;

void main()
{
    vec3 edgeTest = step(vBC, vec3(0.02));

    bool isEdge = (edgeTest.x > 0.0 ||edgeTest.y > 0.0 ||edgeTest.z > 0.0);

    vec4 white = vec4(1.0, 1.0, 1.0, 1.0);

    vec4 black = vec4(0.0, 0.0, 0.0, 1.0);
    
    // For edges, keep them white (visible wireframe)
    // For faces, use lighting to make them brighter/darker based on light direction
    vec4 faceColor = vec4(lightIntensity * 0.3, lightIntensity * 0.3, lightIntensity * 0.3, 1.0);
    faceColor += vec4(ambientLight, 1.0) * 0.2; 
    vec4 color = isEdge? white :faceColor;

    gl_FragColor = color;

}

