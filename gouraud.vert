// GLSL 120 Compatible
#version 120

varying vec4 color;

// Separate uniforms for better compatibility
uniform vec3 material_colour;
uniform int material_useColour;
uniform float material_reflectance;
uniform vec3 ambientLight;
uniform float specularPower;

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

vec4 calcLightColour(vec3 light_colour,float light_intensity,vec3 position,vec3 to_light_dir, vec3 normal)
{
    vec4 diffuseColour = vec4(0.0);
    vec4 specColour = vec4(0.0);
    
    float diffuseFactor = max(dot(normal, to_light_dir), 0.0);
    diffuseColour = vec4(light_colour, 1.0)*light_intensity *diffuseFactor;
    
    vec3 camera_direction = normalize(-position);
    vec3 from_light_dir = -to_light_dir;
    vec3 reflected_light = normalize(reflect(from_light_dir, normal));
    
    float specularFactor = max(dot(camera_direction, reflected_light), 0.0);
    specularFactor = pow(specularFactor, specularPower);
    
    specColour = light_intensity *specularFactor* material_reflectance * vec4(light_colour, 1.0);
    
    return diffuseColour + specColour;
}

vec4 calcPointLight(vec3 position, vec3 normal)
{
    vec3 light_direction = pointLight_position - position;
    vec3 to_light_dir =normalize(light_direction);
    vec4 result = calcLightColour(pointLight_colour,pointLight_intensity,position, to_light_dir, normal);
    
    float distance = length(light_direction);
    float attenuationInv =pointLight_att_constant +pointLight_att_linear *distance +pointLight_att_exponent *distance * distance;
    
    return result/attenuationInv;
}

vec4 calcDirectionalLight(vec3 position, vec3 normal)
{
    return calcLightColour(directionalLight_colour, directionalLight_intensity,position, normalize(directionalLight_direction), normal);
}

void main()
{
    vec4 mvPos;
    if (modelViewMatrix[0][0]!= 0.0 || projectionMatrix[0][0] != 0.0)
    {
        mvPos =modelViewMatrix * gl_Vertex;
        gl_Position = projectionMatrix * mvPos;
    }
    else
    {
        mvPos = gl_ModelViewMatrix * gl_Vertex;
        gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
    }
    
    // Transform normal - use uniform matrix if available, otherwise built-in
    vec3 mvNorm;
    if (modelViewMatrix[0][0] != 0.0)
        mvNorm = normalize((modelViewMatrix* vec4(gl_Normal,0.0)).xyz);
    else
        mvNorm = normalize(gl_NormalMatrix * gl_Normal);
    
    // Calculate lighting per-vertex (Gouraud shading)
    color =vec4(ambientLight,1.0);
    color+= calcDirectionalLight(mvPos.xyz, mvNorm);
    color +=calcPointLight(mvPos.xyz, mvNorm);
}

