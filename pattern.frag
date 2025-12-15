uniform float fragmentTime;		
uniform int patternType;  

uniform float uKa,uKd,uKs;		
uniform vec3  uSpecularColor;		
uniform float   uShininess;		

in  vec2  vST;			
in  vec3  vN;			
in  vec3  vL;			
in  vec3  vE;			

const float PI = 3.141592654;

// Animated upward-moving stripes pattern
bool inWavePattern() 
{
	float numStripePairs = 8.0;
	float scrollSpeed = 0.4;
	float animatedPosition =vST.t + fragmentTime * scrollSpeed;
	float stripePhase= mod(animatedPosition *numStripePairs, 1.0);
	float stripeWidth =0.5;  
	return stripePhase < stripeWidth;
}

// Animated checkerboard pattern
bool inCheckerboardPattern() 
{
	float tileSize = 0.12;
	float animOffset = fragmentTime * 0.2;
	vec2 tileCoord = vec2(floor((vST.s + animOffset) /tileSize),floor((vST.t + animOffset * 0.8) /tileSize));
	
	// Checkerboard pattern (alternating tiles)
	float checker = mod(tileCoord.x +tileCoord.y, 2.0);
	
	// Add pulsing effect
	float pulse = 0.5 + 0.5 * sin(fragmentTime * PI);
	return checker > 0.5 + pulse * 0.3;
}

// Animated radial burst pattern
bool inRadialBurstPattern() 
{
	vec2 center = vec2(0.5, 0.35);
	float dist =distance(vST, center);
	float angle =atan(vST.t - center.y,vST.s -center.x);
	float numRays= 12.0;
	float rayWidth =0.15;
	float rotationSpeed =fragmentTime * 0.5;
	float rotatedAngle = angle + rotationSpeed * PI;
	rotatedAngle = mod(rotatedAngle + 2.0 *PI, 2.0 * PI);
	float raySegment=mod(rotatedAngle/(2.0 * PI / numRays), 1.0);
	bool inRay = raySegment < 0.5;
	float distPulse = sin(dist*8.0 -fragmentTime *PI *2.0) *0.5 +0.5;
	
	return inRay && distPulse > 0.6 && dist < 0.4;
}

void
main()
{
	vec3 Normal = normalize(vN);
	vec3 Light= normalize(vL);
	vec3 Eye=normalize(vE);
	vec3 myColor;
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	vec3 blackColor =vec3(0.0,0.0,0.0);
	vec3 goldColor=vec3(0.85,0.65,0.13);
	bool inPattern =false;
	if (vST.t <0.7) {
		if (patternType== 0) 
		{
			inPattern=inWavePattern();
		} 
		else if (patternType ==1) 
		{
			inPattern = inCheckerboardPattern();
		} 
		else if (patternType == 2) 
		{
			inPattern = inRadialBurstPattern();
		}
	}
	
	if (inPattern) 
	{
		myColor = goldColor;
		ambient =uKa*myColor;
		float d =max(dot(Normal,Light),0. );      
		diffuse =uKd*d *myColor;	
	} 
	else if(vST.t >= 0.0 && vST.t < 0.1 )
	{	
		myColor =goldColor;  
		ambient =uKa*myColor;
		float d= max(dot(Normal,Light), 0. );      
		diffuse =uKd*d* myColor;	
	}
	else if( vST.t>= 0.1&& vST.t <0.2 )
	{
		myColor =blackColor; 
		ambient = uKa *myColor;
		float d =max( dot(Normal,Light), 0.);       
		diffuse= uKd*d * myColor;	
	}
	else if(vST.t >= 0.2 && vST.t< 0.3)
	{
		myColor = goldColor;
		ambient = uKa *myColor;
		float d = max(dot(Normal,Light),0. );       
		diffuse = uKd *d * myColor;	
	}
	else if( vST.t >= 0.3  && vST.t < 0.4 )
	{
		myColor = blackColor; 
		ambient = uKa*myColor;
		float d = max( dot(Normal,Light), 0. );      
		diffuse = uKd * d * myColor;	
	}
	else if( vST.t >= 0.4 && vST.t < 0.5)
	{
		myColor =goldColor;  
		ambient = uKa*myColor;
		float d = max( dot(Normal,Light), 0. );      
		diffuse = uKd*d *myColor;	
	}
	else if( vST.t >= 0.5 &&  vST.t < 0.6 )
	{
		myColor = blackColor;  
		ambient= uKa * myColor;
		float d= max( dot(Normal,Light), 0. );       
		diffuse =uKd * d * myColor;	
	}
	else if( vST.t >= 0.6 && vST.t < 0.7 )
	{
		myColor = goldColor;  
		ambient =uKa*myColor;
		float d = max( dot(Normal,Light), 0. );     
		diffuse =uKd*d*myColor;	
	}

	// color the balloon basket brown 
	else  // if( vST.t >= 0.7 &&  vST.t < 1. )
	{
		myColor =vec3(0.396, 0.263, 0.129);  
		ambient = uKa * myColor;

		float d =max( dot(Normal,Light), 0. );      
		diffuse = uKd*d * myColor;	
	}

	float s = 0.;
		if( dot(Normal,Light) > 0. )	         
		{
			vec3 ref = normalize(reflect( -Light, Normal ));
			s =pow( max( dot(Eye,ref),0. ), uShininess );
		}
		specular = uKs*s * uSpecularColor;
	
	gl_FragColor = vec4(ambient + diffuse + specular, 1. );
	
}

