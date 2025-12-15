// GLSL 120 Compatible

#version 120

// We manually assign barycentric coords per vertex (1,0,0), (0,1,0), (0,0,1)
// Note: barycentric coordinates need to be provided via vertex attribute
attribute vec3 barycentric;

varying vec3 vBC;
varying float lightIntensity;

uniform mat4 modelViewMatrix;
uniform mat4 projectionMatrix;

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

vec4 calcPointLight(vec3 position, vec3 normal)
{
    vec3 light_direction = pointLight_position - position;
    vec3 to_light_dir = normalize(light_direction);
    float diffuseFactor = max(dot(normal, to_light_dir), 0.0);
    
    float distance = length(light_direction);
    float attenuationInv = pointLight_att_constant +pointLight_att_linear * distance +pointLight_att_exponent * distance * distance;
    
    return vec4(pointLight_colour, 1.0) * pointLight_intensity * diffuseFactor /attenuationInv;
}

vec4 calcDirectionalLight(vec3 position, vec3 normal)
{
    vec3 to_light_dir =normalize(directionalLight_direction);
    float diffuseFactor = max(dot(normal, to_light_dir), 0.0);
    return vec4(directionalLight_colour, 1.0) * directionalLight_intensity * diffuseFactor;
}

void main()
{
    // Use uniform matrices if provided, otherwise fall back to built-in matrices
    vec4 mvPos;
    if (modelViewMatrix[0][0] != 0.0||projectionMatrix[0][0] != 0.0)
    {
        mvPos = modelViewMatrix *gl_Vertex;
        gl_Position = projectionMatrix * mvPos;
    }
    else
    {
        mvPos = gl_ModelViewMatrix*gl_Vertex;
        gl_Position = gl_ModelViewProjectionMatrix*gl_Vertex;
    }
    vBC = (length(barycentric) <0.001) ?vec3(1.0, 1.0, 1.0) :barycentric;
    
    // Calculate lighting intensity for wireframe shading
    vec3 mvNormal;
    if (modelViewMatrix[0][0] !=0.0)
        mvNormal = normalize((modelViewMatrix *vec4(gl_Normal,0.0)).xyz);
    else
        mvNormal =normalize(gl_NormalMatrix * gl_Normal);
    
    vec4 pointLight =calcPointLight(mvPos.xyz, mvNormal);
    vec4 dirLight= calcDirectionalLight(mvPos.xyz, mvNormal);
    lightIntensity =(pointLight.r + pointLight.g + pointLight.b) / 3.0 + (dirLight.r + dirLight.g + dirLight.b) / 3.0;
    lightIntensity =max(lightIntensity, 0.0);
}

