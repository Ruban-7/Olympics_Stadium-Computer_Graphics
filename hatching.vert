// GLSL 120 Compatible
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

// Point light uniforms
uniform vec3 pointLight_colour;
uniform vec3 pointLight_position;
uniform float pointLight_intensity;
uniform float pointLight_att_constant;
uniform float pointLight_att_linear;
uniform float pointLight_att_exponent;

// Directional light uniforms
uniform vec3 directionalLight_colour;
uniform vec3 directionalLight_direction;
uniform float directionalLight_intensity;

uniform mat4 modelViewMatrix;
uniform mat4 projectionMatrix;

vec4 calcLightColour(vec3 light_colour, float light_intensity,vec3 position, vec3 to_light_dir, vec3 normal)
{
    float diffuseFactor = max(dot(normal, to_light_dir), 0.0);
    return vec4(light_colour, 1.0) * light_intensity * diffuseFactor;
}

vec4 calcPointLight(vec3 position, vec3 normal)
{
    vec3 light_direction = pointLight_position - position;
    vec3 to_light_dir = normalize(light_direction);
    
    vec4 light_colour = calcLightColour(pointLight_colour, pointLight_intensity,position, to_light_dir, normal);
    
    float distance = length(light_direction);
    float attenuationInv = pointLight_att_constant +pointLight_att_linear * distance +pointLight_att_exponent * distance * distance;
    
    return light_colour/attenuationInv;
}

vec4 calcDirectionalLight(vec3 position, vec3 normal)
{
    return calcLightColour(directionalLight_colour, directionalLight_intensity,position, normalize(directionalLight_direction), normal);
}

void main()
{
    // Use uniform matrices if provided, otherwise use built-in matrices
    vec4 mvPos;
    if (modelViewMatrix[0][0]!= 0.0 || projectionMatrix[0][0] != 0.0)
    {
        mvPos = modelViewMatrix * gl_Vertex;
        gl_Position = projectionMatrix * mvPos;
    }
    else
    {
        mvPos = gl_ModelViewMatrix * gl_Vertex;
        gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
    }
    
    outTexCoord = gl_MultiTexCoord0.xy;
    
    // Transform normal - use uniform matrix if available, otherwise built-in
    if (modelViewMatrix[0][0] != 0.0)
        mvVertexNormal =normalize((modelViewMatrix * vec4(gl_Normal, 0.0)).xyz);
    else
        mvVertexNormal = normalize(gl_NormalMatrix * gl_Normal);
    
    mvVertexPos =mvPos.xyz;
    
    vec4 totalLight =calcDirectionalLight(mvVertexPos, mvVertexNormal);
    totalLight+= calcPointLight(mvVertexPos, mvVertexNormal);
    
    intensity =dot(normalize(directionalLight_direction), mvVertexNormal);
    
    vec3 pointDir =normalize(pointLight_position - mvVertexPos);
    intensity += dot(pointDir, mvVertexNormal);
    
    intensity = max(intensity, 0.0);
}

