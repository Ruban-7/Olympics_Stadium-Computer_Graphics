// GLSL 120 Compatible
#version 120

varying vec2 outTexCoord;
varying vec3 mvVertexNormal;
varying vec3 mvVertexPos;

uniform mat4 modelViewMatrix;
uniform mat4 projectionMatrix;

void main()
{
    // Use uniform matrices if provided, otherwise use built-in matrices
    vec4 mvPos;
    if (modelViewMatrix[0][0] != 0.0|| projectionMatrix[0][0] != 0.0)
    {
        mvPos = modelViewMatrix * gl_Vertex;
        gl_Position = projectionMatrix * mvPos;
    }
    else
    {
        mvPos = gl_ModelViewMatrix*gl_Vertex;
        gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
    }
    
    outTexCoord = gl_MultiTexCoord0.xy;
    
    // Transform normal - use uniform matrix if available, otherwise built-in
    if (modelViewMatrix[0][0] !=0.0)
        mvVertexNormal = normalize((modelViewMatrix* vec4(gl_Normal, 0.0)).xyz);
    else
        mvVertexNormal =normalize(gl_NormalMatrix * gl_Normal);
    
    mvVertexPos =mvPos.xyz;
}

