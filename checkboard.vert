// GLSL 120 Compatible
#version 120

// These will go to the fragment shader
varying vec2 outTexCoord;
varying vec3 mvVertexNormal;
varying vec3 mvVertexPos;
varying float lightIntensity;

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

vec4 calcPointLight(vec3 position,vec3 normal)
{
    vec3 light_direction = pointLight_position-position;
    vec3 to_light_dir =normalize(light_direction);
    float diffuseFactor = max(dot(normal, to_light_dir), 0.0);
    
    float distance = length(light_direction);
    float attenuationInv =pointLight_att_constant +pointLight_att_linear *distance +pointLight_att_exponent *distance * distance;
    
    return vec4(pointLight_colour, 1.0) *pointLight_intensity * diffuseFactor / attenuationInv;
}

vec4 calcDirectionalLight(vec3 position, vec3 normal)
{
    vec3 to_light_dir = normalize(directionalLight_direction);
    float diffuseFactor = max(dot(normal, to_light_dir), 0.0);
    return vec4(directionalLight_colour, 1.0) *directionalLight_intensity*diffuseFactor;
}

void main()
{
   // Compute model-view position using built-in matrices
   vec4 mvPos =gl_ModelViewMatrix*gl_Vertex;
   gl_Position = gl_ModelViewProjectionMatrix *gl_Vertex;

   // Pass texture coordinates to fragment shader
   outTexCoord = gl_MultiTexCoord0.xy;

   // Transform normal using built-in normal matrix
   mvVertexNormal =normalize(gl_NormalMatrix*gl_Normal);

   // Pass transformed vertex position
   mvVertexPos =mvPos.xyz;
   
   // Calculate lighting intensity for checkerboard pattern
   vec4 pointLight = calcPointLight(mvVertexPos,mvVertexNormal);
   vec4 dirLight =calcDirectionalLight(mvVertexPos, mvVertexNormal);
   lightIntensity=(pointLight.r + pointLight.g + pointLight.b) / 3.0 + (dirLight.r + dirLight.g + dirLight.b) / 3.0;
   lightIntensity =max(lightIntensity, 0.0);
}

