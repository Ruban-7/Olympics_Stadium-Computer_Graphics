uniform float vertexTime;		
out	vec2 vST;		
out vec3 vN;		
out vec3 vL;		
out vec3  vE;		

vec3 LightPosition = vec3(0., 1., 2.5);	
const float PI =3.141592654;
const float bottomOfBalloon =0.0;
const float topOfBalloon =8.0;

float amplitude = 0.1;  
float amplitudeBalloon =0.3; 

void main( ) 
{ 
	int signX = 1;   
	int signY = 1;	
	float distortX, distortY; 
	float radius;  
	float phase;  

	vST = gl_MultiTexCoord0.st;
	vec3 vert =gl_Vertex.xyz;
	vec4 ECposition=gl_ModelViewMatrix * vec4( vert, 1. );
	vN = normalize(gl_NormalMatrix * gl_Normal );	
	vL = LightPosition - ECposition.xyz;						
	vE = vec3( 0., 0., 0. )-ECposition.xyz;	
	
	// get the sign of the vertex coordinates
	if (vert.x < 0.)
		signX = -1;
	if (vert.z < 0.)
		signY = -1;
	radius = sqrt(vert.x*vert.x + vert.z*vert.z);
	if (radius > 0.001)
		phase = acos(vert.x/radius);
	else
		phase = 0;

	// amounts to distort the x and z coordinates by
	distortX = sin(PI*vertexTime);
	distortY = sin(PI*vertexTime*1.1);

	if (vert.y > bottomOfBalloon && vert.y < topOfBalloon)
	{  
		amplitude =amplitudeBalloon;
	}
	vert.x =vert.x + signX*amplitude*distortX*distortX;
	vert.z= vert.z + signY*amplitude*distortY*distortY;
	vert.y =vert.y + amplitude*cos(phase + PI*vertexTime)*sin(PI*vertexTime*0.8)*sin(PI*vertexTime*0.8);
	
	gl_Position = gl_ModelViewProjectionMatrix *vec4( vert, 1. );
}

