#version 120

varying vec2 outTexCoord;
varying vec3 mvVertexNormal;
varying vec3 mvVertexPos;

// Separate uniforms for better compatibility
uniform vec3 material_colour;
uniform int material_useColour;
uniform float material_reflectance;
uniform vec3 ambientLight;
uniform float specularPower;

// Directional light uniforms
uniform vec3 directionalLight_colour;
uniform vec3 directionalLight_direction;
uniform float directionalLight_intensity;

vec4 calcLightColour(vec3 light_colour, float light_intensity, vec3 position, vec3 to_light_dir, vec3 normal)
{
    vec4 specColour = vec4(0.0);
    
    vec3 camera_direction = normalize(-position);
    vec3 from_light_dir =-to_light_dir;
    vec3 reflected_light =normalize(reflect(from_light_dir, normal));
    
    float specularFactor=max(dot(camera_direction, reflected_light), 0.0);
    specularFactor =pow(specularFactor, specularPower);
    specColour = light_intensity*specularFactor *material_reflectance* vec4(light_colour, 1.0);
    return specColour;
}

vec4 calcDirectionalLight(vec3 position,vec3 normal)
{
    return calcLightColour(directionalLight_colour,directionalLight_intensity, position, normalize(directionalLight_direction), normal);
}

void main()
{
    vec4 baseColour =vec4(material_colour, 1.0);
    
    float coolDiffuse = 0.2;
    float warmDiffuse =0.2;
    vec4 warmColor =vec4(0.9, 0.5, 0.1, 1);
    vec4 coolColor= vec4(0.0, 0.3, 0.9, 1);
    
    vec3 to_light_dir =normalize(directionalLight_direction);
    
    // Add base colour into diffuse warm/cool colors
    coolColor = min(coolColor +coolDiffuse* baseColour, 1.0);
    warmColor = min(warmColor+warmDiffuse *baseColour, 1.0);
    
    // Interpolate between cool and warm
    float intensity =dot(to_light_dir, mvVertexNormal);
    vec4 color = mix(coolColor, warmColor, intensity);
    
    // Final lighting
    vec4 totalLight = vec4(ambientLight,1.0);
    totalLight += calcDirectionalLight(mvVertexPos, mvVertexNormal);
    
    gl_FragColor = color * totalLight;
}

