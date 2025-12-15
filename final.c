#ifdef USEGLEW
#include <GL/glew.h>
#endif
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MINIAUDIO_IMPLEMENTATION
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstringop-overflow"
#include "miniaudio.h"
#pragma GCC diagnostic pop

float cameraX = 0.0f;
float cameraY =0.0f;
float cameraZ = 50.0f;
float rotationX= 10.5f;  
float rotationY = 0.5f;   
float fpCameraX = -4.0f;   
float fpCameraY =3.8f;    
float fpCameraZ = 36.9f;   
float fpLookAtX=-3.9f;   
float fpLookAtY =3.9f;   
float fpLookAtZ= 35.9f;  
float fpUpX= 0.0f;       
float fpUpY = 1.0f;       
float fpUpZ = 0.0f;       
float fpYaw = -187.5f;       
float fpPitch = 6.0f;     
int lastMouseX = 400;     
int lastMouseY =300;     
int mouseLookActive= 0;  
float fpMoveSpeed= 0.5f;     
float fpMouseSensitivity =0.3f;  
float fpRotationSpeed=5.0f;     
float zoomScale = 0.51f;  
int obj = 0;  
const float PI =3.14159265359f;

// Shader variables for dumbbell
int dumbbellShaderMode = 0;
int dumbbellShaders[7] = {0, 0, 0, 0, 0, 0, 0};  
const char* dumbbellShaderNames[] = 
{
    "Fixed Pipeline",
    "Wireframe",
    "Cel Shading",
    "Gooch Shading",
    "Gouraud Shading",
    "Hatching",
    "Checkerboard"
};

// Shader variables for balloon
int balloonShaderMode = 1; 
int balloonPatternType = 0;  
int balloonShaderProgram = 0;
float balloonVertexTime = 0.0f;  
float balloonFragmentTime = 0.0f;  
int balloonAnimateVertices = 1;  
int balloonAnimateFragments =1;  

// Orbital light variables
int orbitalLight= 1;       
int orbitalDistance = 70;   
float orbitalZh = 0.0f;         
float orbitalYlight=20.0f;  
int orbitalMove = 1;      
float orbitalSpeed= 15.0f;
int stadiumAnimationPaused =0;  
int ticketBoothRoofColor =0;    
float skyscraperTextureRepeat = 1.0f;  
float treeTrunkHeight=4.0f;         
float treeLeafScale = 1.0f;               
int currentEffectiveDistance = 70;  
int orbitalAmbient = 15;     
int orbitalDiffuse = 50;    
int orbitalSpecular = 40;    
int orbitalShininess = 6;  
float shiny = 64.0f;  
int orbitalSmooth = 1;     

// Drone show variables
int droneShowActive = 0;  
#define MAX_CONTOURS 1200
#define MAX_POINTS_PER_CONTOUR 500

typedef struct {
    float points[MAX_POINTS_PER_CONTOUR][2];
    int pointCount;
} Contour;

Contour professorContours[MAX_CONTOURS];
int professorContourCount = 0;
int professorDataLoaded = 0;

// Fireworks system 
#define MAX_FIREWORKS 20
#define MAX_PARTICLES_PER_FIREWORK 600  
#define FIREWORK_LIFETIME 4.0f
#define FIREWORK_LAUNCH_HEIGHT 0.0f
#define FIREWORK_EXPLOSION_HEIGHT 18.0f  
#define FIREWORK_PARTICLE_COUNT 500  
#define FIREWORK_SPEED 16.0f  

// Firework structures
typedef struct 
{
    float x,y, z;          
    float vx, vy,vz;       
    float life;              
    float maxLife;           
    float size;             
    float r,g, b;           
    float alpha;             
    int active;              
    float trailLength;      
} FireworkParticle;

// Simplified firework structure
typedef struct
 {
    float x, y,z;           
    float launchTime;        
    float explosionTime;     
    int numParticles;       
    FireworkParticle particles[MAX_PARTICLES_PER_FIREWORK];
    int active;              
    int exploded;           
    float launchVelocity;
    float explodeX, explodeY, explodeZ; 
    float explodeR, explodeG, explodeB; 
} Firework;

Firework fireworks[MAX_FIREWORKS];
int fireworksActive = 0;
float lastFireworkTime =0.0f;
float fireworkInterval= 3.0f;  
int fireworksEnabled = 0;  
int fireworkCount= 0;

// Firework parameters
float fireworkExplodeTime = 3.0f;  
// Sound flags for each firework 
int fireworkRiseSoundPlayed[MAX_FIREWORKS];
// Miniaudio 
static ma_engine soundEngine;
static int soundEngineInitialized = 0;

// Fountain water animation system
typedef struct
 {
    float x, y, z;
} SVertex;

typedef struct 
{
    float time;
    SVertex constantSpeed;
    float accFactor;
} CDrop;

// Fountain parameters
#define FOUNTAIN_STEPS 4
#define FOUNTAIN_RAYS_PER_STEP 8
#define FOUNTAIN_DROPS_PER_RAY 80
#define FOUNTAIN_DROPS_COMPLETE (FOUNTAIN_STEPS *FOUNTAIN_RAYS_PER_STEP*FOUNTAIN_DROPS_PER_RAY)
const float FOUNTAIN_ANGLE_DEEPEST_STEP = 80.0f;
const float FOUNTAIN_ACC_FACTOR = 0.011f;
const float FOUNTAIN_RANDOM_FACTOR =2.0f;

// Global fountain arrays 
CDrop fountainDrops1[FOUNTAIN_DROPS_COMPLETE];
SVertex fountainVertices1[FOUNTAIN_DROPS_COMPLETE];
CDrop fountainDrops2[FOUNTAIN_DROPS_COMPLETE];
SVertex fountainVertices2[FOUNTAIN_DROPS_COMPLETE];

// Texture variables
unsigned int texture[19];    
int mode = 0;
float stadiumTextureOffset = 0.0f;

// Helicopter variables
float helicopterVerticalY = 0.0f;
float helicopterRotationY = 0.0f;
float helicopterInclinationFlight = 0.0f;
float helicopterRotorAngle = 0.0f;
float helicopterCircularAngle = 0.0f; 
float helicopterOrbitRadius = 25.0f;   
float helicopterOrbitSpeed = 0.5f;     

// Load texture from BMP file
static unsigned int LoadTexBMP(const char* file)
{
   
   FILE* f =fopen(file,"rb");
   if (!f) return 0;
   
   unsigned short magic;
   if (fread(&magic,2, 1, f)!= 1) 
   {
      fclose(f);
      return 0;
   }
   if (magic != 0x4D42) 
   {
      fclose(f);
      return 0;
   }
   
   unsigned int dx,dy,off,k; 
   unsigned short nbp, bpp;     
   if (fseek(f, 8,SEEK_CUR)||fread(&off,4, 1, f) != 1 ||fseek(f, 4,SEEK_CUR)|| fread(&dx, 4, 1,f) != 1|| fread(&dy,4, 1, f)!= 1||fread(&nbp,2, 1,f)!= 1 ||fread(&bpp,2,1, f) !=1 ||fread(&k, 4,1, f)!= 1)
   {
      fclose(f);
      return 0;
   }
  
   if (dx <1||dy< 1||nbp!=1||bpp!=24||k!= 0)
   {
      fclose(f);
      return 0;
   }

   unsigned int size =3 *dx*dy;
   unsigned char* image =(unsigned char*) malloc(size);
   if (!image) 
   {
      fclose(f);
      return 0;
   }
   
   if (fseek(f,off,SEEK_SET)||fread(image,size, 1,f)!= 1) 
   {
      free(image);
      fclose(f);
      return 0;
   }
   fclose(f);
   
   for (k =0;k<size;k+= 3)
   {
      unsigned char temp =image[k];
      image[k]=image[k+2];
      image[k+2]=temp;
   }
   
   unsigned int texture;
   glGenTextures(1,&texture);
   glBindTexture(GL_TEXTURE_2D,texture);
   glTexImage2D(GL_TEXTURE_2D, 0,GL_RGB, dx,dy, 0,GL_RGB,GL_UNSIGNED_BYTE,image);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER,GL_LINEAR);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,GL_LINEAR);
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S, GL_REPEAT);
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T, GL_REPEAT);
   free(image);
   return texture;
}

// Reset function for orbital light
void resetOrbitalLight(void)
{
    orbitalDistance = 70;   
    orbitalYlight =20.0f;   
    orbitalZh = 0.0f;           
    orbitalMove = 1;         
    orbitalAmbient=15;     
    orbitalDiffuse = 50;     
    orbitalSpecular = 40;    
    orbitalShininess =6;    
    shiny =64.0f;   
    orbitalSmooth= 1;       
} 

typedef enum 
{
    VIEW_ORTHOGONAL = 0,
    VIEW_PERSPECTIVE=1,
    VIEW_FIRST_PERSON =2
} ViewMode;

ViewMode currentViewMode= VIEW_ORTHOGONAL;

void reshape(int width, int height);
void perspective(float fovy, float aspect, float zNear, float zFar);
void lookAt(float eyeX, float eyeY, float eyeZ, float centerX, float centerY, float centerZ,float upX, float upY, float upZ);
void updateFirstPersonLookAt(void);
void drawRealisticTree3D(void);
void drawTreeSegment(float x,float y, float z, float radius,float length,float angle);
void drawLeaves(float scale);
void drawScoreboard(float x, float y, float z);
void drawBasketballCourt(float centerX, float centerZ);
void drawDrone(float x,float y, float z, float r,float g,float b);
void drawGoBuffs(float centerX,float centerY,float centerZ);
void drawAmericanFlag(float centerX, float centerY,float centerZ);
void drawBisonCU(float centerX, float centerY, float centerZ);
void drawColoradoFlag(float centerX, float centerY, float centerZ);
void drawUniversityLogoWithText(float centerX,float centerY,float centerZ);
void drawProfessorContours(float centerX,float centerY,float centerZ);
int loadProfessorContours(const char* filename);
void drawDroneShow(float centerX,float centerY, float centerZ);
void drawDumbbell(float x,float y, float z);
void drawSilverFloor(float x, float y,float z, float width,float depth);
void drawPullUpBar(float x, float y, float z);
void drawCylinder(float radius, float height, int segments);
void drawBalloon(float x, float y, float z);
void drawRectBar(float width,float height, float depth);
void drawTorus(float innerRadius,float outerRadius, int sides, int rings);
void drawCar(void);
void drawChair(void);
void drawTable(void);
void drawHelicopter(void);
void drawFountain(float centerX,float centerY, float centerZ,int fountainInstance);
void initFountain(CDrop* dropArray,SVertex* vertexArray);
void updateFountainDrops(CDrop* dropArray, SVertex* vertexArray,float waterHeight);
void drawFountainDrops(SVertex* vertices);

const int RING_SEGMENTS=32;
const int TORUS_SEGMENTS=16;
const int STADIUM_SEGMENTS = 64;

void perspective(float fovy, float aspect,float zNear, float zFar) 
{
    float fH = tan(fovy/360.0f*PI)*zNear;
    float fW= fH *aspect;
    glFrustum(-fW,fW,-fH, fH, zNear,zFar);
}

void lookAt(float eyeX, float eyeY, float eyeZ,float centerX,float centerY, float centerZ,float upX,float upY, float upZ) {
    float forwardX = centerX - eyeX;
    float forwardY =centerY- eyeY;
    float forwardZ= centerZ -eyeZ;
    float length = sqrt(forwardX *forwardX + forwardY * forwardY+ forwardZ * forwardZ);
    forwardX /= length;
    forwardY /= length;
    forwardZ /=length;
    float rightX = forwardY *upZ - forwardZ * upY;
    float rightY =forwardZ * upX - forwardX * upZ;
    float rightZ= forwardX * upY - forwardY * upX;
    length = sqrt(rightX * rightX +rightY * rightY+ rightZ * rightZ);
    rightX /= length;
    rightY/= length;
    rightZ /= length;
    float actualUpX=rightY *forwardZ -rightZ *forwardY;
    float actualUpY= rightZ *forwardX-rightX* forwardZ;
    float actualUpZ = rightX* forwardY-rightY * forwardX;
    float matrix[16] = 
    {
        rightX,actualUpX,-forwardX,0,
        rightY,actualUpY,-forwardY,0,
        rightZ,actualUpZ,-forwardZ, 0,
        0, 0, 0, 1
    };
    glMultMatrixf(matrix);
    glTranslatef(-eyeX, -eyeY, -eyeZ);
}

void updateFirstPersonLookAt(void) {
    
    float yawRad = fpYaw*PI/180.0f;
    float pitchRad = fpPitch * PI / 180.0f;

    fpLookAtX = fpCameraX+cos(pitchRad)*sin(yawRad);
    fpLookAtY=fpCameraY + sin(pitchRad);
    fpLookAtZ=fpCameraZ+cos(pitchRad) * cos(yawRad);
}

// Sound functions for fireworks 
int initFireworkSound(void) {
    if (soundEngineInitialized) {
        return 1;  
    }
    
    ma_result result = ma_engine_init(NULL, &soundEngine);
    if (result != MA_SUCCESS) {
        printf("Warning: Failed to initialize miniaudio sound engine. Error: %d\n", result);
        return 0;
    }
    
    soundEngineInitialized = 1;
    return 1;
}

void playRiseSound(void) {
    if (!soundEngineInitialized) {
        if (!initFireworkSound()) {
            return;  
        }
    }
    ma_engine_play_sound(&soundEngine, "rise.wav", NULL);
}

void playExplosionSound(void) {
    if (!soundEngineInitialized) {
        if (!initFireworkSound()) {
            return;  
        }
    }
    ma_engine_play_sound(&soundEngine, "explosion.wav", NULL);
}

void cleanupFireworkSound(void) {
    if (soundEngineInitialized) {
        ma_engine_uninit(&soundEngine);
        soundEngineInitialized = 0;
    }
}

void initFireworks() {
    srand((unsigned int)time(NULL));
    
    // Initialize sound engine
    initFireworkSound();
    
    for (int i = 0; i < MAX_FIREWORKS; i++) {
        fireworks[i].active = 0;
        fireworks[i].exploded = 0;
        fireworks[i].numParticles = 0;
        fireworks[i].explodeX = 0.0f;
        fireworks[i].explodeY = 0.0f;
        fireworks[i].explodeZ = 0.0f;
        fireworks[i].explodeR = 1.0f;
        fireworks[i].explodeG = 1.0f;
        fireworks[i].explodeB = 1.0f;
        fireworkRiseSoundPlayed[i] = 0;
    }
}

// Create firework particles with twinkling effect
void createFireworkParticles(int fireworkIndex, float explosionX, float explosionY, float explosionZ)
 {
    Firework* fw = &fireworks[fireworkIndex];
    // Store explosion position and calculate average color
    fw->explodeX= explosionX;
    fw->explodeY = explosionY;
    fw->explodeZ =explosionZ;
    
    // Fixed particle count: 500+ particles
    fw->numParticles = FIREWORK_PARTICLE_COUNT + (rand() % 100);  
    if (fw->numParticles>MAX_PARTICLES_PER_FIREWORK) {
        fw->numParticles = MAX_PARTICLES_PER_FIREWORK;
    }
    
    float avgR = 0.0f, avgG = 0.0f, avgB = 0.0f;
    
    for (int i = 0; i < fw->numParticles; i++) {
        FireworkParticle* p = &fw->particles[i];
        
        // Initialize position at explosion point with small random offset 
        float radius = 0.1f;
        float sx =((float)(rand() % 200)- 100.0f)/100.0f;
        float sy = ((float)(rand() % 200) - 100.0f) / 100.0f;
        float sz = ((float)(rand() % 200)- 100.0f) / 100.0f;
        float len = sqrt(sx*sx + sy*sy + sz*sz);
        if (len > 0.001f) {
            sx = sx/len * radius;
            sy =sy / len * radius;
            sz = sz /len *radius;
        }
        p->x = explosionX+ sx;
        p->y = explosionY + sy;
        p->z =explosionZ + sz;
        float speed, angle, elevation;
        speed = FIREWORK_SPEED - 1.0f + ((float)(rand() % 20) / 10.0f);  
        angle =(2.0f * PI * i) / fw->numParticles + ((float)(rand() % 200) / 100.0f);
        elevation = ((float)(rand()% 360) / 360.0f)* PI;
        p->vx = sin(elevation) * cos(angle) * speed;
        p->vy =cos(elevation) * speed;
        p->vz = sin(elevation) * sin(angle)* speed;
        p->vx +=((float)(rand() % 200) - 100.0f) / 10.0f;  
        p->vy += ((float)(rand() % 200) - 100.0f)/ 10.0f;
        p->vz += ((float)(rand() % 200)- 100.0f) /10.0f;
        p->life = 2.0f + ((float)(rand() % 200) / 100.0f);  
        p->maxLife = p->life;
        p->size = 0.05f + ((float)(rand() % 100) / 1000.0f);  
        p->trailLength = 0.0f;
        
        // Twinkling colors - bright, varied colors for twinkling effect
        p->r = 0.7f +((float)(rand() % 76) / 255.0f);  
        p->g = 0.7f+ ((float)(rand() % 76)/ 255.0f);
        p->b = 0.7f +((float)(rand() % 76) /255.0f);
        
        avgR+= p->r;
        avgG +=p->g;
        avgB +=p->b;
        
        p->alpha =1.0f;
        p->active = 1;
    }
    
    // Store average explosion color 
    if (fw->numParticles > 0) {
        fw->explodeR = avgR / fw->numParticles;
        fw->explodeG = avgG / fw->numParticles;
        fw->explodeB = avgB / fw->numParticles;
    }
}

// Launch firework
void launchFirework(float x, float y, float z) {
    
    for (int i = 0; i < MAX_FIREWORKS; i++) {
        if (!fireworks[i].active) {
            float currentTime =glutGet(GLUT_ELAPSED_TIME)/1000.0f;
            
            fireworks[i].x = x;
            fireworks[i].y = y;
            fireworks[i].z = z;
            fireworks[i].launchTime = currentTime;
            fireworks[i].explosionTime =currentTime + fireworkExplodeTime +((float)(rand() % 50) / 100.0f);
            fireworks[i].active = 1;
            fireworks[i].exploded = 0;
            fireworks[i].launchVelocity =12.0f +((float)(rand() % 40) / 10.0f);  
            fireworks[i].numParticles = 0;
            fireworkRiseSoundPlayed[i] = 0;  
            
            // Initialize launch particle
            fireworks[i].particles[0].x = x;
            fireworks[i].particles[0].y = y;
            fireworks[i].particles[0].z = z;
            fireworks[i].particles[0].vx = 0.0f;
            fireworks[i].particles[0].vy = fireworks[i].launchVelocity;
            fireworks[i].particles[0].vz = 0.0f;
            fireworks[i].particles[0].life = fireworks[i].explosionTime - currentTime;
            fireworks[i].particles[0].maxLife = fireworks[i].particles[0].life;
            fireworks[i].particles[0].size = 0.1f;
            fireworks[i].particles[0].r = 1.0f;  
            fireworks[i].particles[0].g = 1.0f;
            fireworks[i].particles[0].b = 1.0f;
            fireworks[i].particles[0].alpha = 1.0f;
            fireworks[i].particles[0].active = 1;
            fireworks[i].particles[0].trailLength = 0.0f;
            fireworks[i].numParticles = 1;
            playRiseSound();
            fireworkRiseSoundPlayed[i] = 1;
            
            fireworkCount++;
            break;
        }
    }
}

void drawLightSphere(float x,float y,float z,float radius) {
    GLboolean colorMaterialEnabled = glIsEnabled(GL_COLOR_MATERIAL);
    glColor3f(1.0f, 1.0f, 1.0f);
    
    if (colorMaterialEnabled) {
        glDisable(GL_COLOR_MATERIAL);  
    }
    
    float whiteMaterial[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float blackEmission[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, whiteMaterial);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, blackEmission);
    
    glPushMatrix();
    glTranslatef(x,y,z);
    glScalef(radius,radius,radius);
    for (int ph = -90; ph < 90; ph += 10) {
        glBegin(GL_QUAD_STRIP);
        for (int th = 0; th <= 360; th += 20) {
            float x1 = cos(th*PI/180.0f) * cos(ph * PI / 180.0f);
            float y1 =sin(ph *PI/180.0f);
            float z1 = sin(th * PI/ 180.0f)*cos(ph*PI/180.0f);
            float x2 = cos(th * PI/180.0f) * cos((ph + 10) * PI / 180.0f);
            float y2= sin((ph+10) * PI/180.0f);
            float z2 =sin(th*PI / 180.0f) * cos((ph + 10) * PI/ 180.0f);
            
            glNormal3f(x1,y1, z1);
            glVertex3f(x1,y1,z1);
            glNormal3f(x2, y2,z2);
            glVertex3f(x2,y2, z2);
        }
        glEnd();
    }
    glPopMatrix();
    glColor3f(1.0f, 1.0f, 1.0f); 
    if (colorMaterialEnabled) 
    {
        glEnable(GL_COLOR_MATERIAL);
        glColor3f(1.0f, 1.0f, 1.0f);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, whiteMaterial);
    }
}

void drawAxes(float length)
 {
    GLboolean colorMaterialEnabled =glIsEnabled(GL_COLOR_MATERIAL);
    
    glDisable(GL_LIGHTING);
    if (colorMaterialEnabled) 
    {
        glDisable(GL_COLOR_MATERIAL);  
    }
    
    glLineWidth(2.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    float whiteMaterial[] ={1.0f, 1.0f, 1.0f, 1.0f};
    float blackEmission[] ={0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, whiteMaterial);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, blackEmission);
    
    glBegin(GL_LINES);

    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(length, 0.0f, 0.0f);
    
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, length, 0.0f);
    
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, length);
    
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos3f(length + 1.0f, 0.0f, 0.0f);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'X');
    glRasterPos3f(0.0f, length + 1.0f, 0.0f);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'Y');
    glRasterPos3f(0.0f, 0.0f, length + 1.0f);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, 'Z');
    glLineWidth(1.0f);
    
    glColor3f(1.0f, 1.0f, 1.0f);  
    if (colorMaterialEnabled) {
        glEnable(GL_COLOR_MATERIAL);
    
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    glEnable(GL_LIGHTING);
}

void drawSoccerGoalPost(float x, float z, float height, float width) {
    glPushMatrix();
    
    // Set material properties for lighting
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[]= {0.0f, 0.0f, 0.0f, 1.0f};
    float goalWhite[] ={1.0f, 1.0f, 1.0f, 1.0f};
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, goalWhite);
    
    // Left post (vertical)
    glBegin(GL_QUADS);
    // Front face
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(x-0.05f, 0.0f, z - width/2.0f);
    glVertex3f(x+0.05f,0.0f, z - width/2.0f);
    glVertex3f(x+0.05f, height, z - width/2.0f);
    glVertex3f(x-0.05f, height, z - width/2.0f);
    // Back face
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(x-0.05f, 0.0f, z - width/2.0f);
    glVertex3f(x-0.05f,height, z - width/2.0f);
    glVertex3f(x+0.05f, height, z - width/2.0f);
    glVertex3f(x+0.05f,0.0f, z - width/2.0f);
    // Left face
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(x-0.05f, 0.0f, z - width/2.0f);
    glVertex3f(x-0.05f, 0.0f, z - width/2.0f);
    glVertex3f(x-0.05f, height, z - width/2.0f);
    glVertex3f(x-0.05f, height, z - width/2.0f);
    // Right face
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(x+0.05f, 0.0f, z - width/2.0f);
    glVertex3f(x+0.05f,height, z - width/2.0f);
    glVertex3f(x+0.05f, height, z - width/2.0f);
    glVertex3f(x+0.05f,0.0f, z - width/2.0f);
    glEnd();
    
    // Right post (vertical)
    glBegin(GL_QUADS);
    // Front face
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(x-0.05f, 0.0f, z + width/2.0f);
    glVertex3f(x+0.05f,0.0f, z + width/2.0f);
    glVertex3f(x+0.05f, height, z + width/2.0f);
    glVertex3f(x-0.05f,height, z + width/2.0f);
    // Back face
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(x-0.05f, 0.0f, z + width/2.0f);
    glVertex3f(x-0.05f,height, z + width/2.0f);
    glVertex3f(x+0.05f, height, z + width/2.0f);
    glVertex3f(x+0.05f,0.0f, z + width/2.0f);
    // Left face
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(x-0.05f, 0.0f, z + width/2.0f);
    glVertex3f(x-0.05f,height, z + width/2.0f);
    glVertex3f(x-0.05f, height, z + width/2.0f);
    glVertex3f(x-0.05f,0.0f, z + width/2.0f);
    // Right face
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(x+0.05f, 0.0f, z+ width/2.0f);
    glVertex3f(x+0.05f,height, z + width/2.0f);
    glVertex3f(x+0.05f, height, z + width/2.0f);
    glVertex3f(x+0.05f,0.0f, z + width/2.0f);
    glEnd();
    
    // Crossbar 
    glBegin(GL_QUADS);
    // Front face
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(x-0.05f,height, z -width/2.0f);
    glVertex3f(x+0.05f,height, z- width/2.0f);
    glVertex3f(x+0.05f, height, z + width/2.0f);
    glVertex3f(x-0.05f,height, z + width/2.0f);
    // Back face
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(x-0.05f,height, z - width/2.0f);
    glVertex3f(x-0.05f,height,z+width/2.0f);
    glVertex3f(x+0.05f, height, z+ width/2.0f);
    glVertex3f(x+0.05f,height, z - width/2.0f);
    // Top face
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(x-0.05f, height, z-width/2.0f);
    glVertex3f(x+0.05f,height, z-width/2.0f);
    glVertex3f(x+0.05f,height, z+width/2.0f);
    glVertex3f(x-0.05f,height, z + width/2.0f);
    // Bottom face
    glNormal3f(0.0f,-1.0f,0.0f);
    glVertex3f(x-0.05f,height, z-width/2.0f);
    glVertex3f(x-0.05f, height,z+width/2.0f);
    glVertex3f(x+0.05f,height,z+ width/2.0f);
    glVertex3f(x+0.05f, height, z-width/2.0f);
    glEnd();
    // Goal net 
    glColor3f(0.8f,0.8f,0.8f);
    glBegin(GL_LINES);
    for (int i = 0; i<=8;i++) 
    {
        float y =(height*i)/8.0f;
        glVertex3f(x,y,z-width/2.0f);
        glVertex3f(x,y,z+width/2.0f);
    }
    for (int i=0; i<=12;i++)
     {
        float zPos = z-width/2.0f +(width *i)/12.0f;
        glVertex3f(x,0.0f,zPos);
        glVertex3f(x, height,zPos);
    }
    glEnd();
    
    glPopMatrix();
}

void drawSoccerFieldMarkings(float fieldLength, float fieldWidth) {
    glColor3f(1.0f,1.0f, 1.0f);
    float halfLength = fieldLength / 2.0f;
    float halfWidth =fieldWidth /2.0f;
    
    glBegin(GL_LINES);
    glVertex3f(-halfLength, 0.01f, -halfWidth);
    glVertex3f(halfLength,0.01f, -halfWidth);
    glVertex3f(-halfLength, 0.01f, halfWidth);
    glVertex3f(halfLength, 0.01f, halfWidth);
    glVertex3f(-halfLength,0.01f, -halfWidth);
    glVertex3f(-halfLength, 0.01f,halfWidth);
    glVertex3f(halfLength, 0.01f, -halfWidth);
    glVertex3f(halfLength,0.01f, halfWidth);
    glVertex3f(0.0f,0.01f, -halfWidth);
    glVertex3f(0.0f, 0.01f,halfWidth);
    
    float centerCircleRadius = fieldWidth * 0.15f;
    for (int i = 0; i< 64; i++) {
        float angle1= 2.0f *PI *i/ 64;
        float angle2 =2.0f *PI *(i + 1)/64;
        glVertex3f(centerCircleRadius*cos(angle1), 0.01f, centerCircleRadius* sin(angle1));
        glVertex3f(centerCircleRadius *cos(angle2), 0.01f, centerCircleRadius *sin(angle2));
    }
    
    float goalAreaLength =fieldLength * 0.15f;
    float goalAreaWidth = fieldWidth* 0.25f;
    
    glVertex3f(-halfLength, 0.01f, -goalAreaWidth/2.0f);
    glVertex3f(-halfLength+ goalAreaLength,0.01f,-goalAreaWidth/2.0f);
    glVertex3f(-halfLength, 0.01f, goalAreaWidth/2.0f);
    glVertex3f(-halfLength + goalAreaLength, 0.01f,goalAreaWidth/2.0f);
    glVertex3f(-halfLength+goalAreaLength,0.01f, -goalAreaWidth/2.0f);
    glVertex3f(-halfLength+goalAreaLength,0.01f, goalAreaWidth/2.0f);
    glVertex3f(halfLength, 0.01f, -goalAreaWidth/2.0f);
    glVertex3f(halfLength - goalAreaLength,0.01f, -goalAreaWidth/2.0f);
    glVertex3f(halfLength, 0.01f, goalAreaWidth/2.0f);
    glVertex3f(halfLength -goalAreaLength, 0.01f,goalAreaWidth/2.0f);
    glVertex3f(halfLength- goalAreaLength,0.01f,-goalAreaWidth/2.0f);
    glVertex3f(halfLength -goalAreaLength, 0.01f, goalAreaWidth/2.0f);
    
    float penaltyAreaLength= fieldLength * 0.25f;
    float penaltyAreaWidth = fieldWidth *0.6f;
    glVertex3f(-halfLength, 0.01f,-penaltyAreaWidth/2.0f);
    glVertex3f(-halfLength + penaltyAreaLength, 0.01f,-penaltyAreaWidth/2.0f);
    glVertex3f(-halfLength, 0.01f,penaltyAreaWidth/2.0f);
    glVertex3f(-halfLength +penaltyAreaLength, 0.01f, penaltyAreaWidth/2.0f);
    glVertex3f(-halfLength + penaltyAreaLength, 0.01f, -penaltyAreaWidth/2.0f);
    glVertex3f(-halfLength+ penaltyAreaLength,0.01f, penaltyAreaWidth/2.0f);
    glVertex3f(halfLength, 0.01f, -penaltyAreaWidth/2.0f);
    glVertex3f(halfLength -penaltyAreaLength, 0.01f, -penaltyAreaWidth/2.0f);
    glVertex3f(halfLength, 0.01f, penaltyAreaWidth/2.0f);
    glVertex3f(halfLength -penaltyAreaLength, 0.01f,penaltyAreaWidth/2.0f);
    glVertex3f(halfLength- penaltyAreaLength, 0.01f, -penaltyAreaWidth/2.0f);
    glVertex3f(halfLength -penaltyAreaLength,0.01f,penaltyAreaWidth/2.0f);
    
    glEnd();
}
void drawStadiumField(float length, float width) 
{
    glPushMatrix(); 
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float grass[] = {0.2f, 0.8f, 0.2f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, grass);
    
    // Enable texture for football field
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[13]);
    
    // Set texture wrapping to repeat in both directions
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    // Stadium field surface with football field texture
    glColor3f(1.0f, 1.0f, 1.0f); 
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    
    // Calculate texture repetition based on field size
    float textureRepeatX = length/2.0f;
    float textureRepeatZ = width / 2.0f;  
    
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-length/2.0f, -0.01f, -width/2.0f);
    glTexCoord2f(textureRepeatX, 0.0f); glVertex3f(length/2.0f, -0.01f, -width/2.0f);
    glTexCoord2f(textureRepeatX, textureRepeatZ); glVertex3f(length/2.0f, -0.01f, width/2.0f);
    glTexCoord2f(0.0f, textureRepeatZ); glVertex3f(-length/2.0f, -0.01f, width/2.0f);
    glEnd();
    
    glDisable(GL_TEXTURE_2D);
    
    glPopMatrix();
    drawSoccerFieldMarkings(length, width);
}

void drawStadiumTier(float centerX, float centerZ, float majorRadius, float minorRadius, int rows, int segments)
 {
    glPushMatrix();
    float white[] = {1.0f, 1.0f, 1.0f,1.0f};
    float black[] ={0.0f, 0.0f, 0.0f, 1.0f};
    float tierGray[]={0.6f,0.6f,0.6f,1.0f};
    float wallGray[]={0.5f,0.5f,0.5f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,shiny);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION,black);
    
    // Enable texture for stadium tier
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[14]);
    
    // Set texture wrapping to repeat in both directions
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,GL_REPEAT);
    
    float tierThickness=0.2f; 
    
    for (int row =0;row<rows;row++) 
    {
        float currentHeight =  row * 0.3f;
        float currentMajorRadius =majorRadius+ row * 0.8f;
        float currentMinorRadius=minorRadius+row* 0.6f;
        glColor3f(0.6f,0.6f, 0.6f);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, tierGray);
        
        // Top surface of tier
        glColor3f(1.0f, 1.0f, 1.0f); 
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, tierGray);
        glBegin(GL_QUAD_STRIP);
        for (int i = 0;i <= segments;i++) {
            float angle = 2.0f *PI*i / segments;
            float x1= centerX+ currentMajorRadius* cos(angle);
            float z1 =centerZ +currentMinorRadius * sin(angle);
            float x2 = centerX +(currentMajorRadius- 0.3f) * cos(angle);
            float z2=centerZ+ (currentMinorRadius-0.3f) *sin(angle);
            
            
            float u =(float)i /(float)segments * 4.0f; 
            float v1 = 0.0f;
            float v2 = 1.0f;
            
            glNormal3f(0.0f,1.0f,0.0f);
            glTexCoord2f(u, v1);
            glVertex3f(x1, currentHeight,z1);
            glNormal3f(0.0f, 1.0f, 0.0f);
            glTexCoord2f(u, v2);
            glVertex3f(x2, currentHeight,z2);
        }
        glEnd();
        
        // Bottom surface of tier
        glBegin(GL_QUAD_STRIP);
        for (int i = 0;i <=segments;i++) {
            float angle =2.0f* PI * i / segments;
            float x1= centerX+ currentMajorRadius* cos(angle);
            float z1 =centerZ +currentMinorRadius * sin(angle);
            float x2=centerX +(currentMajorRadius- 0.3f) * cos(angle);
            float z2 = centerZ+ (currentMinorRadius -0.3f) *sin(angle);
            float u = (float)i/(float)segments * 4.0f; 
            float v1 = 0.0f;
            float v2 = 1.0f;
            
            // Calculate normals for tier surface (horizontal)
            glNormal3f(0.0f, -1.0f,0.0f);
            glTexCoord2f(u, v1);
            glVertex3f(x1,currentHeight-tierThickness, z1);
            glNormal3f(0.0f, -1.0f, 0.0f);
            glTexCoord2f(u, v2);
            glVertex3f(x2, currentHeight-tierThickness,z2);
        }
        glEnd();
        // Outer edge of tier 
        glBegin(GL_QUAD_STRIP);
        for (int i = 0;i <= segments;i++) {
            float angle = 2.0f *PI* i / segments;
            float x = centerX+ currentMajorRadius* cos(angle);
            float z = centerZ +currentMinorRadius * sin(angle);
            // Calculate normals 
            float nx = cos(angle)/currentMajorRadius;
            float nz = sin(angle)/currentMinorRadius;  
            // Normalize the normal vector
            float length = sqrt(nx*nx+ nz*nz);
            if (length > 0) {
                nx /=length;
                nz/= length;
            }

            float u = (float)i /(float)segments * 4.0f; 
            float v1 =0.0f;
            float v2 = 1.0f;
            
            glNormal3f(nx,0.0f, nz);
            glTexCoord2f(u, v1);
            glVertex3f(x,currentHeight -tierThickness, z);
            glNormal3f(nx, 0.0f, nz);
            glTexCoord2f(u, v2);
            glVertex3f(x, currentHeight, z);
        }
        glEnd();
        
        // Inner edge of tier 
        glBegin(GL_QUAD_STRIP);
        for (int i = 0;i <= segments;i++) 
        {
            float angle =2.0f* PI* i/segments;
            float x = centerX +(currentMajorRadius- 0.3f)* cos(angle);
            float z = centerZ+ (currentMinorRadius - 0.3f) *sin(angle);
            // Calculate normals 
            float nx= cos(angle)/(currentMajorRadius - 0.3f);
            float nz = sin(angle)/(currentMinorRadius - 0.3f);
            // Normalize the normal vector
            float length = sqrt(nx* nx +nz * nz);
            if (length > 0) 
            {
                nx /= length;
                nz /= length;
            }
            
            // Calculate texture coordinates for inner edge
            float u =(float)i/(float)segments * 4.0f; 
            float v1 = 0.0f;
            float v2 = 1.0f;
            
            glNormal3f(-nx, 0.0f, -nz);
            glTexCoord2f(u, v1);
            glVertex3f(x,currentHeight-tierThickness, z);
            glNormal3f(-nx, 0.0f, -nz);
            glTexCoord2f(u, v2);
            glVertex3f(x, currentHeight,z);
        }
        glEnd();

        // Vertical wall behind tier 
        glColor3f(1.0f,1.0f,1.0f); 
        glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE, wallGray);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texture[14]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        // Outer surface of wall
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i<=segments; i++)
         {
            float angle =2.0f *PI * i/segments;
            float x = centerX +(currentMajorRadius- 0.3f) * cos(angle);
            float z = centerZ + (currentMinorRadius - 0.3f)* sin(angle);
            
            // Calculate normals 
            float nx =cos(angle)/(currentMajorRadius- 0.3f);
            float nz=sin(angle)/(currentMinorRadius-0.3f);
            
            // Normalize the normal vector
            float length = sqrt(nx*nx+ nz*nz);
            if (length > 0) {
                nx /=length;
                nz /=length;
            }
            
            // Calculate texture coordinates for vertical wall
            float u = (float)i / (float)segments * 4.0f; 
            float v1= 0.0f;
            float v2 =2.0f; 
            
            glNormal3f(nx,0.0f,nz);
            glTexCoord2f(u, v1);
            glVertex3f(x,currentHeight,z);
            glNormal3f(nx, 0.0f, nz);
            glTexCoord2f(u, v2);
            glVertex3f(x, currentHeight + 0.4f, z);
        }
        glEnd();
        
        // Inner surface of wall
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i<=segments; i++) {
            float angle = 2.0f *PI * i / segments;
            float x = centerX +(currentMajorRadius - 0.3f -tierThickness) * cos(angle);
            float z= centerZ + (currentMinorRadius -0.3f- tierThickness)* sin(angle);
            
            // Calculate normals 
            float nx =cos(angle)/(currentMajorRadius- 0.3f);
            float nz =sin(angle) /(currentMinorRadius-0.3f);
            
            // Normalize the normal vector
            float length=sqrt(nx*nx + nz*nz);
            if (length > 0)
             {
                nx /= length;
                nz /= length;
            }
            
            // Calculate texture coordinates for inner wall surface
            float u = (float)i/(float)segments *4.0f; 
            float v1 = 0.0f;
            float v2 = 2.0f;
            
            glNormal3f(-nx, 0.0f, -nz);
            glTexCoord2f(u, v1);
            glVertex3f(x,currentHeight, z);
            glNormal3f(-nx, 0.0f, -nz);
            glTexCoord2f(u, v2);
            glVertex3f(x, currentHeight + 0.4f, z);
        }
        glEnd();
        
        // Top surface of wall
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i<=segments; i++) {
            float angle = 2.0f *PI * i / segments;
            float xOuter = centerX +(currentMajorRadius - 0.3f) * cos(angle);
            float zOuter =centerZ + (currentMinorRadius - 0.3f)* sin(angle);
            float xInner= centerX +(currentMajorRadius - 0.3f -tierThickness) * cos(angle);
            float zInner =centerZ +(currentMinorRadius- 0.3f- tierThickness)* sin(angle);
            float u1 = (float)i / (float)segments * 4.0f; 
            float u2 = (float)i / (float)segments * 4.0f;
            float v = 1.0f;
            
            glNormal3f(0.0f,1.0f, 0.0f);
            glTexCoord2f(u1,v);
            glVertex3f(xOuter,currentHeight+0.4f, zOuter);
            glTexCoord2f(u2, v);
            glVertex3f(xInner, currentHeight+0.4f,zInner);
        }
        glEnd();
        
        // Bottom surface of wall
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i<=segments; i++) {
            float angle = 2.0f *PI * i / segments;
            float xOuter = centerX +(currentMajorRadius - 0.3f) * cos(angle);
            float zOuter = centerZ + (currentMinorRadius - 0.3f)* sin(angle);
            float xInner=centerX +(currentMajorRadius - 0.3f - tierThickness) * cos(angle);
            float zInner=centerZ + (currentMinorRadius- 0.3f - tierThickness)* sin(angle);
            
            float u1 = (float)i /(float)segments * 4.0f; 
            float u2 = (float)i / (float)segments*4.0f;
            float v = 0.0f;
            
            glNormal3f(0.0f,-1.0f, 0.0f);
            glTexCoord2f(u1, v);
            glVertex3f(xOuter,currentHeight,zOuter);
            glTexCoord2f(u2, v);
            glVertex3f(xInner,currentHeight,zInner);
        }
        glEnd();
    }
    
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void drawLightTower(float x,float z,float height) {
    glPushMatrix();
    float black[] = {0.0f, 0.0f, 0.0f,1.0f};
    float darkGray[] = {0.3f,0.3f, 0.3f, 1.0f};
    float lightGray[] = {0.4f, 0.4f, 0.4f,1.0f};
    float platformGray[] = {0.8f,0.8f, 0.8f, 1.0f};
    
    // Shininess for light tower
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny*1.8f);  
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,lightGray);     
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,black);
    
    // Base (dark gray)
    glColor3f(0.3f, 0.3f,0.3f);
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE,darkGray);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);  
    glVertex3f(x- 0.3f, 0.0f, z - 0.3f);
    glVertex3f(x + 0.3f, 0.0f, z- 0.3f);
    glVertex3f(x +0.3f,0.0f, z +0.3f);
    glVertex3f(x - 0.3f, 0.0f,z + 0.3f);
    glEnd();
    
    // Pole with light pole texture
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[8]);
    glColor3f(0.4f, 0.4f, 0.4f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE,lightGray);
    glBegin(GL_QUAD_STRIP);
    
    // Front face
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f,0.0f); glVertex3f(x - 0.1f, 0.0f, z - 0.1f);
    glTexCoord2f(0.0f,1.0f); glVertex3f(x- 0.1f,height, z - 0.1f);
    glTexCoord2f(0.25f,0.0f); glVertex3f(x + 0.1f, 0.0f, z - 0.1f);
    glTexCoord2f(0.25f, 1.0f); glVertex3f(x + 0.1f, height,z - 0.1f);

    // Right face
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.5f,0.0f);glVertex3f(x + 0.1f, 0.0f, z + 0.1f);
    glTexCoord2f(0.5f,1.0f); glVertex3f(x+ 0.1f, height, z + 0.1f);
    
    // Back face
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.75f, 0.0f); glVertex3f(x -0.1f,0.0f, z + 0.1f);
    glTexCoord2f(0.75f,1.0f); glVertex3f(x - 0.1f, height, z + 0.1f);
    
    // Left face
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x - 0.1f, 0.0f, z- 0.1f);
    glTexCoord2f(1.0f,1.0f);glVertex3f(x -0.1f,height,z - 0.1f);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    glColor3f(0.8f, 0.8f,0.8f);
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE,platformGray);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);  
    glVertex3f(x -0.4f,height,z - 0.4f);
    glVertex3f(x +0.4f, height, z- 0.4f);
    glVertex3f(x + 0.4f, height,z + 0.4f);
    glVertex3f(x- 0.4f, height, z + 0.4f);
    glEnd();
    
    // Light beams 
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    float dirX = -x /sqrt(x*x + z*z);
    float dirZ = -z/sqrt(x*x + z*z);
    for (int i = 0; i < 5; i++) 
    {
        float offset = (i - 2) * 0.2f;
        glVertex3f(x+ offset*dirZ, height,z+offset *dirX);
        glVertex3f(x +offset *dirZ + dirX * 3.0f, height- 1.0f, z+offset* dirX +dirZ *3.0f);
    }
    glEnd();
    glPopMatrix();
}

void drawPalmTree(void) {
    glPushMatrix();
    
    float white[] ={1.0f, 1.0f, 1.0f,1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float brown[] ={0.6f, 0.4f, 0.2f,1.0f};
    float green[] = {0.2f,0.8f, 0.2f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS,shiny);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION, black);
    
    // Trunk with tree bark texture
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[6]);
    
    // Set texture wrapping to repeat
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    glColor3f(0.6f,0.4f, 0.2f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, brown);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= 16; i++) {
        float angle = 2.0f* PI * i / 16;
        float radius= 0.3f;
        float x1 =radius * cos(angle);
        float z1 = radius *sin(angle);
        float x2 = radius * cos(angle);
        float z2 = radius* sin(angle);

        // Calculate normals 
        float nx = x1 / radius;
        float nz = z1 /radius;
        
        
        float u = (float)i /16.0f*20.0f;
        glTexCoord2f(u, 0.0f);
        glNormal3f(nx, 0.0f, nz);
        glVertex3f(x1, 0.0f, z1);
        glTexCoord2f(u, 14.0f *(treeTrunkHeight / 4.0f));  
        glNormal3f(nx, 0.0f, nz);
        glVertex3f(x2, treeTrunkHeight, z2);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    // Leaves with leaf texture
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE,GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[7]);
    glColor3f(0.2f, 0.8f, 0.2f);
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE,green);
    
    // Leaf 1 (front) 
    glBegin(GL_TRIANGLES);
    glNormal3f(0.0f, 0.0f,1.0f);  
    glTexCoord2f(0.5f,0.0f); glVertex3f(0.0f,treeTrunkHeight, 0.0f);
    glTexCoord2f(0.0f, treeLeafScale);glVertex3f(-0.5f * treeLeafScale,treeTrunkHeight, 2.0f * treeLeafScale);
    glTexCoord2f(treeLeafScale, treeLeafScale); glVertex3f(0.5f * treeLeafScale, treeTrunkHeight,2.0f * treeLeafScale);
    glEnd();
    
    // Leaf 2 (back)
    glBegin(GL_TRIANGLES);
    glNormal3f(0.0f, 0.0f, -1.0f);  
    glTexCoord2f(0.5f,0.0f); glVertex3f(0.0f,treeTrunkHeight, 0.0f);
    glTexCoord2f(0.0f,treeLeafScale);glVertex3f(-0.5f * treeLeafScale,treeTrunkHeight,-2.0f * treeLeafScale);
    glTexCoord2f(treeLeafScale,treeLeafScale); glVertex3f(0.5f * treeLeafScale,treeTrunkHeight, -2.0f * treeLeafScale);
    glEnd();
    
    // Leaf 3 (right)
    glBegin(GL_TRIANGLES);
    glNormal3f(1.0f, 0.0f, 0.0f);  
    glTexCoord2f(0.5f,0.0f);glVertex3f(0.0f, treeTrunkHeight, 0.0f);
    glTexCoord2f(0.0f, treeLeafScale); glVertex3f(2.0f* treeLeafScale,treeTrunkHeight, -0.5f * treeLeafScale);
    glTexCoord2f(treeLeafScale,treeLeafScale);glVertex3f(2.0f *treeLeafScale, treeTrunkHeight,0.5f * treeLeafScale);
    glEnd();
    
    // Leaf 4 (left)
    glBegin(GL_TRIANGLES);
    glNormal3f(-1.0f,0.0f, 0.0f);  
    glTexCoord2f(0.5f,0.0f);glVertex3f(0.0f,treeTrunkHeight, 0.0f);
    glTexCoord2f(0.0f,treeLeafScale); glVertex3f(-2.0f *treeLeafScale, treeTrunkHeight, -0.5f * treeLeafScale);
    glTexCoord2f(treeLeafScale, treeLeafScale);glVertex3f(-2.0f *treeLeafScale, treeTrunkHeight,0.5f * treeLeafScale);
    glEnd();
    
    // Leaf 5 (front-right) 
    glBegin(GL_TRIANGLES);
    glNormal3f(0.707f, 0.0f, 0.707f);  
    glTexCoord2f(0.5f, 0.0f);glVertex3f(0.0f, treeTrunkHeight, 0.0f);
    glTexCoord2f(0.0f, treeLeafScale); glVertex3f(1.4f * treeLeafScale, treeTrunkHeight,1.4f * treeLeafScale);
    glTexCoord2f(treeLeafScale, treeLeafScale); glVertex3f(1.8f* treeLeafScale,treeTrunkHeight,1.0f * treeLeafScale);
    glEnd();
    
    // Leaf 6 (front-left) 
    glBegin(GL_TRIANGLES);
    glNormal3f(-0.707f, 0.0f, 0.707f);  
    glTexCoord2f(0.5f,0.0f);glVertex3f(0.0f, treeTrunkHeight,0.0f);
    glTexCoord2f(0.0f, treeLeafScale); glVertex3f(-1.4f * treeLeafScale, treeTrunkHeight,1.4f * treeLeafScale);
    glTexCoord2f(treeLeafScale,treeLeafScale); glVertex3f(-1.8f * treeLeafScale,treeTrunkHeight, 1.0f * treeLeafScale);
    glEnd();
    
    // Leaf 7 (back-right) 
    glBegin(GL_TRIANGLES);
    glNormal3f(0.707f, 0.0f, -0.707f);  
    glTexCoord2f(0.5f,0.0f); glVertex3f(0.0f,treeTrunkHeight, 0.0f);
    glTexCoord2f(0.0f, treeLeafScale);glVertex3f(1.4f *treeLeafScale,treeTrunkHeight, -1.4f *treeLeafScale);
    glTexCoord2f(treeLeafScale,treeLeafScale);glVertex3f(1.8f *treeLeafScale, treeTrunkHeight,-1.0f *treeLeafScale);
    glEnd();
    
    // Leaf 8 (back-left) 
    glBegin(GL_TRIANGLES);
    glNormal3f(-0.707f, 0.0f,-0.707f); 
    glTexCoord2f(0.5f, 0.0f);glVertex3f(0.0f,treeTrunkHeight,0.0f);
    glTexCoord2f(0.0f,treeLeafScale);glVertex3f(-1.4f* treeLeafScale,treeTrunkHeight, -1.4f* treeLeafScale);
    glTexCoord2f(treeLeafScale,treeLeafScale); glVertex3f(-1.8f * treeLeafScale,treeTrunkHeight,-1.0f * treeLeafScale);
    glEnd();
    
    glDisable(GL_TEXTURE_2D);
    
    glPopMatrix();
}

//  tree 
void drawRealisticTree3D(void) {
    glPushMatrix();
    
    float white[] ={1.0f, 1.0f,1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f,1.0f};
    float darkBrown[] ={0.4f, 0.25f,0.15f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS,shiny);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,black);
    
    // Enable bark texture
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[6]); 
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    glColor3f(0.4f,0.25f, 0.15f);
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE, darkBrown);
    
    // trunk 
    drawTreeSegment(0.0f, 0.0f,0.0f, 0.6f, 5.0f,0.0f);
    
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}


void drawTreeSegment(float x, float y,float z,float radius, float length,float angle)
 {
    glPushMatrix();
    glTranslatef(x, y, z);
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE,GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[6]); 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    float darkBrown[] = {0.4f,0.25f, 0.15f,1.0f};
    glColor3f(0.4f, 0.25f, 0.15f);
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE, darkBrown);
    const int segments = 16;
    
    // Draw the cylinder 
    glBegin(GL_QUAD_STRIP);
    for (int i = 0;i <= segments; i++) 
    {
        float theta= 2.0f * PI *i /segments;
        
        float x1 = radius* cos(theta);
        float z1= radius *sin(theta);
        
        // Calculate normals
        float nx = x1 / radius;
        float nz = z1 /radius;
        
        float u = (float)i / segments* 2.0f;
        glTexCoord2f(u, 0.0f);
        glNormal3f(nx, 0.0f, nz);
        glVertex3f(x1, 0.0f, z1);
        
        glTexCoord2f(u, 4.0f);
        glNormal3f(nx, 0.0f, nz);
        glVertex3f(x1, length, z1);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(0.5f,0.5f);
    glVertex3f(0.0f,0.0f, 0.0f);
    for (int i = 0;i <= segments; i++) 
    {
        float theta = 2.0f *PI * i /segments;
        float x1 = radius* cos(theta);
        float z1= radius* sin(theta);
        glTexCoord2f(0.5f + 0.5f *cos(theta),0.5f + 0.5f *sin(theta));
        glVertex3f(x1, 0.0f, z1);
    }
    glEnd();
    
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f,0.0f);
    glTexCoord2f(0.5f, 0.5f);
    glVertex3f(0.0f, length,0.0f);
    for (int i = 0; i <=segments; i++) {
        float theta = 2.0f *PI *i /segments;
        float x1 =radius * cos(theta);
        float z1 = radius* sin(theta);
        glTexCoord2f(0.5f + 0.5f *cos(theta),0.5f + 0.5f * sin(theta));
        glVertex3f(x1, length, z1);
    }
    glEnd();
    
    // Recursion: Draw branches if radius is still large enough
    if (radius > 0.08f) {
        int numBranches = 3;
        for (int i = 0; i < numBranches; i++) {
            float branchAngle = angle + (float)i *120.0f; 
            float branchRotation = 40.0f; 
            
            // Calculate new properties for branch - ensure child is smaller than parent
            float newRadius =radius * 0.5f; 
            float newLength = length * 0.7f; 
            float offsetFraction =0.4f; 
            float branchX = radius * offsetFraction * cos(branchAngle *PI / 180.0f);
            float branchZ = radius* offsetFraction * sin(branchAngle * PI /180.0f);
            
            glPushMatrix();
            glTranslatef(branchX, length, branchZ);
            glRotatef(branchRotation, cos(branchAngle * PI / 180.0f),0.0f, sin(branchAngle * PI / 180.0f));
            
            // Recursively draw branch
            drawTreeSegment(0.0f, 0.0f,0.0f, newRadius, newLength, branchAngle + branchRotation);
            
            glPopMatrix();
        }
    }
    
    // Draw leaves at the end of this segment 
    if (radius <= 0.15f)
     {
        glPushMatrix();
        glTranslatef(0.0f, length,0.0f);  
        drawLeaves(1.5f+radius * 5.0f);  
        glPopMatrix();
    }
    
    glPopMatrix();
}

// leaves 
void drawLeaves(float scale) {
    glPushMatrix();
    
    float white[] ={1.0f,1.0f, 1.0f,1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float green[]= {0.2f, 0.8f,0.2f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS,shiny);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE,green);
    
    // Enable leaf texture
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[7]);
    
    glColor3f(0.2f, 0.8f, 0.2f);
    const int numClusters= 50;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.1f);
    
    // Draw leaf clusters at different positions with random 
    srand((unsigned int)(scale * 1000)); 
    
    // First, place some leaves directly at the branch tip to ensure connection
    for (int anchor = 0; anchor < 5; anchor++) {
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, 0.0f);
        float rotY = ((float)rand() / RAND_MAX) * 360.0f;
        glRotatef(rotY, 0.0f, 1.0f, 0.0f);
        
        float leafSize = scale * 0.15f;
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-leafSize, -leafSize, 0.0f);
        glTexCoord2f(1.0f, 0.0f);glVertex3f( leafSize, -leafSize, 0.0f);
        glTexCoord2f(1.0f,1.0f); glVertex3f( leafSize,leafSize, 0.0f);
        glTexCoord2f(0.0f,1.0f); glVertex3f(-leafSize,leafSize, 0.0f);
        glEnd();
        
        glRotatef(90.0f, 0.0f,1.0f, 0.0f);
        glBegin(GL_QUADS);
        glNormal3f(0.0f,0.0f,1.0f);
        glTexCoord2f(0.0f, 0.0f);glVertex3f(-leafSize, -leafSize, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f( leafSize, -leafSize, 0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f( leafSize,  leafSize, 0.0f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-leafSize,leafSize, 0.0f);
        glEnd();
        
        glPopMatrix();
    }
    
    for (int c = 0; c < numClusters; c++) 
    {
        float angle = ((float)rand() /RAND_MAX) * 2.0f * PI;
        float radiusDist = ((float)rand() /RAND_MAX) * 1.2f * scale; 
        float offsetX = radiusDist*cos(angle);
        float yRandom = (float)rand() / RAND_MAX;
        float offsetY = (yRandom < 0.4f ? 0.1f * scale : yRandom * 1.8f * scale); 
        float offsetZ =radiusDist * sin(angle);


        glPushMatrix();
        glTranslatef(offsetX, offsetY, offsetZ);
        float rotY = ((float)rand()/RAND_MAX) * 360.0f;
        float rotX= ((float)rand() / RAND_MAX) *40.0f - 20.0f;
        float rotZ =((float)rand() / RAND_MAX) * 40.0f- 20.0f;
        glRotatef(rotY, 0.0f, 1.0f, 0.0f);
        glRotatef(rotX, 1.0f, 0.0f, 0.0f);
        glRotatef(rotZ, 0.0f, 0.0f, 1.0f);
        float leafSize =scale * 0.15f; 
        
        // First quad 
        glBegin(GL_QUADS);
        glNormal3f(0.0f,0.0f,1.0f);
        glTexCoord2f(0.0f, 0.0f);glVertex3f(-leafSize, -leafSize, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f( leafSize, -leafSize, 0.0f);
        glTexCoord2f(1.0f,1.0f); glVertex3f( leafSize,leafSize, 0.0f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-leafSize,leafSize, 0.0f);
        glEnd();
        
        // Second quad 
        glRotatef(90.0f, 0.0f,1.0f, 0.0f);
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f,1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-leafSize, -leafSize, 0.0f);
        glTexCoord2f(1.0f,0.0f); glVertex3f( leafSize, -leafSize,0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f( leafSize,leafSize, 0.0f);
        glTexCoord2f(0.0f,1.0f); glVertex3f(-leafSize,leafSize, 0.0f);
        glEnd();

        glPopMatrix();
    }
    
    glDisable(GL_ALPHA_TEST);
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void drawStadiumWalls(float centerX,float centerZ, float majorRadius,float minorRadius,float height,int segments) 
{
    glPushMatrix();
    
    float white[] ={1.0f,1.0f, 1.0f, 1.0f};
    float black[]= {0.0f,0.0f,0.0f,1.0f};
    float wallGray[] ={0.4f, 0.4f, 0.4f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE, wallGray);
    
    glColor3f(0.4f, 0.4f, 0.4f);
    
    float wallThickness = 0.5f; 
    
    // Enable texture for stadium walls
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,mode?GL_REPLACE:GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D,texture[0]);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    
    // Outer wall 
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i<=segments;i++)
     {
        float angle = 2.0f* PI* i /segments;        
        float x =centerX +majorRadius * cos(angle);
        float z =centerZ+minorRadius *sin(angle);
        
        // Calculate normals  
        float nx = cos(angle) /majorRadius;  
        float nz=sin(angle) / minorRadius;  
        
        // Normalize the normal vector
        float length =sqrt(nx *nx + nz * nz);
        if (length >0)
         {
            nx /= length;
            nz /= length;
        }
    
        float u_ratio =(float)i / (float)segments;
        float u = 8.0f - (u_ratio *8.0f+stadiumTextureOffset);  
        glTexCoord2f(u, 0.0f);  
        glNormal3f(nx,0.0f,nz);
        glVertex3f(x,0.0f, z);
        
        glTexCoord2f(u, 1.0f); 
        glNormal3f(nx, 0.0f, nz);
        glVertex3f(x, height, z);
    }
    glEnd();
    
    // Inner wall 
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f* PI* i / segments;        
        float x = centerX +(majorRadius - wallThickness) * cos(angle);
        float z = centerZ + (minorRadius-wallThickness) *sin(angle);
        
        // Calculate normals 
        float nx = cos(angle)/ majorRadius;  
        float nz = sin(angle) /minorRadius;  
        
        // Normalize the normal vector
        float length =sqrt(nx * nx + nz * nz);
        if (length > 0)
         {
            nx/= length;
            nz /=length;
        }
        float u_ratio = (float)i / (float)segments;
        float u = 8.0f -(u_ratio*8.0f + stadiumTextureOffset);  
        glTexCoord2f(u, 0.0f);  
        glNormal3f(-nx, 0.0f, -nz);
        glVertex3f(x,0.0f,z);
        
        glTexCoord2f(u,1.0f);  
        glNormal3f(-nx, 0.0f, -nz);
        glVertex3f(x, height, z);
    }
    glEnd();
    
    // Top surface
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) 
    {
        float angle = 2.0f* PI* i / segments;        
        float xOuter = centerX + majorRadius * cos(angle);
        float zOuter =centerZ + minorRadius *sin(angle);
        float xInner = centerX + (majorRadius - wallThickness) * cos(angle);
        float zInner = centerZ +(minorRadius - wallThickness) *sin(angle);

        float u_ratio = (float)i/(float)segments;
        float u = 8.0f-(u_ratio *8.0f +stadiumTextureOffset);
        glTexCoord2f(u,0.0f);  
        glNormal3f(0.0f, 1.0f, 0.0f);  
        glVertex3f(xOuter,height, zOuter);
        glTexCoord2f(u,1.0f);  
        glVertex3f(xInner,height,zInner);
    }
    glEnd();
    
    // Bottom surface
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) 
    {
        float angle = 2.0f* PI* i / segments;        
        float xOuter = centerX+ majorRadius * cos(angle);
        float zOuter = centerZ + minorRadius *sin(angle);
        float xInner= centerX +(majorRadius - wallThickness) * cos(angle);
        float zInner = centerZ + (minorRadius - wallThickness) *sin(angle);
        float u_ratio = (float)i / (float)segments;
        float u = 8.0f - (u_ratio * 8.0f + stadiumTextureOffset);
        glTexCoord2f(u, 0.0f);  
        glNormal3f(0.0f, -1.0f, 0.0f);  
        glVertex3f(xOuter,0.0f,zOuter);
        glTexCoord2f(u, 1.0f);  
        glVertex3f(xInner, 0.0f, zInner);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    glPopMatrix();
}

void drawStadiumGround(float stadiumRadius)
 {
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(-stadiumRadius,-0.1f,-stadiumRadius);
    glVertex3f(stadiumRadius, -0.1f, -stadiumRadius);
    glVertex3f(stadiumRadius, -0.1f, stadiumRadius);
    glVertex3f(-stadiumRadius,-0.1f, stadiumRadius);
    glEnd();
}
void drawAthleticsStadium(void) 
{
    drawStadiumGround(80.0f);  
    drawStadiumField(8.0f, 6.0f);
    drawSoccerGoalPost(-4.0f,0.0f, 1.8f, 1.2f);
    drawSoccerGoalPost(4.0f, 0.0f, 1.8f, 1.2f);
    drawStadiumTier(0.0f, 0.0f, 6.0f,4.5f, 12, 64);
    drawStadiumWalls(0.0f, 0.0f, 16.0f, 12.0f, 4.0f, 64);
    drawLightTower(-13.0f,-10.0f, 8.0f);
    drawLightTower(13.0f,-10.0f, 8.0f);
    drawLightTower(-13.0f, 10.0f,8.0f);
    drawLightTower(13.0f, 10.0f, 8.0f); 
}

// drone 
void drawDrone(float x, float y, float z,float r, float g,float b)
 {
    glPushMatrix();
    glTranslatef(x, y, z);
    
    float white[]= {1.0f, 1.0f, 1.0f, 1.0f};
    float droneColor[] ={r,g, b, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, droneColor);  
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE, droneColor);
    
    glColor3f(r, g, b);
    
    // Draw drone as a small sphere
    const int segments = 8;
    const int rings = 4;
    const float radius = 0.15f;
    
    for (int i = 0; i < rings; i++) {
        float phi1 = (float)i / rings * PI;
        float phi2 = (float)(i + 1) / rings * PI;
        
        for (int j = 0; j < segments; j++) {
            float theta1 = (float)j /segments *2.0f * PI;
            float theta2 = (float)(j + 1) / segments * 2.0f *PI;
            
            float x1 = radius * sin(phi1) *cos(theta1);
            float y1 = radius *cos(phi1);
            float z1 =radius * sin(phi1) * sin(theta1);
            
            float x2 = radius * sin(phi1) *cos(theta2);
            float y2 =radius * cos(phi1);
            float z2 = radius * sin(phi1) *sin(theta2);
            
            float x3 = radius * sin(phi2) * cos(theta1);
            float y3 = radius * cos(phi2);
            float z3 = radius * sin(phi2) * sin(theta1);
            
            float x4 = radius * sin(phi2) * cos(theta2);
            float y4 = radius *cos(phi2);
            float z4 =radius * sin(phi2) * sin(theta2);
            
            // Calculate normals
            float nx1= x1/ radius;
            float ny1 = y1 / radius;
            float nz1 = z1 /radius;
            float nx2= x2 / radius;
            float ny2 = y2 /radius;
            float nz2 =z2 / radius;
            float nx3 = x3 / radius;
            float ny3 = y3 / radius;
            float nz3 = z3 / radius;
            float nx4 = x4 /radius;
            float ny4 = y4 / radius;
            float nz4= z4 / radius;
            
            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1,nz1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2,nz2);
            glVertex3f(x2,y2, z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3,y3, z3);
            
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2, y2, z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4,y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3,z3);
            glEnd();
        }
    }
    
    glPopMatrix();
}

// Draw "LET'S GO BUFFS" 
void drawGoBuffs(float centerX, float centerY, float centerZ) {
    float letterSpacing = 0.5f;
    float wordSpacing = 1.5f;
    float droneSpacing = 0.3f;  

    float startX =centerX - 12.0f;  
    float y = centerY + 15.0f;  
    float z = centerZ;
    #define GRID_WIDTH 5
    #define GRID_HEIGHT 7
    
    // L pattern
    int L[GRID_HEIGHT][GRID_WIDTH] = {
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,1}
    };
    
    // E pattern
    int E[GRID_HEIGHT][GRID_WIDTH] =
    {
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,1}
    };
    
    // T pattern
    int T[GRID_HEIGHT][GRID_WIDTH]= {
        {1,1,1,1,1},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0}
    };
    
    // Apostrophe (') 
    int APOSTROPHE[GRID_HEIGHT][GRID_WIDTH] = {
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,0,0,0,0}
    };
    
    // G pattern
    int G[GRID_HEIGHT][GRID_WIDTH] ={
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,1,1,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1}
    };
    
    // O pattern
    int O[GRID_HEIGHT][GRID_WIDTH]= {
        {1,1,1,1,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1}
    };
    
    // B pattern
    int B[GRID_HEIGHT][GRID_WIDTH] = {
        {1,1,1,1,0},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,0},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,0}
    };
    
    // U pattern
    int U[GRID_HEIGHT][GRID_WIDTH] = {
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1}
    };
    
    // F pattern
    int F[GRID_HEIGHT][GRID_WIDTH] = {
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0}
    };
    
    // S pattern
    int S[GRID_HEIGHT][GRID_WIDTH] = {
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,1},
        {0,0,0,0,1},
        {0,0,0,0,1},
        {1,1,1,1,1}
    };
    
    float x = startX;
    float r = 1.0f, g = 0.84f, b = 0.0f;  
    
    // Draw "LET'S"
    // Draw L
    for (int row = 0; row < GRID_HEIGHT; row++) {
        for (int col = 0; col < GRID_WIDTH; col++)
         {
            if (L[row][col]) 
            {
                float droneX = x + col* droneSpacing;
                float droneY = y - row * droneSpacing;
                drawDrone(droneX, droneY, z, r, g, b);
            }
        }
    }
    x += GRID_WIDTH *droneSpacing + letterSpacing;
    
    // Draw E
    for (int row = 0; row < GRID_HEIGHT; row++) 
    {
        for (int col = 0; col < GRID_WIDTH; col++) {
            if (E[row][col]) {
                float droneX = x + col * droneSpacing;
                float droneY = y - row * droneSpacing;
                drawDrone(droneX, droneY, z, r, g, b);
            }
        }
    }
    x += GRID_WIDTH * droneSpacing + letterSpacing;
    
    // Draw T
    for (int row = 0; row < GRID_HEIGHT; row++) {
        for (int col = 0; col < GRID_WIDTH; col++)
         {
            if (T[row][col]) 
            {
                float droneX =x + col * droneSpacing;
                float droneY = y -row * droneSpacing;
                drawDrone(droneX, droneY, z, r, g, b);
            }
        }
    }
    x += GRID_WIDTH * droneSpacing + letterSpacing;
    
    // Draw apostrophe (')
    for (int row = 0; row < GRID_HEIGHT; row++) 
    {
        for (int col = 0; col < GRID_WIDTH; col++) {
            if (APOSTROPHE[row][col]) {
                float droneX = x + col * droneSpacing;
                float droneY = y - row * droneSpacing;
                drawDrone(droneX, droneY,z, r, g, b);
            }
        }
    }
    x += GRID_WIDTH * droneSpacing + letterSpacing;
    
    // Draw S
    for (int row = 0; row < GRID_HEIGHT; row++) 
    {
        for (int col = 0; col < GRID_WIDTH; col++) {
            if (S[row][col]) {
                float droneX = x + col * droneSpacing;
                float droneY = y - row * droneSpacing;
                drawDrone(droneX, droneY, z, r, g, b);
            }
        }
    }
    x += GRID_WIDTH * droneSpacing+ wordSpacing;
    
    // Draw "GO"
    // Draw G
    for (int row = 0; row < GRID_HEIGHT; row++) {
        for (int col = 0; col < GRID_WIDTH; col++) {
            if (G[row][col])
             {
                float droneX = x + col * droneSpacing;
                float droneY = y -row * droneSpacing;
                drawDrone(droneX, droneY, z, r,g, b);
            }
        }
    }
    x += GRID_WIDTH* droneSpacing +letterSpacing;
    
    // Draw O
    for (int row = 0; row <GRID_HEIGHT;row++) {
        for (int col = 0; col < GRID_WIDTH;col++) 
        {
            if (O[row][col]) {
                float droneX = x + col *droneSpacing;
                float droneY =y - row* droneSpacing;
                drawDrone(droneX, droneY,z, r, g, b);
            }
        }
    }
    x += GRID_WIDTH * droneSpacing +wordSpacing;
    
    // Draw "BUFFS"
    // Draw B
    for (int row = 0; row < GRID_HEIGHT; row++) {
        for (int col = 0; col < GRID_WIDTH; col++) {
            if (B[row][col]) {
                float droneX = x + col * droneSpacing;
                float droneY = y - row * droneSpacing;
                drawDrone(droneX, droneY, z, r, g, b);
            }
        }
    }
    x += GRID_WIDTH * droneSpacing +letterSpacing;
    
    // Draw U
    for (int row = 0; row < GRID_HEIGHT; row++) {
        for (int col = 0; col < GRID_WIDTH; col++) 
        {
            if (U[row][col]) {
                float droneX = x + col * droneSpacing;
                float droneY = y -row * droneSpacing;
                drawDrone(droneX, droneY, z, r, g, b);
            }
        }
    }
    x += GRID_WIDTH *droneSpacing +letterSpacing;
    
    // Draw F (first)
    for (int row = 0; row < GRID_HEIGHT; row++) {
        for (int col = 0; col < GRID_WIDTH; col++) 
        {
            if (F[row][col]) 
            {
                float droneX = x + col * droneSpacing;
                float droneY = y - row * droneSpacing;
                drawDrone(droneX, droneY, z, r, g, b);
            }
        }
    }
    x += GRID_WIDTH* droneSpacing +letterSpacing;
    
    // Draw F (second)
    for (int row = 0; row < GRID_HEIGHT; row++) {
        for (int col = 0; col < GRID_WIDTH; col++) {
            if (F[row][col]) {
                float droneX = x + col * droneSpacing;
                float droneY = y - row * droneSpacing;
                drawDrone(droneX,droneY, z, r, g, b);
            }
        }
    }
    x +=GRID_WIDTH * droneSpacing + letterSpacing;
    
    // Draw S
    for (int row = 0; row < GRID_HEIGHT; row++) {
        for (int col = 0; col < GRID_WIDTH; col++) 
        {
            if (S[row][col]) 
            {
                float droneX = x + col * droneSpacing;
                float droneY = y - row * droneSpacing;
                drawDrone(droneX, droneY, z, r, g, b);
            }
        }
    }
}

// Draw American flag using drones
void drawAmericanFlag(float centerX, float centerY, float centerZ) {
    float droneSpacing = 0.25f;  
    
    // Flag dimensions 
    float flagHeight = 10.0f;   
    float flagWidth = flagHeight * 19.0f / 10.0f; 
    float stripeHeight = flagHeight / 13.0f;  
    
    // Start position 
    float startX = centerX - flagWidth / 2.0f;
    float startY = centerY + 15.0f + flagHeight / 2.0f;  
    float z = centerZ;
    
    
    float cantonWidth = flagWidth * 2.0f / 5.0f;  
    float cantonHeight = stripeHeight * 7.0f;  
    float cantonX = startX;
    float cantonY =startY;
    

    for (int stripe = 0; stripe < 13; stripe++)
     {
        float stripeY = startY - stripe * stripeHeight;
        int isRed = (stripe % 2 == 0);  
        
        float r, g, b;
        if (isRed) 
        {
            r = 1.0f; g = 0.0f; b = 0.0f;  
        } 
        else 
        {
            r = 1.0f; g = 1.0f; b = 1.0f; 
        }
        
        // Check if this stripe is within the canton area 
        int isInCantonArea = (stripe < 7);
        
        if (isInCantonArea) {

            float stripeStartX = cantonX + cantonWidth;
            float stripeEndX = startX + flagWidth;
            int dronesPerStripe = (int)((stripeEndX - stripeStartX) / droneSpacing);
            for (int i = 0; i < dronesPerStripe; i++)
             {
                float droneX = stripeStartX + i * droneSpacing;
                if (droneX < stripeEndX) {  
                    drawDrone(droneX, stripeY, z, r, g, b);
                }
            }
        } else 
        {
            
            int dronesPerStripe = (int)(flagWidth / droneSpacing);
            for (int i = 0; i < dronesPerStripe; i++) {
                float droneX = startX + i * droneSpacing;
                drawDrone(droneX, stripeY, z, r, g, b);
            }
        }
    }
    
    // Draw blue canton (Union) with 50 white stars
    float blueR = 0.0f, blueG = 0.0f, blueB = 0.5f; 
    
    int cantonDronesW = (int)(cantonWidth / droneSpacing);
    int cantonDronesH = (int)(cantonHeight/ droneSpacing);
    
    // Star arrangement
    int starsPerRow[9] = {6,5, 6, 5, 6, 5, 6, 5, 6};
    
    int starGrid[cantonDronesH][cantonDronesW];
    for (int row = 0; row < cantonDronesH; row++) 
    {
        for (int col = 0; col < cantonDronesW; col++) {
            starGrid[row][col] = 0;  
        }
    }
    
    int verticalMargin =cantonDronesH / 10;  
    int availableHeight = cantonDronesH - 2* verticalMargin;
    int rowSpacing = availableHeight / 8;  
    
    int horizontalMargin = cantonDronesW/ 20;  
    int availableWidth = cantonDronesW - 2 * horizontalMargin;
    
    // Mark star positions in the grid
    for (int starRow = 0; starRow < 9;starRow++)
     {
        int starsInRow = starsPerRow[starRow];
        int droneRow = verticalMargin + starRow* rowSpacing;
        
        if (droneRow >= 0 && droneRow< cantonDronesH)
         {
            int colSpacing =availableWidth/(starsInRow + 1);
            
            int rowStartCol;
            if (starRow % 2 == 0) 
            {
                
                rowStartCol =horizontalMargin + colSpacing;
            } else {
                
                rowStartCol = horizontalMargin + colSpacing + colSpacing / 2;
            }
 
            for (int starCol = 0;starCol <starsInRow; starCol++) 
            {
                int droneCol = rowStartCol + starCol * colSpacing;
                if (droneCol >= 0 && droneCol < cantonDronesW && 
                    droneRow >= 0 && droneRow <cantonDronesH) {
                    starGrid[droneRow][droneCol] = 1;  
                }
            }
        }
    }
    
    // Draw blue field and stars
    for (int row = 0; row < cantonDronesH; row++)
     {
        for (int col = 0; col <cantonDronesW; col++) {
            float droneX = cantonX+ col* droneSpacing;
            float droneY = cantonY -row * droneSpacing;
            
            if (starGrid[row][col] == 1) 
            {
                drawDrone(droneX, droneY,z, 1.0f, 1.0f, 1.0f);  
            } else {
                drawDrone(droneX, droneY,z,blueR, blueG, blueB);  
            }
        }
    }
}

// Draw Colorado flag using drones
void drawColoradoFlag(float centerX, float centerY, float centerZ)
 {
    float droneSpacing = 0.25f;  
    
    // Flag dimensions 
    float flagHeight = 10.0f;   
    float flagWidth = flagHeight *1.8f;  
    float stripeHeight = flagHeight /3.0f;  
    
    // Start position (top-left of flag)
    float startX = centerX - flagWidth / 2.0f;
    float startY = centerY + 15.0f + flagHeight / 2.0f;  
    float z = centerZ;

    float cOuterRadius = (flagHeight * 2.0f / 3.0f)/ 2.0f;  
    float cThickness = flagHeight / 6.0f;  
    float cInnerRadius = cOuterRadius -cThickness;  
    
    // Position C at the center of the flag, centered vertically
    float cCenterX = centerX;  
    float cCenterY = centerY + 15.0f; 
    
    // Gold circle dimensions
    float goldRadius = (flagHeight / 3.0f) / 2.0f;  
    float goldCenterX = cCenterX;
    float goldCenterY = cCenterY;
   
    int dronesPerStripeHeight =(int)(stripeHeight / droneSpacing);
    int dronesPerStripeWidth =(int)(flagWidth / droneSpacing);
    
    for (int stripe = 0; stripe < 3; stripe++) 
    {
        float stripeTopY = startY - stripe * stripeHeight;
        float stripeBottomY = stripeTopY - stripeHeight;
        float r, g, b;
        
        if (stripe == 0 || stripe == 2)
         {
            r = 0.0f; g = 0.2f; b = 0.8f;  
        } 
        else 
        {
            
            r = 1.0f; g = 1.0f; b = 1.0f;  
        }
        
    
        for (int row = 0;row <=dronesPerStripeHeight; row++) 
        {
            float droneY =stripeTopY - row* droneSpacing;
            
            if (droneY < stripeBottomY) break;
            
            for (int col = 0; col <= dronesPerStripeWidth;col++) {
                float droneX = startX + col * droneSpacing;
    
                if (droneX > startX + flagWidth) break;
                
                
                float dx = droneX - cCenterX;
                float dy =droneY -cCenterY;
                float dist = sqrtf(dx * dx + dy* dy);
                
                // Check if inside C area 
                int isInCArea = 0;
                if (dist <=cOuterRadius&& dist >= cInnerRadius)
                 {
                    float angle =atan2f(dy,dx) *180.0f / PI;
                    if (!(dx > 0 && angle >= -70.0f && angle <= 70.0f)) 
                    {
                        isInCArea = 1;
                    }
                }
                
                float goldDx = droneX -goldCenterX;
                float goldDy = droneY -goldCenterY;
                float goldDist =sqrtf(goldDx * goldDx + goldDy *goldDy);
                int isInGoldArea = (goldDist <= goldRadius);
                if (!isInCArea && !isInGoldArea) {
                    drawDrone(droneX,droneY, z, r, g, b);
                }
            }
        }
    }
    float redR = 0.9f, redG = 0.1f, redB =0.1f;  
    
    int cDronesW = (int)((cOuterRadius * 2.0f) /droneSpacing);
    int cDronesH = (int)((cOuterRadius * 2.0f) / droneSpacing);
    
    for (int row = 0; row < cDronesH; row++) 
    {
        for (int col = 0; col < cDronesW; col++) 
        {
            float droneX = cCenterX - cOuterRadius+ col *droneSpacing;
            float droneY =cCenterY + cOuterRadius -row * droneSpacing;
            
            // Calculate distance from center
            float dx = droneX - cCenterX;
            float dy = droneY - cCenterY;
            float dist = sqrtf(dx*dx + dy * dy);
            
            // Check if point is inside outer circle and outside inner circle
            if (dist <= cOuterRadius && dist>= cInnerRadius)
             {
                float angle = atan2f(dy, dx) * 180.0f / PI;
                if (!(dx > 0 && angle >= -70.0f && angle <= 70.0f))
                 {
                    drawDrone(droneX, droneY, z, redR, redG, redB);
                }
            }
        }
    }
    
    // Draw the gold circle inside the C
    
    // Gold color
    float goldR = 1.0f, goldG = 0.84f, goldB = 0.0f;  
    
    // Draw gold circle
    int goldDronesW = (int)((goldRadius *2.0f)/ droneSpacing);
    int goldDronesH = (int)((goldRadius * 2.0f) / droneSpacing);
    
    for (int row = 0; row < goldDronesH; row++) {
        for (int col = 0; col < goldDronesW; col++) {
            float droneX = goldCenterX - goldRadius + col * droneSpacing;
            float droneY = goldCenterY + goldRadius - row * droneSpacing;
            float dx = droneX - goldCenterX;
            float dy = droneY - goldCenterY;
            float dist = sqrtf(dx * dx + dy * dy);
            
            // Check if point is inside the gold circle
            if (dist <= goldRadius) {
                drawDrone(droneX, droneY, z, goldR, goldG, goldB);
            }
        }
    }
}

// Draw University Logo with Text 
void drawUniversityLogoWithText(float centerX, float centerY, float centerZ) {
    float logoWidth = 60.0f;  
    float logoHeight = 20.0f; 
    float logoX = centerX - logoWidth / 2.0f;  
    float logoY = centerY + 10.0f + logoHeight / 2.0f;  
    float z = centerZ;
    float r = 1.0f, g = 0.84f, b = 0.0f;
    
    // All contour points 
    float contourPoints[][2] = {
        {0.1438f, 0.2918f},
        {0.5686f, 0.2918f},
        {0.5752f, 0.2948f},
        {0.5817f, 0.2948f},
        {0.5948f, 0.3009f},
        {0.5948f, 0.3040f},
        {0.6797f, 0.3435f},
        {0.6797f, 0.4073f},
        {0.6732f, 0.4103f},
        {0.5359f, 0.4103f},
        {0.5294f, 0.4073f},
        {0.5294f, 0.3587f},
        {0.1895f, 0.3587f},
        {0.1830f, 0.3617f},
        {0.1830f, 0.5228f},
        {0.3137f, 0.5228f},
        {0.3137f, 0.4772f},
        {0.2549f, 0.4772f},
        {0.2484f, 0.4742f},
        {0.2484f, 0.4103f},
        {0.2549f, 0.4073f},
        {0.4575f, 0.4073f},
        {0.4641f, 0.4103f},
        {0.4641f, 0.5198f},
        {0.4706f, 0.5228f},
        {0.5294f, 0.5228f},
        {0.5294f, 0.4742f},
        {0.5359f, 0.4711f},
        {0.6732f, 0.4711f},
        {0.6797f, 0.4742f},
        {0.6797f, 0.5410f},
        {0.5752f, 0.5897f},
        {0.5686f, 0.5897f},
        {0.5621f, 0.5927f},
        {0.4771f, 0.5927f},
        {0.4706f, 0.5897f},
        {0.4641f, 0.5927f},
        {0.4641f, 0.6353f},
        {0.4706f, 0.6383f},
        {0.7386f, 0.6383f},
        {0.7386f, 0.4103f},
        {0.7451f, 0.4073f},
        {0.9542f, 0.4073f},
        {0.9608f, 0.4103f},
        {0.9608f, 0.4742f},
        {0.9542f, 0.4772f},
        {0.8889f, 0.4772f},
        {0.8889f, 0.6565f},
        {0.7843f, 0.7052f},
        {0.4248f, 0.7052f},
        {0.3137f, 0.6535f},
        {0.3137f, 0.5897f},
        {0.3072f, 0.5927f},
        {0.1503f, 0.5927f},
        {0.0327f, 0.5380f},
        {0.0327f, 0.3435f}
    };
    int contourCount = 56;
    
    // Draw contour 
    float contourWidth = logoWidth * 0.10f;  
    float contourHeight = logoHeight * 0.3f;  
    float contourStartX = logoX;
    float contourStartY = logoY - logoHeight * 0.2f; 
    
    // Find min/max for all points to properly scale
    float minX = contourPoints[0][0], maxX =contourPoints[0][0];
    float minY = contourPoints[0][1], maxY = contourPoints[0][1];
    for (int i =1; i < contourCount; i++) {
        if (contourPoints[i][0] < minX) minX = contourPoints[i][0];
        if (contourPoints[i][0] >maxX) maxX = contourPoints[i][0];
        if (contourPoints[i][1] < minY) minY = contourPoints[i][1];
        if (contourPoints[i][1]> maxY) maxY = contourPoints[i][1];
    }
    
    // Convert contour points to world coordinates and connect them with lines
    float worldPoints[56][2];  
    
    for (int i = 0; i < contourCount; i++) {
        float normalizedX =(contourPoints[i][0] -minX)/(maxX - minX);
        float normalizedY = (contourPoints[i][1] - minY) / (maxY - minY);
        
        worldPoints[i][0] = contourStartX +normalizedX * contourWidth;
        worldPoints[i][1] = contourStartY - normalizedY *contourHeight; 
    }
    
    // Connect points with lines
    float droneDensity = 0.15f;  
    for (int i = 0;i < contourCount; i++)
     {
        int nextI= (i+1) % contourCount;  
        
        float x1 = worldPoints[i][0];
        float y1 = worldPoints[i][1];
        float x2 =worldPoints[nextI][0];
        float y2 = worldPoints[nextI][1];
        
        // Calculate distance
        float dx = x2 - x1;
        float dy = y2 - y1;
        float dist = sqrtf(dx* dx + dy * dy);
        int steps = (int)(dist / droneDensity);
        if (steps == 0) steps = 1;
        
        // Draw drones along the line
        for (int j =0; j <= steps; j++)
         {
            float t = (float)j / steps;
            float droneX= x1 + t * dx;
            float droneY =y1 +t * dy;
            drawDrone(droneX, droneY, z, r, g, b);
        }
    }
    
    float letterSpacing =0.4f;
    float wordSpacing = 1.2f;
    float droneSpacing = 0.25f;
    
    #define GRID_WIDTH 5
    #define GRID_HEIGHT 7
    
    // Letter patterns needed: U, N, I, V, E, R, S, T, Y, O, F, C, L, A, D, 
    int U[GRID_HEIGHT][GRID_WIDTH] = 
    {
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1}
    };
    
    // N
    int N[GRID_HEIGHT][GRID_WIDTH] = {
        {1,0,0,0,1},
        {1,1,0,0,1},
        {1,0,1,0,1},
        {1,0,0,1,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1}};
    
    // I
    int I[GRID_HEIGHT][GRID_WIDTH] = 
    {
        {1,1,1,1,1},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {1,1,1,1,1}
    };
    
    // V 
    int V[GRID_HEIGHT][GRID_WIDTH] = {
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {0,1,0,1,0},
        {0,1,0,1,0},
        {0,0,1,0,0}
    };
    
    // E 
    int E[GRID_HEIGHT][GRID_WIDTH] = 
    {
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,1}
    };
    
    // R
    int R[GRID_HEIGHT][GRID_WIDTH] = {
        {1,1,1,1,0},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,0},
        {1,0,1,0,0},
        {1,0,0,1,0},
        {1,0,0,0,1}
    };
    
    // S 
    int S[GRID_HEIGHT][GRID_WIDTH] = 
    {
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,1},
        {0,0,0,0,1},
        {0,0,0,0,1},
        {1,1,1,1,1}
    };
    
    // T 
    int T[GRID_HEIGHT][GRID_WIDTH] = 
    {
        {1,1,1,1,1},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0}
    };
    
    // Y
    int Y[GRID_HEIGHT][GRID_WIDTH] = {
        {1,0,0,0,1},
        {1,0,0,0,1},
        {0,1,0,1,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0},
        {0,0,1,0,0}
    };
    
    // O 
    int O[GRID_HEIGHT][GRID_WIDTH] =
     {
        {1,1,1,1,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1}
    };
    
    // F
    int F[GRID_HEIGHT][GRID_WIDTH] = {
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0}
    };
    
    // C
    int C[GRID_HEIGHT][GRID_WIDTH] = {
        {1,1,1,1,1},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,1}
    };
    
    // L 
    int L[GRID_HEIGHT][GRID_WIDTH] = 
    {
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,0},
        {1,1,1,1,1}
    };
    
    // A
    int A[GRID_HEIGHT][GRID_WIDTH] = {
        {0,1,1,1,0},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1}
    };
    
    // D
    int D[GRID_HEIGHT][GRID_WIDTH] =
     {
        {1,1,1,1,0},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,0}
    };
    
    // B 
    int B[GRID_HEIGHT][GRID_WIDTH] = {
        {1,1,1,1,0},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,0},
        {1,0,0,0,1},
        {1,0,0,0,1},
        {1,1,1,1,0}
    };
    
    // Start text position
    float textStartX = logoX + contourWidth + 2.0f;
    float textY = logoY - logoHeight * 0.25f;  
    float x = textStartX;
    
    // Helper function to draw a letter
    #define DRAW_LETTER(letter) \
        for (int row = 0; row < GRID_HEIGHT; row++) { \
            for (int col = 0; col < GRID_WIDTH; col++) { \
                if (letter[row][col]) { \
                    float droneX = x + col * droneSpacing; \
                    float droneY = textY - row * droneSpacing; \
                    drawDrone(droneX, droneY, z, r, g, b); \
                } \
            } \
        } \
        x += GRID_WIDTH * droneSpacing + letterSpacing;
    
    // Draw "University"
    DRAW_LETTER(U);
    DRAW_LETTER(N);
    DRAW_LETTER(I);
    DRAW_LETTER(V);
    DRAW_LETTER(E);
    DRAW_LETTER(R);
    DRAW_LETTER(S);
    DRAW_LETTER(I);
    DRAW_LETTER(T);
    DRAW_LETTER(Y);
    
    x += wordSpacing; 
    
    // Draw "of"
    DRAW_LETTER(O);
    DRAW_LETTER(F);
    
    x += wordSpacing;
    
    // Draw "colorado"
    DRAW_LETTER(C);
    DRAW_LETTER(O);
    DRAW_LETTER(L);
    DRAW_LETTER(O);
    DRAW_LETTER(R);
    DRAW_LETTER(A);
    DRAW_LETTER(D);
    DRAW_LETTER(O);
    
    x += wordSpacing; 
    
    // Draw "boulder"
    DRAW_LETTER(B);
    DRAW_LETTER(O);
    DRAW_LETTER(U);
    DRAW_LETTER(L);
    DRAW_LETTER(D);
    DRAW_LETTER(E);
    DRAW_LETTER(R);
}

// Draw CU Boulder Bison mascot using provided point coordinates
void drawBisonCU(float centerX, float centerY, float centerZ) {
    float droneSpacing = 0.25f;  
    
    // Bison dimensions
    float bisonWidth = 16.0f;
    float bisonHeight = 12.0f;
    
    // Grid dimensions
    #define BISON_GRID_WIDTH 64
    #define BISON_GRID_HEIGHT 48
    int gridWidth = BISON_GRID_WIDTH;
    int gridHeight = BISON_GRID_HEIGHT;
    
    // Start position (top-left of bison)
    float startX = centerX - bisonWidth / 2.0f;
    float startY =centerY + 15.0f +bisonHeight / 2.0f;  
    float z =centerZ;
    
    // Create grid to mark positions
    int bisonGrid[BISON_GRID_HEIGHT][BISON_GRID_WIDTH];
    for (int row = 0; row < gridHeight; row++)
     {
        for (int col = 0; col < gridWidth; col++) {
            bisonGrid[row][col] = 0;  
        }
    }
    
    // Define colors
    float goldR = 1.0f, goldG = 0.84f, goldB = 0.0f;  
    float blackR = 0.0f, blackG = 0.0f, blackB =0.0f;  
    
    float path1[][2] =
     {
        {0.2928f, 0.2500f}, {0.2890f, 0.2552f}, {0.2776f, 0.2552f}, {0.2738f, 0.2604f},
        {0.2662f, 0.2604f}, {0.2624f, 0.2656f}, {0.2548f, 0.2656f}, {0.2510f, 0.2708f},
        {0.2433f, 0.2708f}, {0.2395f, 0.2760f}, {0.2319f, 0.2760f}, {0.2281f, 0.2812f},
        {0.2243f, 0.2812f}, {0.2205f, 0.2865f}, {0.2167f, 0.2865f}, {0.2129f, 0.2917f},
        {0.2091f, 0.2917f}, {0.2015f, 0.3021f}, {0.1977f, 0.3021f}, {0.1901f, 0.3125f},
        {0.1863f, 0.3125f}, {0.1635f, 0.3438f}, {0.1065f, 0.3438f}, {0.1027f, 0.3490f},
        {0.1103f, 0.3594f}, {0.1141f, 0.3594f}, {0.1179f, 0.3646f}, {0.1217f, 0.3646f},
        {0.1293f, 0.3750f}, {0.1369f, 0.3750f}, {0.1483f, 0.3906f}, {0.1483f, 0.3958f},
        {0.1445f, 0.4010f}, {0.1445f, 0.4115f}, {0.1407f, 0.4167f}, {0.1407f, 0.4323f},
        {0.1369f, 0.4375f}, {0.1369f, 0.5208f}, {0.1407f, 0.5260f}, {0.1407f, 0.5312f},
        {0.1369f, 0.5365f}, {0.1369f, 0.5417f}, {0.1331f, 0.5469f}, {0.1255f, 0.5469f},
        {0.1217f, 0.5521f}, {0.1179f, 0.5521f}, {0.1103f, 0.5625f}, {0.1065f, 0.5625f},
        {0.0951f, 0.5781f}, {0.0951f, 0.5833f}, {0.0875f, 0.5938f}, {0.0875f, 0.5990f},
        {0.0837f, 0.6042f}, {0.0837f, 0.6146f}, {0.0798f, 0.6198f}, {0.0798f, 0.6615f},
        {0.0760f, 0.6667f}, {0.0760f, 0.6771f}, {0.0722f, 0.6823f}, {0.0722f, 0.6875f},
        {0.0646f, 0.6979f}, {0.0646f, 0.7031f}, {0.0570f, 0.7135f}, {0.0570f, 0.7188f},
        {0.0494f, 0.7292f}, {0.0494f, 0.7344f}, {0.0456f, 0.7396f}, {0.0456f, 0.7448f},
        {0.0418f, 0.7500f}, {0.0418f, 0.7604f}, {0.0380f, 0.7656f}, {0.0380f, 0.7760f},
        {0.0342f, 0.7812f}, {0.0342f, 0.7865f}, {0.0304f, 0.7917f}, {0.0304f, 0.7969f},
        {0.0266f, 0.8021f}, {0.0266f, 0.8281f}, {0.0304f, 0.8333f}, {0.0304f, 0.8490f},
        {0.0342f, 0.8542f}, {0.0342f, 0.8594f}, {0.0380f, 0.8646f}, {0.0380f, 0.8698f},
        {0.0418f, 0.8750f}, {0.0418f, 0.8802f}, {0.0456f, 0.8854f}, {0.0456f, 0.8906f},
        {0.0532f, 0.9010f}, {0.0532f, 0.9062f}, {0.0570f, 0.9115f}, {0.0570f, 0.9167f},
        {0.0646f, 0.9271f}, {0.0646f, 0.9323f}, {0.0722f, 0.9427f}, {0.0722f, 0.9479f},
        {0.0798f, 0.9583f}, {0.0837f, 0.9583f}, {0.1065f, 0.9271f}, {0.1065f, 0.9219f},
        {0.1179f, 0.9062f}, {0.1217f, 0.9062f}, {0.1407f, 0.8802f}, {0.1407f, 0.8750f},
        {0.1445f, 0.8698f}, {0.1445f, 0.8646f}, {0.1483f, 0.8594f}, {0.1483f, 0.8490f},
        {0.1521f, 0.8438f}, {0.1521f, 0.8125f}, {0.1559f, 0.8073f}, {0.1559f, 0.7448f},
        {0.1597f, 0.7396f}, {0.1597f, 0.7188f}, {0.1635f, 0.7135f}, {0.1635f, 0.7083f},
        {0.1787f, 0.6875f}, {0.1977f, 0.6875f}, {0.2015f, 0.6927f}, {0.2091f, 0.6927f},
        {0.2129f, 0.6979f}, {0.2205f, 0.6979f}, {0.2243f, 0.7031f}, {0.2281f, 0.7031f},
        {0.2319f, 0.7083f}, {0.2357f, 0.7083f}, {0.2395f, 0.7135f}, {0.2433f, 0.7135f},
        {0.2471f, 0.7188f}, {0.2586f, 0.7188f}, {0.2624f, 0.7240f}, {0.2890f, 0.7240f},
        {0.2928f, 0.7292f}, {0.3004f, 0.7292f}, {0.3042f, 0.7240f}, {0.3460f, 0.7240f},
        {0.3498f, 0.7188f}, {0.3688f, 0.7188f}, {0.3726f, 0.7135f}, {0.3802f, 0.7135f},
        {0.3840f, 0.7083f}, {0.3916f, 0.7083f}, {0.3954f, 0.7031f}, {0.3992f, 0.7031f},
        {0.4030f, 0.6979f}, {0.4068f, 0.6979f}, {0.4106f, 0.6927f}, {0.3992f, 0.6771f},
        {0.3992f, 0.6719f}, {0.3878f, 0.6562f}, {0.3878f, 0.6510f}, {0.3840f, 0.6458f},
        {0.3840f, 0.6302f}, {0.3878f, 0.6250f}, {0.3878f, 0.5938f}, {0.3916f, 0.5885f},
        {0.3916f, 0.5573f}, {0.3194f, 0.5573f}, {0.3156f, 0.5521f}, {0.3156f, 0.5469f},
        {0.2966f, 0.5208f}, {0.2966f, 0.5156f}, {0.2814f, 0.4948f}, {0.2814f, 0.4896f},
        {0.2776f, 0.4844f}, {0.2776f, 0.4531f}, {0.2814f, 0.4479f}, {0.2814f, 0.4167f},
        {0.2852f, 0.4115f}, {0.2852f, 0.3802f}, {0.2890f, 0.3750f}, {0.2890f, 0.3490f},
        {0.2928f, 0.3438f}, {0.2928f, 0.3125f}, {0.2966f, 0.3073f}, {0.2966f, 0.2760f},
        {0.3004f, 0.2708f}, {0.3004f, 0.2500f}
    };
    
    // Second path
    float path2[][2] = {
        {0.5285f, 0.0365f}, {0.5247f, 0.0417f}, {0.5057f, 0.0417f}, {0.5019f, 0.0469f},
        {0.4905f, 0.0469f}, {0.4867f, 0.0521f}, {0.4791f, 0.0521f}, {0.4753f, 0.0573f},
        {0.4677f, 0.0573f}, {0.4639f, 0.0625f}, {0.4563f, 0.0625f}, {0.4525f, 0.0677f},
        {0.4449f, 0.0677f}, {0.4411f, 0.0729f}, {0.4373f, 0.0729f}, {0.4335f, 0.0781f},
        {0.4297f, 0.0781f}, {0.4259f, 0.0833f}, {0.4183f, 0.0833f},{0.4106f, 0.0938f},
        {0.4068f, 0.0938f}, {0.4030f, 0.0990f}, {0.3992f, 0.0990f}, {0.3916f, 0.1094f},
        {0.3878f, 0.1094f},{0.3764f, 0.1250f}, {0.3726f, 0.1250f}, {0.3688f, 0.1302f},
        {0.5703f, 0.1302f}, {0.5817f, 0.1458f}, {0.5817f, 0.1510f}, {0.5894f, 0.1615f},
        {0.5894f, 0.1667f}, {0.6008f, 0.1823f}, {0.6008f, 0.1875f}, {0.6084f, 0.1979f},
        {0.6084f, 0.2031f}, {0.6122f, 0.2083f}, {0.6122f, 0.2188f}, {0.6084f, 0.2240f},
        {0.6084f, 0.2552f}, {0.6046f, 0.2604f},{0.6046f, 0.2865f}, {0.6008f, 0.2917f},
        {0.6008f, 0.2969f}, {0.5970f, 0.3021f}, {0.5323f, 0.3021f}, {0.5285f, 0.2969f},
        {0.5285f, 0.2917f}, {0.5323f, 0.2865f}, {0.5323f, 0.2552f}, {0.5361f, 0.2500f},
        {0.5361f, 0.2292f}, {0.3802f, 0.2292f}, {0.3802f, 0.2344f}, {0.3764f, 0.2396f},
        {0.3764f, 0.2708f}, {0.3726f, 0.2760f}, {0.3726f, 0.3073f}, {0.3688f, 0.3125f},
        {0.3688f, 0.3385f}, {0.3650f, 0.3438f}, {0.3650f, 0.3750f}, {0.3612f, 0.3802f},
        {0.3612f, 0.4115f}, {0.3574f, 0.4167f}, {0.3574f, 0.4479f}, {0.3536f, 0.4531f},
        {0.3536f, 0.4583f}, {0.3574f, 0.4635f}, {0.4030f, 0.4635f}, {0.4030f, 0.4531f},
        {0.4068f, 0.4479f}, {0.4068f, 0.4167f}, {0.4106f, 0.4115f}, {0.4106f, 0.3802f},
        {0.3954f, 0.3802f}, {0.3916f, 0.3750f}, {0.3916f, 0.3594f}, {0.3954f, 0.3542f},
        {0.3954f, 0.3281f}, {0.3992f, 0.3229f}, {0.3992f, 0.3073f}, {0.4068f, 0.2969f},
        {0.4905f, 0.2969f}, {0.4943f, 0.3021f}, {0.4943f, 0.3385f}, {0.4905f, 0.3438f},
        {0.4905f, 0.3698f}, {0.4867f, 0.3750f}, {0.4867f, 0.4062f}, {0.4829f, 0.4115f},
        {0.4829f, 0.4427f},{0.4791f, 0.4479f}, {0.4791f, 0.4583f}, {0.4829f, 0.4635f},
        {0.5095f, 0.4635f}, {0.5095f, 0.4583f}, {0.5133f, 0.4531f}, {0.5133f, 0.4271f},
        {0.5171f, 0.4219f}, {0.5171f, 0.3906f}, {0.5209f, 0.3854f}, {0.5209f, 0.3802f},
        {0.5247f, 0.3750f}, {0.5894f, 0.3750f}, {0.5932f, 0.3802f}, {0.5932f, 0.3958f},
        {0.5894f, 0.4010f}, {0.5894f, 0.4271f}, {0.5856f, 0.4323f}, {0.5856f, 0.4688f},
        {0.5817f, 0.4740f}, {0.5817f, 0.4844f}, {0.5437f, 0.5365f}, {0.5399f, 0.5365f},
        {0.5247f, 0.5573f}, {0.4677f, 0.5573f}, {0.4677f, 0.5833f}, {0.4639f, 0.5885f},
        {0.4639f, 0.6198f}, {0.5970f, 0.6198f}, {0.5970f, 0.5990f}, {0.6008f, 0.5938f},
        {0.6008f, 0.5625f}, {0.6046f, 0.5573f}, {0.6046f, 0.5260f}, {0.6084f, 0.5208f},
        {0.6084f, 0.4896f}, {0.6122f, 0.4844f}, {0.6122f, 0.4583f}, {0.6160f, 0.4531f},
        {0.6160f, 0.4219f}, {0.6198f, 0.4167f}, {0.6198f, 0.3906f}, {0.6236f, 0.3854f},
        {0.6236f, 0.3542f},{0.6274f, 0.3490f},{0.6274f, 0.3177f}, {0.6312f, 0.3125f},
        {0.6312f, 0.3021f}, {0.6350f, 0.2969f}, {0.7224f, 0.2969f}, {0.7262f, 0.3021f},
        {0.7262f, 0.3229f}, {0.7224f, 0.3281f}, {0.7224f, 0.3594f}, {0.7186f, 0.3646f},
        {0.7186f, 0.3750f}, {0.7148f, 0.3802f}, {0.6958f, 0.3802f}, {0.6958f, 0.4062f},
        {0.6920f, 0.4115f}, {0.6920f, 0.4427f}, {0.6882f, 0.4479f}, {0.6882f, 0.4740f},
        {0.6844f, 0.4792f}, {0.6844f, 0.5104f},{0.6806f, 0.5156f}, {0.6806f, 0.5469f},
        {0.6768f, 0.5521f}, {0.6768f, 0.5781f}, {0.6730f, 0.5833f}, {0.6730f, 0.6146f},
        {0.6692f, 0.6198f}, {0.6692f, 0.6458f}, {0.6198f, 0.7135f}, {0.6160f, 0.7135f},
        {0.6122f, 0.7188f}, {0.5361f, 0.7188f}, {0.5323f, 0.7240f}, {0.5285f, 0.7240f},
        {0.5209f, 0.7344f}, {0.5171f, 0.7344f},{0.5171f, 0.7396f}, {0.5057f, 0.7552f},
        {0.5057f, 0.7604f}, {0.5019f, 0.7656f}, {0.5019f, 0.7708f}, {0.4981f, 0.7760f},
        {0.4981f, 0.7917f}, {0.4943f, 0.7969f}, {0.4943f, 0.8177f}, {0.4905f, 0.8229f},
        {0.4905f, 0.8854f}, {0.4867f, 0.8906f}, {0.4867f, 0.8958f}, {0.4905f, 0.9010f},
        {0.4943f, 0.9010f}, {0.4981f, 0.8958f}, {0.5171f, 0.8958f}, {0.5209f, 0.8906f},
        {0.5589f, 0.8906f}, {0.5627f, 0.8854f}, {0.5741f, 0.8854f}, {0.5779f, 0.8802f},
        {0.5817f, 0.8802f}, {0.5856f, 0.8750f}, {0.5894f, 0.8750f}, {0.6236f, 0.8281f},
        {0.6274f, 0.8281f}, {0.6350f, 0.8177f}, {0.6388f, 0.8177f}, {0.6426f, 0.8125f},
        {0.6464f, 0.8125f}, {0.6502f, 0.8073f}, {0.6540f, 0.8073f}, {0.6616f, 0.7969f},
        {0.6654f, 0.7969f}, {0.6806f, 0.7760f}, {0.6844f, 0.7760f}, {0.6958f, 0.7604f},
        {0.6958f, 0.7552f}, {0.7148f, 0.7292f}, {0.7148f, 0.7240f}, {0.7262f, 0.7083f},
        {0.7300f, 0.7083f},{0.7414f, 0.7240f}, {0.7414f, 0.7292f}, {0.7452f, 0.7344f},
        {0.7452f, 0.7396f}, {0.7605f, 0.7604f}, {0.7719f, 0.7604f}, {0.7757f, 0.7552f},
        {0.7795f, 0.7552f}, {0.7871f, 0.7448f}, {0.7909f, 0.7448f}, {0.7947f, 0.7396f},
        {0.7985f, 0.7396f}, {0.8023f, 0.7344f},{0.8061f, 0.7344f}, {0.8099f, 0.7292f},
        {0.8251f, 0.7292f}, {0.8555f, 0.6875f}, {0.8593f, 0.6875f},{0.9049f, 0.6250f},
        {0.9049f, 0.6198f}, {0.9316f, 0.5833f}, {0.9316f, 0.5781f}, {0.9430f, 0.5625f},
        {0.9430f, 0.5573f}, {0.9506f, 0.5469f}, {0.9506f, 0.5417f}, {0.9582f, 0.5312f},
        {0.9582f, 0.5208f}, {0.9620f, 0.5156f}, {0.9620f, 0.5052f}, {0.9658f, 0.5000f},
        {0.9658f, 0.4792f},{0.9696f, 0.4740f}, {0.9696f, 0.4167f}, {0.9658f, 0.4115f},
        {0.9658f, 0.3802f}, {0.9620f, 0.3750f}, {0.9620f, 0.3646f}, {0.9582f, 0.3594f},
        {0.9582f, 0.3542f}, {0.9544f, 0.3490f}, {0.9544f, 0.3438f}, {0.9506f, 0.3385f},
        {0.9506f, 0.3333f}, {0.9430f, 0.3229f}, {0.9430f, 0.3177f}, {0.9354f, 0.3073f},
        {0.9354f, 0.3021f}, {0.9240f, 0.2865f}, {0.9240f, 0.2812f}, {0.9125f, 0.2656f},
        {0.9087f, 0.2656f},{0.8973f, 0.2500f}, {0.8935f, 0.2500f},{0.8897f, 0.2448f},
        {0.8859f, 0.2448f}, {0.8821f, 0.2396f}, {0.8783f, 0.2396f}, {0.8745f, 0.2344f},
        {0.8707f, 0.2344f}, {0.8669f, 0.2292f}, {0.8631f, 0.2292f}, {0.8593f, 0.2240f},
        {0.8517f, 0.2240f}, {0.8479f, 0.2188f}, {0.8403f, 0.2188f}, {0.8365f, 0.2135f},
        {0.8213f, 0.2135f}, {0.8175f, 0.2083f}, {0.7795f, 0.2083f}, {0.7757f, 0.2031f},
        {0.7719f, 0.2031f}, {0.7567f, 0.1823f},{0.7567f, 0.1771f}, {0.7490f, 0.1667f},
        {0.7490f, 0.1615f}, {0.7338f, 0.1406f}, {0.7338f, 0.1354f}, {0.7262f, 0.1250f},
        {0.7224f, 0.1250f},{0.7034f, 0.0990f}, {0.6996f, 0.0990f}, {0.6882f, 0.0833f},
        {0.6844f, 0.0833f}, {0.6806f, 0.0781f}, {0.6768f, 0.0781f}, {0.6730f, 0.0729f},
        {0.6692f, 0.0729f}, {0.6654f, 0.0677f}, {0.6616f, 0.0677f}, {0.6578f, 0.0625f},
        {0.6540f, 0.0625f}, {0.6502f, 0.0573f}, {0.6426f, 0.0573f}, {0.6388f, 0.0521f},
        {0.6274f, 0.0521f}, {0.6236f, 0.0469f}, {0.6122f, 0.0469f},{0.6084f, 0.0417f},
        {0.5894f, 0.0417f},{0.5856f, 0.0365f}
    };
    
    // Third path 
    float path3[][2] = {
        {0.8517f, 0.3594f}, {0.8555f, 0.3542f}, {0.8593f, 0.3542f}, {0.8631f, 0.3594f},
        {0.8631f, 0.3646f},{0.8555f, 0.3750f}, {0.8555f, 0.3854f}, {0.8479f, 0.3958f},
        {0.8479f, 0.4062f}, {0.8441f, 0.4115f}, {0.8441f, 0.4167f},{0.8403f, 0.4219f},
        {0.8403f, 0.4271f}, {0.8365f, 0.4323f}, {0.8365f, 0.4427f}, {0.8327f, 0.4479f},
        {0.8327f, 0.4635f},{0.8289f, 0.4688f}, {0.8289f, 0.4844f}, {0.8251f, 0.4896f},
        {0.8251f, 0.4948f}, {0.8213f, 0.5000f}, {0.8213f, 0.5052f}, {0.8175f, 0.5104f},
        {0.8137f, 0.5104f}, {0.8099f, 0.5156f}, {0.8061f, 0.5156f}, {0.8023f, 0.5208f},
        {0.7985f, 0.5208f}, {0.7947f, 0.5156f},{0.7909f, 0.5156f}, {0.7757f, 0.4948f},
        {0.7757f, 0.4688f}, {0.7795f, 0.4635f}, {0.7795f, 0.4531f}, {0.7833f, 0.4479f},
        {0.7833f, 0.4427f}, {0.7871f, 0.4375f}, {0.7871f, 0.4323f}, {0.7947f, 0.4219f},
        {0.7947f, 0.4167f}, {0.8137f, 0.3906f}, {0.8175f, 0.3906f}, {0.8289f, 0.3750f},
        {0.8327f, 0.3750f}, {0.8403f, 0.3646f}, {0.8441f, 0.3646f}, {0.8479f, 0.3594f}
    };
    
    int path1Size = sizeof(path1) / sizeof(path1[0]);
    for (int i = 0; i < path1Size; i++) {
        int col = (int)(path1[i][0] * gridWidth);
        int row = (int)(path1[i][1] * gridHeight);  
        if (col >= 0 && col < gridWidth && row >= 0 && row < gridHeight) {
            bisonGrid[row][col] = 2; 
        }
        
        // Draw line to next point
        if (i < path1Size - 1) {
            int nextCol = (int)(path1[i+1][0] * gridWidth);
            int nextRow = (int)(path1[i+1][1] * gridHeight);
            
            // Bresenham's line algorithm
            int dx = abs(nextCol - col);
            int dy = abs(nextRow - row);
            int sx = (col < nextCol) ? 1 : -1;
            int sy = (row < nextRow) ? 1 : -1;
            int err = dx - dy;
            
            int x = col, y = row;
            while (1) {
                if (x >= 0 && x < gridWidth && y>= 0 && y <gridHeight) {
                    bisonGrid[y][x] = 2;
                }
                
                if (x == nextCol &&y == nextRow) break;
                
                int e2 = 2 * err;
                if (e2 > -dy) {
                    err -= dy;
                    x += sx;
                }
                if (e2 < dx) {
                    err += dx;
                    y += sy;
                }
            }
        }
    }
    
    int path2Size =sizeof(path2) / sizeof(path2[0]);
    for (int i = 0; i < path2Size; i++) {
        int col = (int)(path2[i][0] * gridWidth);
        int row = (int)(path2[i][1] * gridHeight);  
        if (col >= 0 && col < gridWidth && row >= 0 && row < gridHeight) {
            bisonGrid[row][col] = 2;  
        }
        
        // Draw line to next point
        if (i < path2Size - 1) {
            int nextCol = (int)(path2[i+1][0] * gridWidth);
            int nextRow = (int)(path2[i+1][1] * gridHeight);
            
            // Bresenham's line algorithm
            int dx = abs(nextCol - col);
            int dy = abs(nextRow - row);
            int sx = (col < nextCol) ? 1 : -1;
            int sy = (row < nextRow) ? 1 : -1;
            int err = dx - dy;
            
            int x = col, y = row;
            while (1) {
                if (x >= 0 && x < gridWidth && y >= 0 && y < gridHeight) {
                    bisonGrid[y][x] = 2;  
                }
                
                if (x == nextCol && y == nextRow) break;
                
                int e2 =2 * err;
                if (e2 > -dy) {
                    err -= dy;
                    x += sx;
                }
                if (e2 < dx) {
                    err += dx;
                    y += sy;
                }
            }
        }
    }
    
    int path3Size = sizeof(path3) / sizeof(path3[0]);
    for (int i = 0; i < path3Size; i++) {
        int col = (int)(path3[i][0] * gridWidth);
        int row =(int)(path3[i][1] * gridHeight);  
        if (col >= 0 && col < gridWidth && row >= 0 && row < gridHeight) {
            bisonGrid[row][col] = 1;  
        }
        
        // Draw line to next point
        if (i < path3Size - 1) {
            int nextCol = (int)(path3[i+1][0] * gridWidth);
            int nextRow = (int)(path3[i+1][1] *gridHeight);
            
            // Bresenham's line algorithm
            int dx = abs(nextCol - col);
            int dy = abs(nextRow - row);
            int sx = (col < nextCol) ? 1 : -1;
            int sy = (row < nextRow) ? 1 : -1;
            int err = dx - dy;
            
            int x = col, y = row;
            while (1) {
                if (x >= 0 && x < gridWidth &&y >= 0 && y < gridHeight) {
                    bisonGrid[y][x] = 1; 
                }
                
                if (x == nextCol && y == nextRow) break;
                
                int e2 = 2 * err;
                if (e2 > -dy) {
                    err -= dy;
                    x += sx;
                }
                if (e2 < dx) {
                    err += dx;
                    y += sy;
                }
            }
        }
    }
    
    
    // Draw bison
    for (int row = 0; row < gridHeight; row++) {
        for (int col = 0; col < gridWidth; col++) {
            if (bisonGrid[row][col] > 0) {
                float droneX = startX + col * droneSpacing;
                float droneY = startY - row* droneSpacing;
                
                if (bisonGrid[row][col] == 1) {
                    drawDrone(droneX, droneY, z, 1.0f, 1.0f, 1.0f);  
                } else if (bisonGrid[row][col] == 2) {
                    drawDrone(droneX, droneY, z, goldR, goldG, goldB);  
                } else if (bisonGrid[row][col] == 3) {
                    drawDrone(droneX, droneY, z, blackR, blackG, blackB);  
                }
            }
        }
    }
}

// Load professor contours 
int loadProfessorContours(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open %s\n", filename);
        return 0;
    }
    
    char line[256];
    int currentContour = -1;
    professorContourCount = 0;
    
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Contour ", 8) == 0) {
            currentContour++;
            if (currentContour >= MAX_CONTOURS) {
                printf("Warning: Too many contours, max is %d\n", MAX_CONTOURS);
                break;
            }
            professorContours[currentContour].pointCount = 0;
            professorContourCount = currentContour + 1;
        }
        else if (line[0] == '(' && currentContour >= 0) 
        {
            float x, y;
            if (sscanf(line, "(%f, %f)", &x, &y) == 2) {
                int pointIdx = professorContours[currentContour].pointCount;
                if (pointIdx < MAX_POINTS_PER_CONTOUR) 
                {
                    professorContours[currentContour].points[pointIdx][0] = x;
                    professorContours[currentContour].points[pointIdx][1] = y;
                    professorContours[currentContour].pointCount++;
                }
            }
        }
    }
    
    fclose(file);
    printf("Loaded %d contours from %s\n", professorContourCount, filename);
    return 1;
}

//professor 
void drawProfessorContours(float centerX, float centerY, float centerZ) {

    if (!professorDataLoaded) {
        if (loadProfessorContours("professor.txt")) {
            professorDataLoaded = 1;
        } else {
            return;
        }
    }
  
    float r = 1.0f, g = 0.84f, b = 0.0f;
    
    // Calculate bounding box of all contours
    float minX = 1.0f, maxX = 0.0f;
    float minY = 1.0f, maxY = 0.0f;
    
    for (int c = 0; c < professorContourCount; c++) {
        for (int p = 0; p < professorContours[c].pointCount; p++) {
            float x = professorContours[c].points[p][0];
            float y = professorContours[c].points[p][1];
            if (x < minX) minX = x;
            if (x > maxX) maxX = x;
            if (y < minY) minY = y;
            if (y > maxY) maxY = y;
        }
    }
    
    // Scale and position the contours
    float showWidth = 20.0f;
    float showHeight = 15.0f;
    float verticalOffset = 15.0f;  
    float z = centerZ;
    
    // Draw each contour
    float droneDensity = 0.12f;  
    
    for (int c = 0; c < professorContourCount; c++) {
        int pointCount = professorContours[c].pointCount;
        if (pointCount < 2) continue;
        
        // Draw lines connecting points in the contour
        for (int i = 0; i < pointCount; i++) {
            int nextI = (i + 1) % pointCount;
            
            // Convert normalized coordinates to world coordinates, flipping Y
            float normalizedX1 = (professorContours[c].points[i][0] - minX) /(maxX - minX);
            float normalizedY1 = (professorContours[c].points[i][1] - minY) / (maxY - minY);
            float normalizedX2 = (professorContours[c].points[nextI][0] - minX) / (maxX - minX);
            float normalizedY2 =(professorContours[c].points[nextI][1] - minY) /(maxY - minY);
            
            float x1 = centerX - showWidth * 0.5f + normalizedX1 * showWidth;
            float y1 = centerY + verticalOffset + showHeight * 0.5f - normalizedY1 * showHeight;  
            float x2 = centerX - showWidth * 0.5f + normalizedX2 * showWidth;
            float y2 = centerY + verticalOffset + showHeight * 0.5f - normalizedY2 * showHeight; 
            
            // Calculate distance
            float dx = x2 - x1;
            float dy = y2 - y1;
            float dist = sqrtf(dx * dx + dy * dy);
            int steps = (int)(dist / droneDensity);
            if (steps == 0) steps = 1;
            
            // Draw drones along the line
            for (int j = 0; j <= steps; j++) {
                float t = (float)j / steps;
                float droneX = x1 + t * dx;
                float droneY = y1 + t * dy;
                drawDrone(droneX, droneY, z, r, g, b);
            }
        }
    }
}

// Main drone show function that routes to appropriate show
void drawDroneShow(float centerX, float centerY, float centerZ) {
    if (droneShowActive == 1)
     {
        drawGoBuffs(centerX, centerY, centerZ);
    } else if (droneShowActive == 2) 
    {
        drawAmericanFlag(centerX, centerY, centerZ);
    } else if (droneShowActive == 3) 
    {
        drawBisonCU(centerX, centerY, centerZ);
    } else if (droneShowActive == 4) 
    {
        drawColoradoFlag(centerX, centerY, centerZ);
    } else if (droneShowActive == 5) {
        drawUniversityLogoWithText(centerX, centerY, centerZ);
    } else if (droneShowActive == 6) 
    {
        drawProfessorContours(centerX, centerY, centerZ);
    }
}

void drawRing(float innerRadius, float outerRadius, float r, float g, float b) {
    glPushMatrix();
    
    float white[] = {1.0f, 1.0f, 1.0f,1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float ringColor[] = {r, g, b, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, ringColor);
    
    glColor3f(r, g, b);
    int i, j;
    for (i = 0; i < RING_SEGMENTS; i++) {
        float angle1 = 2.0f * PI* i / RING_SEGMENTS;
        float angle2 =2.0f* PI * (i + 1) / RING_SEGMENTS;       
        glBegin(GL_QUAD_STRIP);
        for (j = 0; j<= TORUS_SEGMENTS;j++) {
            float angle3 = 2.0f * PI * j / TORUS_SEGMENTS;
            float x1 = (outerRadius +innerRadius * cos(angle3)) * cos(angle1);
            float y1= (outerRadius + innerRadius * cos(angle3))* sin(angle1);
            float z1 = innerRadius * sin(angle3);
            float x2 = (outerRadius +innerRadius* cos(angle3)) * cos(angle2);
            float y2 =(outerRadius+ innerRadius *cos(angle3)) * sin(angle2);
            float z2 = innerRadius * sin(angle3);
            
            // Calculate normals 
            float nx1 = cos(angle3) * cos(angle1);
            float ny1 = cos(angle3) * sin(angle1);
            float nz1 =sin(angle3);
            float nx2= cos(angle3) * cos(angle2);
            float ny2 = cos(angle3)* sin(angle2);
            float nz2 =sin(angle3);
            
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
        }
        glEnd();
    }
    glPopMatrix();
}
void drawOlympicCauldron(float x,float y, float z) {
    glPushMatrix();
    
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float darkGray[] = {0.3f, 0.3f, 0.3f, 1.0f};
    float lightGray[] = {0.8f, 0.8f, 0.8f, 1.0f};
    float silver[] = {0.9f, 0.9f, 0.9f, 1.0f};
    float orange[] = {1.0f, 0.5f, 0.0f, 1.0f};
    float yellow[] = {1.0f, 0.8f, 0.0f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny * 2.0f);  
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR, silver);        
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION,black);
    
    // Base section with glass texture
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[12]);
    glColor3f(0.3f, 0.3f, 0.3f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, darkGray);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= 32; i++) 
    {
        float angle =2.0f * PI * i / 32;
        float radius=1.5f;
        float x1= x + radius*cos(angle);
        float z1 = z +radius* sin(angle);
        float x2 =x + (radius -0.3f) *cos(angle);
        float z2 = z + (radius- 0.3f) * sin(angle);
        
        // Calculate normals
        float nx1 =cos(angle);
        float nz1 = sin(angle);
        float ny1 = 0.3f/sqrt(0.3f*0.3f+2.0f * 2.0f);  
        float nx2 =cos(angle);
        float nz2 =sin(angle);
        float ny2 = 0.3f / sqrt(0.3f * 0.3f + 2.0f * 2.0f);
        
        // Texture coordinates 
        float u =(float)i / 32.0f * 8.0f; 
        glTexCoord2f(u, 0.0f);
        glNormal3f(nx1, ny1, nz1);
        glVertex3f(x1,y, z1);
        glTexCoord2f(u, 1.0f);  
        glNormal3f(nx2, ny2, nz2);
        glVertex3f(x2, y +2.0f,z2);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    // Middle section with glass texture
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[5]);
    glColor3f(0.8f, 0.8f, 0.8f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, lightGray);
    glBegin(GL_QUAD_STRIP);
    for (int i= 0; i<= 32; i++) {
        float angle =2.0f * PI * i / 32;
        float radius1= 1.2f;
        float radius2 = 0.8f;
        float x1 = x +radius1*cos(angle);
        float z1= z + radius1*sin(angle);
        float x2 = x + radius2*cos(angle);
        float z2 =z +radius2*sin(angle);
        
        // Calculate normals 
        float nx1 = cos(angle);
        float nz1 = sin(angle);
        float ny1 = 0.4f/sqrt(0.4f * 0.4f +1.5f * 1.5f);  
        float nx2 = cos(angle);
        float nz2 = sin(angle);
        float ny2 = 0.4f/sqrt(0.4f *0.4f + 1.5f *1.5f);
        
        // Texture coordinates 
        float u = (float)i / 32.0f * 6.0f; 
        glTexCoord2f(u, 0.0f);
        glNormal3f(nx1, ny1, nz1);
        glVertex3f(x1, y + 2.0f, z1);
        glTexCoord2f(u, 1.0f);  
        glNormal3f(nx2, ny2, nz2);
        glVertex3f(x2, y + 3.5f, z2);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    // Top rim (silver)
    glColor3f(0.9f,0.9f, 0.9f);
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE, silver);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i<= 32; i++) {
        float angle = 2.0f *PI * i / 32;
        float radius = 0.8f;
        float x1= x+ radius * cos(angle);
        float z1 = z + radius *sin(angle);

        // Vertical cylinder normals
        float nx = cos(angle);
        float nz = sin(angle);
        
        glNormal3f(nx, 0.0f, nz);
        glVertex3f(x1,y+3.5f,z1);
        glNormal3f(nx, 0.0f, nz);
        glVertex3f(x1, y+3.7f,z1);
    }
    glEnd();
    
    // Top surface 
    glColor3f(0.9f, 0.9f, 0.9f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, silver);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);  
    glVertex3f(x, y + 3.7f, z);
    for (int i = 0; i <= 32; i++) 
    {
        float angle = 2.0f * PI * i / 32;
        float radius = 0.8f;
        float x1 = x+ radius * cos(angle);
        float z1 = z + radius*sin(angle);
        glVertex3f(x1, y + 3.7f, z1);
    }
    glEnd();
    
    //flame (orange)
    glColor3f(1.0f, 0.5f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, orange);
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < 8;i++) 
    {
        float angle1 = 2.0f * PI * i / 8;
        float angle2 = 2.0f * PI*(i + 1) / 8;
        float radius = 0.3f + (i % 2) * 0.1f;
        
        float x1 = x+ radius*cos(angle1);
        float z1 = z+ radius*sin(angle1);
        float x2 = x + radius*cos(angle2);
        float z2 = z + radius*sin(angle2);
        
        // Calculate normal 
        float nx = (cos(angle1) +cos(angle2)) / 2.0f;
        float nz = (sin(angle1) + sin(angle2)) /2.0f;
        float ny = 0.8f/sqrt(0.8f * 0.8f + radius* radius);
        
        // Normalize
        float length = sqrt(nx*nx+ny*ny + nz*nz);
        if (length > 0) {
            nx/=length;
            ny/=length;
            nz/=length;
        }
        
        glNormal3f(nx,ny, nz);
        glVertex3f(x,y + 4.5f,z);
        glNormal3f(nx, ny,nz);
        glVertex3f(x1,y + 3.7f,z1);
        glNormal3f(nx, ny,nz);
        glVertex3f(x2, y +3.7f,z2);
    }
    glEnd();
    
    // flame (yellow)
    glColor3f(1.0f, 0.8f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, yellow);
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < 6; i++) {
        float angle1 = 2.0f * PI * i / 6;
        float angle2 = 2.0f * PI * (i + 1) / 6;
        float radius = 0.15f;       
        float x1= x + radius * cos(angle1);
        float z1 = z + radius * sin(angle1);
        float x2 = x + radius * cos(angle2);
        float z2 = z + radius* sin(angle2);

        // Calculate normal 
        float nx = (cos(angle1) + cos(angle2)) / 2.0f;
        float nz = (sin(angle1) + sin(angle2)) / 2.0f;
        float ny = 0.5f / sqrt(0.5f * 0.5f + radius * radius);
        
        // Normalize
        float length = sqrt(nx *nx + ny*ny + nz *nz);
        if (length > 0) {
            nx /= length;
            ny/=length;
            nz /= length;
        }
        
        glNormal3f(nx, ny, nz);
        glVertex3f(x, y+ 4.2f, z);
        glNormal3f(nx, ny, nz);
        glVertex3f(x1, y + 3.7f, z1);
        glNormal3f(nx, ny, nz);
        glVertex3f(x2, y + 3.7f,z2);
    }
    glEnd();
    
    glPopMatrix();
}
void drawOlympicRings(void) {
    glPushMatrix();
    glTranslatef(-2.0f, 1.0f, 0.0f);
    glRotatef(0.0f, 0.0f, 0.0f, 1.0f);
    glScalef(1.0f, 1.0f, 1.0f);
    drawRing(0.2f, 1.0f, 0.0f, 0.0f, 1.0f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(2.0f,1.0f,0.0f);
    glRotatef(0.0f, 0.0f, 0.0f,1.0f);
    glScalef(1.0f, 1.0f, 1.0f);
    drawRing(0.2f, 1.0f, 1.0f,1.0f, 0.0f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0f, 1.0f,0.0f);
    glRotatef(0.0f, 0.0f, 0.0f, 1.0f);
    glScalef(1.0f, 1.0f, 1.0f);
    drawRing(0.2f, 1.0f, 0.0f, 0.0f, 0.0f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(-1.0f, -1.0f, 0.0f);
    glRotatef(0.0f, 0.0f,0.0f, 1.0f);
    glScalef(1.0f, 1.0f, 1.0f);
    drawRing(0.2f, 1.0f, 0.0f, 1.0f, 0.0f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(1.0f,-1.0f, 0.0f);
    glRotatef(0.0f, 0.0f, 0.0f, 1.0f);
    glScalef(1.0f, 1.0f, 1.0f);
    drawRing(0.2f, 1.0f, 1.0f, 0.0f, 0.0f);
    glPopMatrix();
}

// Draw a hot air balloon procedurally 
void drawBalloon(float x, float y, float z)
 {
    glPushMatrix();
    glTranslatef(x, y, z);
    
    // Setup shader if enabled
    int usingShader = 0;
    if (balloonShaderMode > 0 && balloonShaderProgram > 0)
     {
        glUseProgram(balloonShaderProgram);
        usingShader = 1;
        int loc;
        
        // Time uniforms for animation
        loc = glGetUniformLocation(balloonShaderProgram, "vertexTime");
        if (loc >= 0) glUniform1f(loc, balloonVertexTime);
        
        loc = glGetUniformLocation(balloonShaderProgram, "fragmentTime");
        if (loc >= 0) glUniform1f(loc, balloonFragmentTime);

        loc = glGetUniformLocation(balloonShaderProgram, "patternType");
        if (loc >= 0) glUniform1i(loc, balloonPatternType);
        
        // Lighting parameters
        float uKa = 0.3f, uKd = 0.7f, uKs = 0.5f;  
        float uShininess = 50.0f;  
        float uSpecularColor[3] = {1.0f, 1.0f, 1.0f}; 
        
        loc = glGetUniformLocation(balloonShaderProgram, "uKa");
        if (loc >= 0) glUniform1f(loc, uKa);
        
        loc = glGetUniformLocation(balloonShaderProgram, "uKd");
        if (loc >= 0) glUniform1f(loc, uKd);
        
        loc = glGetUniformLocation(balloonShaderProgram, "uKs");
        if (loc >= 0) glUniform1f(loc, uKs);
        
        loc = glGetUniformLocation(balloonShaderProgram, "uShininess");
        if (loc >= 0) glUniform1f(loc, uShininess);
        
        loc = glGetUniformLocation(balloonShaderProgram, "uSpecularColor");
        if (loc >= 0) glUniform3fv(loc, 1, uSpecularColor);
    }
    
    // Material properties 
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float brown[] = {0.396f, 0.263f, 0.129f, 1.0f};  
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);

    float balloonHeight =8.0f;  
    float balloonMaxRadius= 3.0f;  
    float basketHeight = 1.5f;
    float basketWidth = 1.2f;
    float basketDepth =1.2f;
    float ropeLength = 2.5f; 
    
    //BALLOON 

    int envelopeRings = 40; 
    int envelopeSegments = 32;  
    float gold[] = {0.85f, 0.65f,0.13f, 1.0f};      
    float stripeColors[2][3] = {{black[0], black[1], black[2]},{0.85f, 0.65f, 0.13f}};
    float topY = balloonHeight; 
    float hemisphereRadius = balloonMaxRadius;  
    float hemisphereHeight = hemisphereRadius;  
    float hemisphereBottomY = topY - hemisphereHeight;  
    
    int hemisphereRings = 16;  
    
    // Determine top stripe color
    glColor3fv(gold); 
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, gold);

    for (int i = 0; i < hemisphereRings; i++) {
        float phi1 = (float)i / hemisphereRings * (PI / 2.0f); 
        float phi2 = (float)(i + 1) / hemisphereRings * (PI / 2.0f);
        
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= envelopeSegments; j++) {
            float theta = 2.0f * PI * j / envelopeSegments;
            float cosTheta = cos(theta);
            float sinTheta = sin(theta);
            float x1 = hemisphereRadius * sin(phi1) * cosTheta;
            float z1 = hemisphereRadius * sin(phi1) * sinTheta;
            
            float x2 = hemisphereRadius* sin(phi2) *cosTheta;
            float z2 = hemisphereRadius *sin(phi2) * sinTheta;
            float y1_surf = topY - hemisphereRadius * (1.0f - cos(phi1));
            float y2_surf = topY - hemisphereRadius * (1.0f - cos(phi2));
            float nx1 = sin(phi1)*cosTheta;
            float ny1 = cos(phi1);  
            float nz1 = sin(phi1) * sinTheta;
            
            float nx2 = sin(phi2) *cosTheta;
            float ny2 = cos(phi2);
            float nz2 = sin(phi2) * sinTheta;
            float u = (float)j / envelopeSegments;
            float v1 = (float)i / hemisphereRings *0.1f;  
            float v2 = (float)(i + 1) / hemisphereRings * 0.1f;
            
            glNormal3f(nx1, ny1, nz1);
            glTexCoord2f(u,v1);
            glVertex3f(x1, y1_surf,z1);
            
            glNormal3f(nx2, ny2, nz2);
            glTexCoord2f(u, v2);
            glVertex3f(x2, y2_surf, z2);
        }
        glEnd();
    }
    float teardropStartY = hemisphereBottomY;  
    float teardropHeight = balloonHeight -hemisphereHeight; 
    
    for (int i = 0; i < envelopeRings; i++)
     {
        float v1 = (float)i /envelopeRings; 
        float v2 = (float)(i + 1) / envelopeRings;
        
        
        float t1 = v1; 
        float t2 = v2;
        
        float radius1 = balloonMaxRadius * (1.0f - 0.75f *t1*t1 *t1) * (1.0f - 0.15f * t1);
        float radius2 = balloonMaxRadius * (1.0f - 0.75f * t2 * t2 * t2) * (1.0f - 0.15f * t2);
        if (i == 0) 
        {
            radius1 = balloonMaxRadius;  
        }
    
        if (radius1 < 0.15f) radius1 =0.15f;
        if (radius2 < 0.15f) radius2 = 0.15f;

        float y1 = teardropStartY - teardropHeight * v1;  
        float y2 = teardropStartY - teardropHeight * v2;
    
        float tCoord = v1;
        int stripeIndex = -1;
        int stripeNum = (int)(tCoord * 7.0f);  
        
        if (tCoord >= 0.7f) 
        {
            stripeIndex = 1; 
        } else {
            stripeIndex = stripeNum % 2;  
        }
        
        // Apply the stripe color
        glColor3fv(stripeColors[stripeIndex]);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, stripeColors[stripeIndex]);
        
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= envelopeSegments; j++)
         {
            float theta = 2.0f* PI *j/envelopeSegments;
            float cosTheta = cos(theta);
            float sinTheta = sin(theta);
            
            // Calculate proper normals for teardrop surface
            float px1 = radius1 *cosTheta;
            float py1 = y1;
            float pz1 = radius1* sinTheta;
            float px2 = radius2 *cosTheta;
            float py2 = y2;
            float pz2 = radius2*sinTheta;
            
            // Calculate normals: for surface of revolution, normal points outward
            float nx1 = cosTheta;
            float ny1 = 0.0f;
            float nz1 = sinTheta;
            
            float nx2 = cosTheta;
            float ny2 = 0.0f;
            float nz2 = sinTheta;
            if (i > 0 && envelopeRings >1) 
            {
                float prevV = (float)(i -1) /envelopeRings;
                float prevT = prevV;
                float prevRadius = balloonMaxRadius * (1.0f - 0.75f*prevT *prevT *prevT) * (1.0f - 0.15f * prevT);
                if (prevRadius < 0.15f) prevRadius = 0.15f;
                
                float radiusChange = radius1 - prevRadius;
                float yChange = teardropHeight / envelopeRings;
                if (yChange > 0.001f && (radiusChange > 0.001f||radiusChange < -0.001f))
                {
                    ny1 = -radiusChange /yChange * 0.2f;  
                    if (ny1 > 0.3f) ny1 =0.3f;
                    if (ny1 < -0.3f) ny1 = -0.3f;
                }
            }
            
            // Normalize the normal vector
            float len1 = sqrt(nx1 *nx1 + ny1 * ny1+ nz1 * nz1);
            if (len1 > 0.001f) {
                nx1 /=len1;
                ny1/=len1;
                nz1 /= len1;
            }
            
            float len2 = sqrt(nx2 * nx2 + ny2 * ny2 + nz2 * nz2);
            if (len2 > 0.001f) {
                nx2 /= len2;
                ny2 /= len2;
                nz2 /= len2;
            }
            
    
            float texU = (float)j / envelopeSegments;
            float texV1 = 0.1f + v1 * 0.6f;
            float texV2 = 0.1f + v2 * 0.6f;
            glNormal3f(nx1, ny1, nz1);
            glTexCoord2f(texU, texV1);  
            glVertex3f(px1, py1, pz1);
            
            glNormal3f(nx2, ny2, nz2);
            glTexCoord2f(texU, texV2);  
            glVertex3f(px2, py2, pz2);
        }
        glEnd();
    }
    float bottomRadius = balloonMaxRadius * 0.1f;  
    float bottomY = 0.0f;
    glColor3fv(gold);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, gold);

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);  
    glTexCoord2f(0.5f, 0.85f);  
    glVertex3f(0.0f, bottomY, 0.0f);  
    for (int j = envelopeSegments; j >= 0; j--) {  
        float theta = 2.0f * PI * j / envelopeSegments;
        float cosTheta = cos(theta);
        float sinTheta = sin(theta);
        float nx = cosTheta;
        float nz = sinTheta;
        float ny = -0.1f;  
        float len = sqrt(nx * nx + ny * ny + nz * nz);
        if (len > 0) {
            nx /= len;
            ny /= len;
            nz /= len;
        }
        glNormal3f(nx, ny, nz);
        float texU = 0.5f + 0.5f * cosTheta;
        float texV = 0.7f + 0.3f * (0.5f + 0.5f * sinTheta);  
        glTexCoord2f(texU, texV);
        glVertex3f(bottomRadius * cosTheta, bottomY, bottomRadius * sinTheta);
    }
    glEnd();
  
    float basketY = -ropeLength;  
    glColor3fv(brown);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, brown);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.85f); glVertex3f(-basketWidth/2, basketY, -basketDepth/2);
    glTexCoord2f(1.0f, 0.85f); glVertex3f(basketWidth/2, basketY, -basketDepth/2);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(basketWidth/2, basketY, basketDepth/2);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-basketWidth/2, basketY, basketDepth/2);
    glEnd();

    // Front
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, 0.7f); glVertex3f(-basketWidth/2, basketY, -basketDepth/2);
    glTexCoord2f(0.0f, 0.85f); glVertex3f(-basketWidth/2, basketY + basketHeight, -basketDepth/2);
    glTexCoord2f(1.0f, 0.85f); glVertex3f(basketWidth/2, basketY + basketHeight, -basketDepth/2);
    glTexCoord2f(1.0f, 0.7f); glVertex3f(basketWidth/2, basketY, -basketDepth/2);
    glEnd();
    
    // Back
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.7f); glVertex3f(-basketWidth/2, basketY, basketDepth/2);
    glTexCoord2f(1.0f, 0.7f); glVertex3f(basketWidth/2, basketY, basketDepth/2);
    glTexCoord2f(1.0f, 0.85f); glVertex3f(basketWidth/2, basketY + basketHeight, basketDepth/2);
    glTexCoord2f(0.0f, 0.85f); glVertex3f(-basketWidth/2, basketY + basketHeight, basketDepth/2);
    glEnd();
    
    // Left
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.7f); glVertex3f(-basketWidth/2, basketY, -basketDepth/2);
    glTexCoord2f(1.0f, 0.7f); glVertex3f(-basketWidth/2, basketY, basketDepth/2);
    glTexCoord2f(1.0f, 0.85f); glVertex3f(-basketWidth/2, basketY + basketHeight, basketDepth/2);
    glTexCoord2f(0.0f, 0.85f); glVertex3f(-basketWidth/2, basketY + basketHeight, -basketDepth/2);
    glEnd();
    
    // Right
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.7f); glVertex3f(basketWidth/2, basketY, -basketDepth/2);
    glTexCoord2f(0.0f, 0.85f); glVertex3f(basketWidth/2, basketY + basketHeight, -basketDepth/2);
    glTexCoord2f(1.0f, 0.85f); glVertex3f(basketWidth/2, basketY + basketHeight, basketDepth/2);
    glTexCoord2f(1.0f, 0.7f); glVertex3f(basketWidth/2, basketY, basketDepth/2);
    glEnd();
    
    // Basket top rim (map to shader t = 0.7-1.0 for brown)
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.85f); glVertex3f(-basketWidth/2, basketY + basketHeight, -basketDepth/2);
    glTexCoord2f(1.0f, 0.85f); glVertex3f(basketWidth/2, basketY + basketHeight, -basketDepth/2);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(basketWidth/2, basketY + basketHeight, basketDepth/2);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-basketWidth/2, basketY + basketHeight, basketDepth/2);
    glEnd();

    float darkBrown[] = {0.2f, 0.15f, 0.1f, 1.0f};
    glColor3fv(darkBrown);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, darkBrown);
    
    int numRopes = 8;  
    float ropeRadius = 0.02f;  
    float tBottom = 1.0f;  
    float balloonBottomRadius = balloonMaxRadius * (1.0f - 0.75f * tBottom * tBottom * tBottom) * (1.0f - 0.15f * tBottom);
    if (balloonBottomRadius < 0.15f) balloonBottomRadius = 0.15f;
    float balloonAttachY = bottomY;  
    float balloonAttachRadius = bottomRadius;  
    
    // Basket attachment points
    float basketTopY = basketY + basketHeight;
    
    for (int i = 0; i < numRopes; i++) {
        float angle = 2.0f * PI * i / numRopes;
        float cosA = cos(angle);
        float sinA = sin(angle);
        
        // Rope attachment points on balloon 
        float balloonAttachX = balloonAttachRadius * cosA;
        float balloonAttachZ =balloonAttachRadius* sinA;
        float basketAttachX = (basketWidth/2 - 0.05f) *cosA;  
        float basketAttachZ = (basketDepth/2 - 0.05f) *sinA;
        
        // Draw rope as a thin cylinder using quad strip
        int ropeSegments = 12;  
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= ropeSegments; j++) {
            float t = (float)j / ropeSegments;
            
            // Interpolate position along the rope
            float ropeX = balloonAttachX + (basketAttachX - balloonAttachX) * t;
            float ropeY =balloonAttachY +(basketTopY - balloonAttachY) * t;
            float ropeZ = balloonAttachZ + (basketAttachZ -balloonAttachZ) * t;
            
            // Calculate perpendicular vectors for rope thickness 
            // Rope direction vector
            float ropeDirX = basketAttachX - balloonAttachX;
            float ropeDirZ = basketAttachZ - balloonAttachZ;
            
            // Find a perpendicular vector 
            float perpX = -ropeDirZ * ropeRadius;
            float perpY = 0.0f;
            float perpZ = ropeDirX *ropeRadius;
            
            // Normalize perpendicular vector
            float perpLen = sqrt(perpX *perpX + perpY * perpY +perpZ *perpZ);
            if (perpLen > 0.001f) 
            {
                perpX /= perpLen;
                perpZ /= perpLen;
            } else {
                perpX = -sinA *ropeRadius;
                perpZ = cosA * ropeRadius;
            }
            
            // Calculate normal 
            float normalX = perpX;
            float normalY = 0.0f;
            float normalZ =perpZ;
            float normalLen =sqrt(normalX * normalX + normalY *normalY + normalZ * normalZ);
            if (normalLen > 0.001f) 
            {
                normalX /=normalLen;
                normalY /= normalLen;
                normalZ /= normalLen;
            }
            
            glNormal3f(normalX, normalY, normalZ);
            glVertex3f(ropeX + perpX * ropeRadius, ropeY, ropeZ + perpZ * ropeRadius);
            glVertex3f(ropeX - perpX * ropeRadius, ropeY, ropeZ - perpZ * ropeRadius);
        }
        glEnd();
    }
    
    // Cleanup shader if used
    if (usingShader) 
    {
        glUseProgram(0); 
    }
    
    glPopMatrix();
}

void drawSkyscraper(float x, float z,float width,float depth,float height, int floors) {
    glPushMatrix();
    
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float gray[] = {0.7f, 0.7f, 0.8f, 1.0f};
    float darkBlue[] = {0.1f, 0.1f, 0.3f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,shiny);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    // Enable texture for skyscraper walls
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, mode?GL_REPLACE:GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[1]);
    
    // Main building structure 
    glColor3f(0.7f, 0.7f, 0.8f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, gray);
    glBegin(GL_QUADS);
    
    // Front face
    glNormal3f(0.0f,0.0f,-1.0f);
    glTexCoord2f(0.0f,0.0f); glVertex3f(x - width/2,0.0f, z - depth/2);
    glTexCoord2f(skyscraperTextureRepeat, 0.0f);glVertex3f(x +width/2, 0.0f, z-depth/2);
    glTexCoord2f(skyscraperTextureRepeat,skyscraperTextureRepeat); glVertex3f(x+ width/2,height,z - depth/2);
    glTexCoord2f(0.0f,skyscraperTextureRepeat);glVertex3f(x -width/2,height,z -depth/2);
    
    // Back face
    glNormal3f(0.0f,0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x- width/2, 0.0f, z +depth/2);
    glTexCoord2f(0.0f,skyscraperTextureRepeat); glVertex3f(x-width/2,height, z + depth/2);
    glTexCoord2f(skyscraperTextureRepeat, skyscraperTextureRepeat);glVertex3f(x+width/2,height, z + depth/2);
    glTexCoord2f(skyscraperTextureRepeat,0.0f); glVertex3f(x +width/2, 0.0f,z+ depth/2);
    
    // Left face
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f,0.0f); glVertex3f(x - width/2, 0.0f, z - depth/2);
    glTexCoord2f(0.0f, skyscraperTextureRepeat); glVertex3f(x- width/2, height, z -depth/2);
    glTexCoord2f(skyscraperTextureRepeat, skyscraperTextureRepeat);glVertex3f(x- width/2, height,z + depth/2);
    glTexCoord2f(skyscraperTextureRepeat,0.0f); glVertex3f(x -width/2,0.0f, z + depth/2);
    
    // Right face
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f,0.0f);glVertex3f(x + width/2, 0.0f, z -depth/2);
    glTexCoord2f(skyscraperTextureRepeat, 0.0f); glVertex3f(x +width/2,0.0f, z + depth/2);
    glTexCoord2f(skyscraperTextureRepeat, skyscraperTextureRepeat);glVertex3f(x + width/2, height,z + depth/2);
    glTexCoord2f(0.0f,skyscraperTextureRepeat); glVertex3f(x+ width/2, height,z - depth/2);
    
    // Top face
    glNormal3f(0.0f, 1.0f,0.0f);
    glTexCoord2f(0.0f,0.0f); glVertex3f(x -width/2, height,z -depth/2);
    glTexCoord2f(skyscraperTextureRepeat,0.0f); glVertex3f(x+width/2,height,z- depth/2);
    glTexCoord2f(skyscraperTextureRepeat,skyscraperTextureRepeat); glVertex3f(x +width/2, height,z +depth/2);
    glTexCoord2f(0.0f,skyscraperTextureRepeat);glVertex3f(x - width/2,height,z+ depth/2);
    
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    // Windows (dark blue)
    glColor3f(0.1f, 0.1f, 0.3f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, darkBlue);
    float floorHeight = height / floors;
    float windowWidth = width *0.15f;
    float windowHeight = floorHeight*0.6f;
    
    for (int floor = 1; floor< floors; floor++)
     {
        float y = floor*floorHeight;
        for (int i = 0; i <3; i++)
         {
            float windowX = x -width/3 + i * width/3;
            glBegin(GL_QUADS);
            glNormal3f(0.0f,0.0f,-1.0f);  
            glVertex3f(windowX -windowWidth/2, y+ floorHeight*0.2f, z -depth/2-0.01f);
            glVertex3f(windowX + windowWidth/2, y+ floorHeight*0.2f, z - depth/2 - 0.01f);
            glVertex3f(windowX + windowWidth/2,y +floorHeight*0.2f +windowHeight, z - depth/2- 0.01f);
            glVertex3f(windowX- windowWidth/2, y +floorHeight*0.2f + windowHeight, z- depth/2 -0.01f);
            glEnd();
        }
        for (int i = 0; i < 3; i++) {
            float windowX = x - width/3+i *width/3;
            glBegin(GL_QUADS);
            glNormal3f(0.0f,0.0f, 1.0f);  
            glVertex3f(windowX- windowWidth/2, y+ floorHeight*0.2f,z + depth/2 + 0.01f);
            glVertex3f(windowX -windowWidth/2, y +floorHeight*0.2f +windowHeight, z +depth/2 +0.01f);
            glVertex3f(windowX+ windowWidth/2, y+ floorHeight*0.2f +windowHeight, z +depth/2+ 0.01f);
            glVertex3f(windowX +windowWidth/2, y + floorHeight*0.2f, z+ depth/2 + 0.01f);
            glEnd();
        }
    }
    
    glDisable(GL_TEXTURE_2D);
    
    glPopMatrix();
}

void drawCube(float size) {
    float half = size/2.0f;
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[]= {0.0f, 0.0f, 0.0f, 1.0f};
    float brown[] = {0.4f, 0.2f, 0.1f, 1.0f};
    float green[] ={0.2f, 0.6f, 0.2f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,white);
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,black);
    
    // Bottom face 
    glColor3f(0.4f, 0.2f, 0.1f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, brown);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);  
    glVertex3f(-half,-half, -half);
    glVertex3f(half,-half, -half);
    glVertex3f(half, -half,half);
    glVertex3f(-half, -half, half);
    glEnd();

    // Top face 
    glColor3f(0.2f, 0.6f, 0.2f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, green);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);  
    glVertex3f(-half,half,-half);
    glVertex3f(-half,half, half);
    glVertex3f(half, half,half);
    glVertex3f(half, half, -half);
    glEnd();

    // Front face
    glColor3f(0.4f,0.2f, 0.1f);
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE, brown);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);  
    glVertex3f(-half, -half, half);
    glVertex3f(half,-half,half);
    glVertex3f(half, half,half);
    glVertex3f(-half, half, half);
    glEnd();
    
    // Back face 
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);  
    glVertex3f(-half, -half, -half);
    glVertex3f(-half,half,-half);
    glVertex3f(half, half, -half);
    glVertex3f(half, -half, -half);
    glEnd();
    
    // Right face 
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f); 
    glVertex3f(half, -half, -half);
    glVertex3f(half, half, -half);
    glVertex3f(half, half,half);
    glVertex3f(half, -half, half);
    glEnd();
    
    // Left face
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);  
    glVertex3f(-half,-half,-half);
    glVertex3f(-half, -half, half);
    glVertex3f(-half, half, half);
    glVertex3f(-half,half,-half);
    glEnd();
}

void drawMountain(float centerX, float centerZ,int baseWidth, int baseDepth,int maxHeight) {   
    float cubeSize = 0.3f; 
    glPushMatrix();
    glTranslatef(centerX, 0.0f, centerZ);
    
    float white[] = {1.0f, 1.0f,1.0f, 1.0f};
    float black[] = {0.0f, 0.0f,0.0f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,white);
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION, black);   
    for (int layer=0;layer<maxHeight;layer++) {
        float currentY = 0.1f+ (layer *cubeSize);
           
        for (int x =0; x< baseWidth; x++) {
            for (int z =0; z <baseDepth; z++) {
                
                float centerX_f= baseWidth/2.0f;
                float centerZ_f =baseDepth/2.0f;    
                float xDistance =fabs(x-centerX_f) /(baseWidth / 2.0f);  
                float zDistance = fabs(z-centerZ_f) /(baseDepth / 2.0f);    
                int heightAtThisPoint = (int)(maxHeight * (1.0f - xDistance * 0.8f - zDistance * 0.3f));
                heightAtThisPoint+= (int)(sin(x * 0.3f) *cos(z * 0.4f) * 3);  
                heightAtThisPoint += (int)(sin(x * 0.1f + z * 0.1f) * 2);       
                heightAtThisPoint +=(int)(cos(x * 0.2f) * sin(z * 0.3f) * 2);  
                float distanceFromCenter =sqrt((x - centerX_f)*(x - centerX_f) +(z - centerZ_f)*(z - centerZ_f));
                float maxDistance = sqrt(centerX_f * centerX_f + centerZ_f * centerZ_f);
                if (distanceFromCenter < maxDistance * 0.3f)
                {
                    heightAtThisPoint += (int)(sin(x*0.15f)*cos(z*0.15f)*4);
                }

                heightAtThisPoint +=(int)(sin(x*0.7f+ z*0.5f)*1.5f);

                if (layer <heightAtThisPoint && layer >= 0) {
                    
                    if((x +z +layer) % 7!= 0){ 
                        glPushMatrix();
                        glTranslatef((x- baseWidth/2.0f)* cubeSize,currentY,(z -baseDepth/2.0f)*cubeSize);
                        drawCube(cubeSize);
                        glPopMatrix();
                    }
                }
            }
        }
    }
    
    glPopMatrix();
}

// Fountain structure with water animation
void drawFountain(float centerX, float centerY, float centerZ, int fountainInstance) {
    glPushMatrix();
    glTranslatef(centerX, centerY, centerZ);
    
    // Set material properties
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float stoneColor[] = {0.4f, 0.2f, 0.1f, 1.0f};
    float waterColor[] = {0.3f, 0.5f, 0.9f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    // Fountain parameters
    float outerRadius = 2.4f;
    float innerRadius = 2.0f;
    float stoneHeight = 0.5f;
    int numSides = 6;
    
    // Draw outer walls 
    glColor3f(0.4f, 0.2f, 0.1f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, stoneColor);
    glBegin(GL_QUADS);
    
    for (int i = 0; i < numSides; i++) 
    {
        float angle1 = 2.0f * PI * i/ numSides;
        float angle2 =2.0f * PI *(i + 1) / numSides;
        
        float x1Top = cosf(angle1)* outerRadius;
        float z1Top = sinf(angle1) * outerRadius;
        float x2Top = cosf(angle2) * outerRadius;
        float z2Top = sinf(angle2) *outerRadius;
        
        float x1Bot = cosf(angle1) * outerRadius;
        float z1Bot =sinf(angle1) *outerRadius;
        float x2Bot = cosf(angle2) * outerRadius;
        float z2Bot =sinf(angle2)* outerRadius;
        
        // Calculate normal for outer wall
        float dx = x2Top- x1Top;
        float dz = z2Top - z1Top;
        float len = sqrtf(dx*dx + dz*dz);
        if (len >0.001f) {
            dx /= len;
            dz /= len;
        }
        float nx = -dz;
        float nz = dx;
        
        glNormal3f(nx, 0.0f, nz);
        glVertex3f(x1Top, stoneHeight, z1Top);
        glVertex3f(x1Bot, 0.0f, z1Bot);
        glVertex3f(x2Bot, 0.0f, z2Bot);
        glVertex3f(x2Top, stoneHeight, z2Top);
    }
    
    glEnd();
    
    // Draw inner walls 
    glColor3f(0.8f, 0.5f, 0.7f);
    glBegin(GL_QUADS);
    
    for (int i = 0; i < numSides; i++) {
        float angle1 =2.0f * PI * i / numSides;
        float angle2 = 2.0f *PI * (i + 1) /numSides;
        
        float x1Outer =cosf(angle1) * outerRadius;
        float z1Outer = sinf(angle1) * outerRadius;
        float x2Outer =cosf(angle2) *outerRadius;
        float z2Outer = sinf(angle2) * outerRadius;
        
        float x1Inner =cosf(angle1) * innerRadius;
        float z1Inner = sinf(angle1) *innerRadius;
        float x2Inner = cosf(angle2) * innerRadius;
        float z2Inner = sinf(angle2)* innerRadius;
        
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(x1Inner, stoneHeight, z1Inner);
        glVertex3f(x1Outer, stoneHeight, z1Outer);
        glVertex3f(x2Outer, stoneHeight, z2Outer);
        glVertex3f(x2Inner, stoneHeight, z2Inner);
    }
    
    glEnd();
    
    // water surface 
    glColor3f(0.0f, 0.5f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, waterColor);
    glBegin(GL_POLYGON);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int i = 0; i < numSides; i++)
     {
        float angle = 2.0f * PI * i / numSides;
        float x = cosf(angle) * innerRadius;
        float z = sinf(angle) *innerRadius;
        glVertex3f(x, stoneHeight, z);
    }
    glEnd();
    
    // Draw animated water drops
    if (fountainInstance == 1) {
        drawFountainDrops(fountainVertices1);
    } else if (fountainInstance == 2) {
        drawFountainDrops(fountainVertices2);
    }
    
    glPopMatrix();
}

// Fountain animation helper functions
static float getRandomFloat(float range)
 {
    return (float)rand()/(float)RAND_MAX *range *FOUNTAIN_RANDOM_FACTOR;
}

static void getDropNewPosition(CDrop* dropArray, int index, SVertex* vertexArray, float waterHeight) {
    dropArray[index].time += 0.15f;
    
    float time = dropArray[index].time;
    float x = dropArray[index].constantSpeed.x * time;
    float y = dropArray[index].constantSpeed.y *time - dropArray[index].accFactor *time * time;
    float z = dropArray[index].constantSpeed.z * time;
    
    vertexArray[index].x = x;
    vertexArray[index].y = y + waterHeight;
    vertexArray[index].z = z;
    
    if (y < 0.0f)
     {
        dropArray[index].time = time - (int)time;
        if (dropArray[index].time > 0.0f) dropArray[index].time -= 1.0f;
    }
}

void initFountain(CDrop* dropArray, SVertex* vertexArray) {
    SVertex newSpeed;
    float dropAccFactor;
    float timeNeeded;
    float stepAngle;
    float rayAngle;
    int i, j, k;
    
    for (k = 0; k < FOUNTAIN_STEPS; k++)
     {
        for (j = 0; j < FOUNTAIN_RAYS_PER_STEP; j++) {
            for (i = 0; i < FOUNTAIN_DROPS_PER_RAY; i++) 
            {
                dropAccFactor = FOUNTAIN_ACC_FACTOR + getRandomFloat(0.0005f);
                stepAngle = FOUNTAIN_ANGLE_DEEPEST_STEP +(90.0f - FOUNTAIN_ANGLE_DEEPEST_STEP) * (float)k /(FOUNTAIN_STEPS- 1) + getRandomFloat(0.2f + 0.8f *(FOUNTAIN_STEPS -k- 1)/ (FOUNTAIN_STEPS- 1));
                
                newSpeed.x =cosf(stepAngle * PI /180.0f) *(0.2f + 0.04f * k);
                newSpeed.y = sinf(stepAngle * PI/180.0f)* (0.2f + 0.04f * k);
                rayAngle = (float)j / (float)FOUNTAIN_RAYS_PER_STEP * 360.0f;
                newSpeed.z = newSpeed.x * sinf(rayAngle * PI / 180.0f);
                newSpeed.x = newSpeed.x * cosf(rayAngle * PI / 180.0f);
                
                timeNeeded = newSpeed.y / dropAccFactor;
                
                int index = i + j * FOUNTAIN_DROPS_PER_RAY + k * FOUNTAIN_DROPS_PER_RAY * FOUNTAIN_RAYS_PER_STEP;
                dropArray[index].constantSpeed = newSpeed;
                dropArray[index].accFactor = dropAccFactor;
                dropArray[index].time = timeNeeded * i / FOUNTAIN_DROPS_PER_RAY;
            }
        }
    }
}

void updateFountainDrops(CDrop* dropArray, SVertex* vertexArray, float waterHeight) {
    int i;
    for (i = 0; i < FOUNTAIN_DROPS_COMPLETE; i++)
     {
        getDropNewPosition(dropArray, i, vertexArray, waterHeight);
    }
}

void drawFountainDrops(SVertex* vertices) {
    glColor3f(1.0f, 1.0f, 1.0f);
    glDisable(GL_LIGHTING);
    glPointSize(2.0f);
    
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, vertices);
    glDrawArrays(GL_POINTS, 0, FOUNTAIN_DROPS_COMPLETE);
    glDisableClientState(GL_VERTEX_ARRAY);
    
    if (orbitalLight) {
        glEnable(GL_LIGHTING);
    }
}

// Helper function to draw a tennis court line
void drawTennisCourtLine(float x1, float z1, float x2, float z2, float lineWidth, float lineHeight) {
    float dx = x2 - x1;
    float dz = z2 - z1;
    float length = sqrt(dx*dx + dz*dz);
    if (length < 0.001f) return;  
    
    // Perpendicular vector for line width
    float perpX = -dz / length * lineWidth;
    float perpZ = dx / length * lineWidth;
    
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(x1 + perpX, lineHeight, z1+ perpZ);
    glVertex3f(x2 +perpX, lineHeight, z2 + perpZ);
    glVertex3f(x2 - perpX, lineHeight, z2 -perpZ);
    glVertex3f(x1 - perpX,lineHeight, z1 - perpZ);
    glEnd();
}

void drawTennisCourt(float centerX, float centerZ) {
    glPushMatrix();
    glTranslatef(centerX, 0.0f, centerZ);
    
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float green[] = {0.2f, 0.6f, 0.3f, 1.0f};
    float lineColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    // Court dimensions (scaled for visualization)
    float courtLength = 12.0f;
    float courtWidth = 6.0f;
    float lineWidth = 0.1f;
    float netHeight = 1.2f;
    
    // Court surface (2D flat green surface)
    glColor3f(0.2f, 0.6f, 0.3f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, green);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-courtWidth/2, 0.01f, -courtLength/2);
    glVertex3f(courtWidth/2, 0.01f, -courtLength/2);
    glVertex3f(courtWidth/2, 0.01f, courtLength/2);
    glVertex3f(-courtWidth/2, 0.01f, courtLength/2);
    glEnd();
    
    // Tennis court markings 
    float lineHeight = 0.02f; 
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, lineColor);
    
    // BASELINES 
    drawTennisCourtLine(-courtWidth/2,courtLength/2, courtWidth/2, courtLength/2, lineWidth,lineHeight);
    // Front baseline 
    drawTennisCourtLine(-courtWidth/2, -courtLength/2, courtWidth/2,-courtLength/2, lineWidth, lineHeight);
    // SINGLES SIDELINES 
    drawTennisCourtLine(-courtWidth/2,-courtLength/2, -courtWidth/2, courtLength/2,lineWidth, lineHeight);
   
    drawTennisCourtLine(courtWidth/2, -courtLength/2, courtWidth/2, courtLength/2, lineWidth, lineHeight);
    
    // SERVICE LINES
    float serviceLineDistance = courtLength * 0.27f;  
    drawTennisCourtLine(-courtWidth/2, -serviceLineDistance, courtWidth/2, -serviceLineDistance,lineWidth, lineHeight);
    drawTennisCourtLine(-courtWidth/2, serviceLineDistance,courtWidth/2, serviceLineDistance, lineWidth, lineHeight);
    
    //  CENTER SERVICE LINE 
    drawTennisCourtLine(0.0f, 0.0f, 0.0f, -serviceLineDistance, lineWidth, lineHeight);
    drawTennisCourtLine(0.0f, 0.0f, 0.0f, serviceLineDistance, lineWidth, lineHeight);
    
    // Net posts
    float postRadius = 0.08f;
    float postBaseHeight =0.01f;  
    float postHeight =postBaseHeight + netHeight + 0.3f;
    float darkGray[] = {0.4f, 0.4f, 0.4f, 1.0f};
    glColor3f(0.4f, 0.4f, 0.4f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, darkGray);
    
    const int segments = 16;
    
    // Left net post (3D cylinder)
    glPushMatrix();
    glTranslatef(-courtWidth/2, 0.0f, 0.0f);
    // Cylindrical body
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) {
        float theta = 2.0f * PI * i / segments;
        float x = postRadius * cos(theta);
        float z = postRadius * sin(theta);
        glNormal3f(cos(theta), 0.0f, sin(theta));
        glVertex3f(x, postBaseHeight, z);
        glVertex3f(x, postHeight, z);
    }
    glEnd();
    // Top cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, postHeight, 0.0f);
    for (int i = 0; i <= segments; i++) {
        float theta = 2.0f * PI * i / segments;
        float x = postRadius * cos(theta);
        float z = postRadius * sin(theta);
        glVertex3f(x, postHeight, z);
    }
    glEnd();
    // Bottom cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.0f,postBaseHeight, 0.0f);
    for (int i = 0; i <= segments; i++)
     {
        float theta = 2.0f *PI * i / segments;
        float x = postRadius * cos(theta);
        float z =postRadius * sin(theta);
        glVertex3f(x,postBaseHeight, z);
    }
    glEnd();
    glPopMatrix();
    
    // Right net post 
    glPushMatrix();
    glTranslatef(courtWidth/2, 0.0f, 0.0f);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++)
     {
        float theta = 2.0f* PI *i /segments;
        float x = postRadius * cos(theta);
        float z =postRadius * sin(theta);
        glNormal3f(cos(theta), 0.0f,sin(theta));
        glVertex3f(x, postBaseHeight, z);
        glVertex3f(x,postHeight, z);
    }
    glEnd();
    // Top cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, postHeight,0.0f);
    for (int i = 0; i<= segments; i++) {
        float theta = 2.0f * PI * i / segments;
        float x =postRadius * cos(theta);
        float z = postRadius* sin(theta);
        glVertex3f(x, postHeight, z);
    }
    glEnd();
    // Bottom cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f,-1.0f, 0.0f);
    glVertex3f(0.0f, postBaseHeight,0.0f);
    for (int i = 0;i <= segments; i++) {
        float theta =2.0f * PI * i / segments;
        float x = postRadius* cos(theta);
        float z = postRadius *sin(theta);
        glVertex3f(x, postBaseHeight, z);
    }
    glEnd();
    glPopMatrix();
    
    // Net mesh 
    glColor3f(0.9f, 0.9f, 0.9f);
    float netColor[] = {0.9f, 0.9f, 0.9f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, netColor);
    
    int netSegmentsX = 16;  
    int netSegmentsY = 8;   
    float netWidth = courtWidth;
    float netBaseHeight = 0.01f;
    float netThickness = 0.02f;  
    
    // Draw vertical net strands 
    for (int i = 0; i <= netSegmentsX; i++) {
        float x = -netWidth/2 + (netWidth * i / netSegmentsX);
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= netSegmentsY; j++) {
            float y = netBaseHeight + (netHeight * j / netSegmentsY);
            glNormal3f(1.0f, 0.0f, 0.0f);
            glVertex3f(x - netThickness/2, y, 0.0f);
            glVertex3f(x + netThickness/2, y, 0.0f);
        }
        glEnd();
    }
    
    // Draw horizontal net strands 
    for (int i = 0; i <= netSegmentsY; i++) {
        float y = netBaseHeight + (netHeight * i / netSegmentsY);
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= netSegmentsX; j++) {
            float x = -netWidth/2 + (netWidth * j / netSegmentsX);
            glNormal3f(0.0f, 1.0f, 0.0f);
            glVertex3f(x, y - netThickness/2, 0.0f);
            glVertex3f(x, y + netThickness/2, 0.0f);
        }
        glEnd();
    }
    
    glPopMatrix();
}

void drawSteelFencing(float centerX, float centerZ, float totalWidth, float totalLength) {
    glPushMatrix();
    glTranslatef(centerX, 0.0f, centerZ);
    
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float steelGray[] = {0.5f, 0.5f, 0.55f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    float fenceHeight = 3.0f;
    float fenceThickness = 0.05f;
    float postWidth = 0.15f;
    float postSpacing = 2.5f;
    
    glColor3f(0.5f, 0.5f, 0.55f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, steelGray);
    
    // Calculate positions
    float halfWidth = totalWidth / 2.0f;
    float halfLength = totalLength / 2.0f;

    float postBaseHeight = fenceHeight / 2.0f;  
    
    int numPostsX = (int)(totalWidth / postSpacing) + 1;
    int numPostsZ = (int)(totalLength / postSpacing) + 1;
    
    // Front fence posts
    for (int i = 0; i <= numPostsX; i++) 
    {
        float x = -halfWidth + (totalWidth* i / numPostsX);
        glPushMatrix();
        glTranslatef(x, postBaseHeight,-halfLength); 
        glScalef(postWidth, fenceHeight, postWidth);
        drawCube(1.0f);
        glPopMatrix();
    }
    
    // Back fence posts
    for (int i = 0; i <= numPostsX; i++) {
        float x = -halfWidth + (totalWidth * i / numPostsX);
        glPushMatrix();
        glTranslatef(x, postBaseHeight, halfLength);  
        glScalef(postWidth, fenceHeight, postWidth);
        drawCube(1.0f);
        glPopMatrix();
    }

    // Left fence posts
    for (int i = 1; i <numPostsZ;i++) {
        float z = -halfLength + (totalLength* i /numPostsZ);
        glPushMatrix();
        glTranslatef(-halfWidth, postBaseHeight, z);
        glScalef(postWidth, fenceHeight, postWidth);
        drawCube(1.0f);
        glPopMatrix();
    }
    
    // Right fence posts
    for (int i = 1; i < numPostsZ; i++) {
        float z = -halfLength + (totalLength * i / numPostsZ);
        glPushMatrix();
        glTranslatef(halfWidth, postBaseHeight, z); 
        glScalef(postWidth, fenceHeight, postWidth);
        drawCube(1.0f);
        glPopMatrix();
    }
    
    // Draw horizontal rails between posts
    float railHeight1 = fenceHeight * 0.3f;
    float railHeight2 = fenceHeight * 0.6f;
    float railHeight3 = fenceHeight * 0.85f;
    
    // Front rail
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-halfWidth, railHeight1, -halfLength);
    glVertex3f(halfWidth, railHeight1, -halfLength);
    glVertex3f(halfWidth, railHeight1 + fenceThickness, -halfLength);
    glVertex3f(-halfWidth, railHeight1 + fenceThickness, -halfLength);
    glEnd();
    
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-halfWidth, railHeight2, -halfLength);
    glVertex3f(halfWidth, railHeight2, -halfLength);
    glVertex3f(halfWidth, railHeight2 + fenceThickness, -halfLength);
    glVertex3f(-halfWidth, railHeight2 + fenceThickness, -halfLength);
    glEnd();
    
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-halfWidth, railHeight3, -halfLength);
    glVertex3f(halfWidth, railHeight3, -halfLength);
    glVertex3f(halfWidth, railHeight3 + fenceThickness, -halfLength);
    glVertex3f(-halfWidth, railHeight3 + fenceThickness, -halfLength);
    glEnd();
    
    // Back rail
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-halfWidth, railHeight1, halfLength);
    glVertex3f(-halfWidth, railHeight1 + fenceThickness, halfLength);
    glVertex3f(halfWidth, railHeight1 + fenceThickness, halfLength);
    glVertex3f(halfWidth, railHeight1, halfLength);
    glEnd();
    
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-halfWidth, railHeight2, halfLength);
    glVertex3f(-halfWidth, railHeight2 + fenceThickness, halfLength);
    glVertex3f(halfWidth, railHeight2 + fenceThickness, halfLength);
    glVertex3f(halfWidth, railHeight2, halfLength);
    glEnd();
    
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-halfWidth, railHeight3, halfLength);
    glVertex3f(-halfWidth, railHeight3 + fenceThickness, halfLength);
    glVertex3f(halfWidth, railHeight3 + fenceThickness, halfLength);
    glVertex3f(halfWidth, railHeight3, halfLength);
    glEnd();
    
    // Left rail
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-halfWidth, railHeight1, -halfLength);
    glVertex3f(-halfWidth, railHeight1 + fenceThickness, -halfLength);
    glVertex3f(-halfWidth, railHeight1 + fenceThickness, halfLength);
    glVertex3f(-halfWidth, railHeight1, halfLength);
    glEnd();
    
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-halfWidth, railHeight2, -halfLength);
    glVertex3f(-halfWidth, railHeight2 + fenceThickness, -halfLength);
    glVertex3f(-halfWidth, railHeight2 + fenceThickness, halfLength);
    glVertex3f(-halfWidth, railHeight2, halfLength);
    glEnd();
    
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-halfWidth, railHeight3, -halfLength);
    glVertex3f(-halfWidth, railHeight3 + fenceThickness, -halfLength);
    glVertex3f(-halfWidth, railHeight3 + fenceThickness, halfLength);
    glVertex3f(-halfWidth, railHeight3, halfLength);
    glEnd();
    
    // Right rail
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(halfWidth, railHeight1, -halfLength);
    glVertex3f(halfWidth, railHeight1, halfLength);
    glVertex3f(halfWidth, railHeight1 + fenceThickness, halfLength);
    glVertex3f(halfWidth, railHeight1 + fenceThickness, -halfLength);
    glEnd();
    
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(halfWidth, railHeight2, -halfLength);
    glVertex3f(halfWidth, railHeight2, halfLength);
    glVertex3f(halfWidth, railHeight2 + fenceThickness, halfLength);
    glVertex3f(halfWidth, railHeight2 + fenceThickness, -halfLength);
    glEnd();
    
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(halfWidth, railHeight3, -halfLength);
    glVertex3f(halfWidth, railHeight3, halfLength);
    glVertex3f(halfWidth, railHeight3 + fenceThickness, halfLength);
    glVertex3f(halfWidth, railHeight3 + fenceThickness, -halfLength);
    glEnd();
    
    // Draw chain link mesh pattern
    glColor3f(0.4f, 0.4f, 0.45f);
    float meshColor[] = {0.4f, 0.4f, 0.45f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, meshColor);
    
    int meshDensity = 15;
    float meshStep = fenceHeight / meshDensity;
    
    // Front mesh
    for (int i = 0; i < meshDensity; i++) {
        float y = i * meshStep;
        glBegin(GL_LINES);
        glVertex3f(-halfWidth, y, -halfLength);
        glVertex3f(halfWidth, y, -halfLength);
        glEnd();
    }
    for (int i = 0; i <= (int)(totalWidth / 0.5f); i++) {
        float x = -halfWidth + (totalWidth *i /(int)(totalWidth /0.5f));
        glBegin(GL_LINES);
        glVertex3f(x, 0.0f, -halfLength);
        glVertex3f(x, fenceHeight,-halfLength);
        glEnd();
    }
    
    // Back mesh
    for (int i = 0; i < meshDensity; i++) {
        float y = i *meshStep;
        glBegin(GL_LINES);
        glVertex3f(-halfWidth,y, halfLength);
        glVertex3f(halfWidth, y, halfLength);
        glEnd();
    }
    for (int i = 0; i <= (int)(totalWidth / 0.5f);i++) 
    {
        float x = -halfWidth + (totalWidth * i /(int)(totalWidth / 0.5f));
        glBegin(GL_LINES);
        glVertex3f(x, 0.0f, halfLength);
        glVertex3f(x, fenceHeight, halfLength);
        glEnd();
    }
    
    // Left mesh
    for (int i = 0; i < meshDensity; i++) 
    {
        float y = i * meshStep;
        glBegin(GL_LINES);
        glVertex3f(-halfWidth, y, -halfLength);
        glVertex3f(-halfWidth, y,halfLength);
        glEnd();
    }
    for (int i = 0; i <= (int)(totalLength / 0.5f); i++)
     {
        float z = -halfLength +(totalLength* i/(int)(totalLength / 0.5f));
        glBegin(GL_LINES);
        glVertex3f(-halfWidth, 0.0f,z);
        glVertex3f(-halfWidth, fenceHeight, z);
        glEnd();
    }
    
    // Right mesh
    for (int i = 0; i <meshDensity;i++) 
    {
        float y = i *meshStep;
        glBegin(GL_LINES);
        glVertex3f(halfWidth, y,-halfLength);
        glVertex3f(halfWidth, y,halfLength);
        glEnd();
    }
    for (int i = 0; i <= (int)(totalLength/0.5f); i++) 
    {
        float z = -halfLength +(totalLength * i /(int)(totalLength / 0.5f));
        glBegin(GL_LINES);
        glVertex3f(halfWidth, 0.0f,z);
        glVertex3f(halfWidth,fenceHeight, z);
        glEnd();
    }
    
    glPopMatrix();
}

void drawTennisCourtsWithFencing(float centerX, float centerZ) {
    float courtLength = 12.0f;
    float courtWidth = 6.0f;
    float spacing = 2.0f; 
    float margin = 3.0f;
    float totalWidth = courtWidth*2 +spacing + margin * 2;
    float totalLength = courtLength + margin *2;
    
    // Draw the steel fencing around both courts
    drawSteelFencing(centerX, centerZ, totalWidth, totalLength);
    
    // Draw first tennis court 
    drawTennisCourt(centerX - (courtWidth + spacing) / 2, centerZ);
    
    // Draw second tennis court 
    drawTennisCourt(centerX + (courtWidth + spacing) / 2, centerZ);
}

void drawBasketballCourt(float centerX, float centerZ) {
    glPushMatrix();
    glTranslatef(centerX, 0.0f, centerZ);
    
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float courtOrange[] = {1.0f, 0.5f, 0.2f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    // Court dimensions
    float courtLength = 14.0f;
    float courtWidth = 8.0f;
    float hoopHeight = 3.05f;  
    
    // Court surface (orange basketball court with texture)
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[18]); 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    glColor3f(1.0f, 1.0f, 1.0f);  
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, courtOrange);
    
    float textureRepeatU = 4.0f;  
    float textureRepeatV = 7.0f;  
    
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(-courtWidth/2, 0.01f, -courtLength/2);
    glTexCoord2f(textureRepeatU, 0.0f);
    glVertex3f(courtWidth/2, 0.01f, -courtLength/2);
    glTexCoord2f(textureRepeatU, textureRepeatV);
    glVertex3f(courtWidth/2, 0.01f, courtLength/2);
    glTexCoord2f(0.0f, textureRepeatV);
    glVertex3f(-courtWidth/2, 0.01f, courtLength/2);
    glEnd();
    
    glDisable(GL_TEXTURE_2D);  
    
    // Court markings
    float lineColor[] = {1.0f, 1.0f, 1.0f, 1.0f}; 
    float lineWidth = 0.08f;
    float lineHeight = 0.02f;  
    
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, lineColor);
    
    // Draw baselines (front and back)
    drawTennisCourtLine(-courtWidth/2, -courtLength/2, courtWidth/2, -courtLength/2, lineWidth, lineHeight);
    drawTennisCourtLine(-courtWidth/2, courtLength/2, courtWidth/2, courtLength/2, lineWidth, lineHeight);
    
    // Draw sidelines (left and right)
    drawTennisCourtLine(-courtWidth/2, -courtLength/2, -courtWidth/2, courtLength/2, lineWidth, lineHeight);
    drawTennisCourtLine(courtWidth/2, -courtLength/2, courtWidth/2, courtLength/2, lineWidth, lineHeight);
    
    // Draw midcourt line (divides court in half)
    drawTennisCourtLine(-courtWidth/2, 0.0f, courtWidth/2, 0.0f, lineWidth, lineHeight);
    
    // Draw center circle
    float centerCircleRadius = 1.2f;  
    const int circleSegments = 64;
    for (int i = 0; i < circleSegments; i++) {
        float angle1 = 2.0f * PI * i / circleSegments;
        float angle2 = 2.0f * PI * (i + 1) / circleSegments;
        
        float x1 = centerCircleRadius * cos(angle1);
        float z1 = centerCircleRadius * sin(angle1);
        float x2 = centerCircleRadius * cos(angle2);
        float z2 = centerCircleRadius * sin(angle2);
        
        // Draw the circle segment as a line with width
        drawTennisCourtLine(x1, z1, x2, z2, lineWidth, lineHeight);
    }
    
    // Draw three-point lines at both ends
    float threePointRadius = 3.5f;  
    const int threePointSegments = 64;
    
    // Draw three-point line for each basket (front and back)
    for (int side = -1; side <= 1; side += 2) {
        float basketZ = side * (courtLength / 2);  
        
        float sidelineX = courtWidth / 2;
        float maxArcX = sidelineX * 0.85f;  
        float angleToArcEnd = asin(maxArcX / threePointRadius);
        
        // Draw the curved arc portion (semicircle)
        for (int i = 0; i< threePointSegments; i++) {
            
            float angle1= -angleToArcEnd + (float)i / (threePointSegments - 1) * (2.0f * angleToArcEnd);
            float angle2 =-angleToArcEnd + (float)(i + 1) / (threePointSegments - 1) * (2.0f * angleToArcEnd);
            
            // Calculate arc points in the court coordinate system
        
            float x1 = threePointRadius * sin(angle1);
            float z1 = basketZ - side * threePointRadius * cos(angle1);
            
            float x2 = threePointRadius * sin(angle2);
            float z2 = basketZ - side * threePointRadius * cos(angle2);
            
            // Draw the arc segment
            drawTennisCourtLine(x1, z1, x2, z2, lineWidth, lineHeight);
        }
        
        // Draw straight segments from arc endpoints to sidelines
        float arcEndZ = basketZ - side *threePointRadius* cos(angleToArcEnd);
        float arcEndX = threePointRadius * sin(angleToArcEnd);
        
        // Left sideline connection
        drawTennisCourtLine(-arcEndX, arcEndZ, -courtWidth/2, arcEndZ, lineWidth, lineHeight);
        
        // Right sideline connection
        drawTennisCourtLine(arcEndX, arcEndZ, courtWidth/2, arcEndZ, lineWidth, lineHeight);
    }
    
    // Draw free throw boxes 
    float freeThrowBoxWidth = 2.0f;  
    float freeThrowBoxLength = 1.8f;  
    
    // Draw free throw box for each basket 
    for (int side = -1; side <= 1; side += 2) 
    {
        float basketZ = side * (courtLength /2);  
        float baselineZ = basketZ;
        float freeThrowLineZ = basketZ -side * freeThrowBoxLength;
        drawTennisCourtLine(-freeThrowBoxWidth/2, freeThrowLineZ,freeThrowBoxWidth/2,freeThrowLineZ, lineWidth, lineHeight);
        drawTennisCourtLine(-freeThrowBoxWidth/2,baselineZ, -freeThrowBoxWidth/2, freeThrowLineZ,lineWidth,lineHeight);
        drawTennisCourtLine(freeThrowBoxWidth/2, baselineZ, freeThrowBoxWidth/2, freeThrowLineZ, lineWidth, lineHeight);
       
    }
    
    
    // Basketball hoops
    float hoopRadius =0.375f; 
    float rimThickness = 0.075f;  
    float backboardWidth = 1.8f;
    float backboardHeight =1.2f;
    float darkBlue[] = {0.0f, 0.2f, 0.4f,1.0f};
    
    // Draw hoops at both ends
    for (int side = -1;side <= 1; side += 2) 
    {
        float baselineZ = side *(courtLength/ 2);  
       
        float postRadius = 0.08f;
        float postHeight = hoopHeight + 0.3f + 0.5f;  
        float postZ = baselineZ;  
        float postX = 0.0f;   
        float postColor[] = {0.5f, 0.5f, 0.5f, 1.0f};
        glColor3f(0.5f, 0.5f, 0.5f);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, postColor);
        
        // Draw cylindrical post
        const int postSegments = 16;
        
        // Draw post sides (cylinder)
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= postSegments; i++) 
        {
            float theta = 2.0f * PI * i/postSegments;
            float x = postX +postRadius * cos(theta);
            float z = postZ + postRadius *sin(theta);
            
            // Calculate normal for lighting
            float nx = cos(theta);
            float nz = sin(theta);
            glNormal3f(nx, 0.0f, nz);
            glVertex3f(x, 0.0f, z);  
            glVertex3f(x, postHeight, z);
        }
        glEnd();
        
        // Draw post bottom cap
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(postX, 0.0f, postZ);  
        for (int i = 0; i <= postSegments; i++) {
            float theta = 2.0f * PI * i / postSegments;
            float x = postX + postRadius * cos(theta);
            float z = postZ + postRadius * sin(theta);
            glVertex3f(x, 0.0f, z);
        }
        glEnd();
        
        // Draw post top cap
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(postX, postHeight, postZ); 
        for (int i = 0; i <= postSegments; i++) 
        {
            float theta = 2.0f * PI * i / postSegments;
            float x = postX + postRadius * cos(theta);
            float z = postZ + postRadius * sin(theta);
            glVertex3f(x, postHeight, z);
        }
        glEnd();
        
        // Backboard with thickness and frame
        float backboardThickness = 0.05f;
        float frameWidth = 0.08f;
        float backboardTopY = hoopHeight + 0.3f;
        float backboardBottomY = hoopHeight - backboardHeight + 0.3f;
        float backboardZ = baselineZ;  
        
        // Draw connection bracket from post to backboard
        float bracketWidth = 0.3f;
        float bracketHeight = 0.2f;
        float connectionY = backboardBottomY + (backboardTopY - backboardBottomY) / 2.0f; 
        float bracketStartZ = postZ;
        float bracketEndZ = backboardZ;
        
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-bracketWidth/2,connectionY + bracketHeight/2, bracketStartZ);
        glVertex3f(-bracketWidth/2, connectionY+bracketHeight/2, bracketEndZ);
        glVertex3f(bracketWidth/2, connectionY + bracketHeight/2,bracketEndZ);
        glVertex3f(bracketWidth/2, connectionY +bracketHeight/2, bracketStartZ);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(-bracketWidth/2,connectionY -bracketHeight/2, bracketStartZ);
        glVertex3f(bracketWidth/2,connectionY - bracketHeight/2,bracketStartZ);
        glVertex3f(bracketWidth/2, connectionY-bracketHeight/2, bracketEndZ);
        glVertex3f(-bracketWidth/2, connectionY -bracketHeight/2, bracketEndZ);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(-bracketWidth/2, connectionY + bracketHeight/2,bracketStartZ);
        glVertex3f(-bracketWidth/2, connectionY -bracketHeight/2, bracketStartZ);
        glVertex3f(-bracketWidth/2, connectionY - bracketHeight/2, bracketEndZ);
        glVertex3f(-bracketWidth/2,connectionY + bracketHeight/2, bracketEndZ);
        
        // Right side face
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(bracketWidth/2, connectionY +bracketHeight/2,bracketStartZ);
        glVertex3f(bracketWidth/2, connectionY +bracketHeight/2, bracketEndZ);
        glVertex3f(bracketWidth/2, connectionY - bracketHeight/2,bracketEndZ);
        glVertex3f(bracketWidth/2,connectionY - bracketHeight/2,bracketStartZ);
        glEnd();
        
        float backboardZFront = backboardZ - side * backboardThickness;
        float backboardZBack =backboardZ + side * backboardThickness;
        
        // Main backboard panel 
        glColor3f(0.0f, 0.2f, 0.4f);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, darkBlue);
        
        // Front face
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, -side);
        glVertex3f(-backboardWidth/2,backboardTopY, backboardZFront);
        glVertex3f(backboardWidth/2, backboardTopY, backboardZFront);
        glVertex3f(backboardWidth/2, backboardBottomY,backboardZFront);
        glVertex3f(-backboardWidth/2,backboardBottomY, backboardZFront);
        glEnd();
        
        // Back face
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, side);
        glVertex3f(-backboardWidth/2, backboardTopY, backboardZBack);
        glVertex3f(-backboardWidth/2, backboardBottomY,backboardZBack);
        glVertex3f(backboardWidth/2,backboardBottomY, backboardZBack);
        glVertex3f(backboardWidth/2, backboardTopY, backboardZBack);
        glEnd();
        
        // Top edge
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-backboardWidth/2, backboardTopY, backboardZFront);
        glVertex3f(-backboardWidth/2, backboardTopY, backboardZBack);
        glVertex3f(backboardWidth/2, backboardTopY, backboardZBack);
        glVertex3f(backboardWidth/2, backboardTopY, backboardZFront);
        glEnd();
        
        // Bottom edge
        glBegin(GL_QUADS);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(-backboardWidth/2, backboardBottomY, backboardZFront);
        glVertex3f(backboardWidth/2, backboardBottomY, backboardZFront);
        glVertex3f(backboardWidth/2, backboardBottomY, backboardZBack);
        glVertex3f(-backboardWidth/2, backboardBottomY, backboardZBack);
        glEnd();
        
        // Left edge
        glBegin(GL_QUADS);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(-backboardWidth/2, backboardTopY, backboardZFront);
        glVertex3f(-backboardWidth/2, backboardBottomY, backboardZFront);
        glVertex3f(-backboardWidth/2, backboardBottomY,backboardZBack);
        glVertex3f(-backboardWidth/2, backboardTopY, backboardZBack);
        glEnd();
        
        // Right edge
        glBegin(GL_QUADS);
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(backboardWidth/2, backboardTopY,backboardZFront);
        glVertex3f(backboardWidth/2, backboardTopY, backboardZBack);
        glVertex3f(backboardWidth/2, backboardBottomY, backboardZBack);
        glVertex3f(backboardWidth/2, backboardBottomY, backboardZFront);
        glEnd();
        
        // White frame around the backboard
        float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
        glColor3f(1.0f, 1.0f, 1.0f);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, white);
        
        // Top frame
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-backboardWidth/2 - frameWidth, backboardTopY + frameWidth, backboardZFront);
        glVertex3f(backboardWidth/2 + frameWidth, backboardTopY + frameWidth, backboardZFront);
        glVertex3f(backboardWidth/2 + frameWidth, backboardTopY, backboardZFront);
        glVertex3f(-backboardWidth/2 - frameWidth, backboardTopY, backboardZFront);
        glEnd();
        
        // Bottom frame
        glBegin(GL_QUADS);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(-backboardWidth/2 - frameWidth,backboardBottomY, backboardZFront);
        glVertex3f(-backboardWidth/2 -frameWidth, backboardBottomY- frameWidth, backboardZFront);
        glVertex3f(backboardWidth/2 + frameWidth, backboardBottomY -frameWidth, backboardZFront);
        glVertex3f(backboardWidth/2 + frameWidth, backboardBottomY, backboardZFront);
        glEnd();
        
        // Left frame
        glBegin(GL_QUADS);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(-backboardWidth/2 - frameWidth, backboardTopY + frameWidth,backboardZFront);
        glVertex3f(-backboardWidth/2, backboardTopY +frameWidth, backboardZFront);
        glVertex3f(-backboardWidth/2, backboardBottomY - frameWidth, backboardZFront);
        glVertex3f(-backboardWidth/2 -frameWidth, backboardBottomY - frameWidth, backboardZFront);
        glEnd();
        
        // Right frame
        glBegin(GL_QUADS);
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(backboardWidth/2, backboardTopY + frameWidth, backboardZFront);
        glVertex3f(backboardWidth/2 +frameWidth, backboardTopY + frameWidth,backboardZFront);
        glVertex3f(backboardWidth/2 + frameWidth, backboardBottomY -frameWidth, backboardZFront);
        glVertex3f(backboardWidth/2, backboardBottomY - frameWidth, backboardZFront);
        glEnd();
        
        // Basket support bracket 
        float rimBracketWidth = 0.225f;  
        float rimBracketDepth = 0.45f;  
        float rimBracketZ = backboardZFront - side * 0.1f;
        
        glColor3f(1.0f, 0.84f, 0.0f);  
        float goldColor[] = {1.0f, 0.84f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, goldColor);
        
        // Draw bracket from backboard to rim
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, -side);
        glVertex3f(-rimBracketWidth/2, hoopHeight + 0.15f, rimBracketZ);  
        glVertex3f(rimBracketWidth/2, hoopHeight + 0.15f, rimBracketZ);  
        glVertex3f(rimBracketWidth/2, hoopHeight, rimBracketZ);
        glVertex3f(-rimBracketWidth/2, hoopHeight, rimBracketZ);
        
        // Top face of bracket
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-rimBracketWidth/2, hoopHeight + 0.15f, rimBracketZ); 
        glVertex3f(-rimBracketWidth/2, hoopHeight + 0.15f, rimBracketZ - side * rimBracketDepth); 
        glVertex3f(rimBracketWidth/2, hoopHeight + 0.15f, rimBracketZ - side * rimBracketDepth);  
        glVertex3f(rimBracketWidth/2, hoopHeight + 0.15f, rimBracketZ);  
        glEnd();
        
        // Rim (basket hoop)
        float rimZ = rimBracketZ - side * rimBracketDepth;
        glPushMatrix();
        glTranslatef(0.0f, hoopHeight, rimZ);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        
        const int rimSegments = 16;
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= rimSegments; i++)
         {
            float theta = 2.0f * PI * i / rimSegments;
            glNormal3f(cos(theta), sin(theta), 0.0f);
            glVertex3f(hoopRadius * cos(theta), hoopRadius * sin(theta), rimThickness/2);
            glVertex3f(hoopRadius * cos(theta), hoopRadius * sin(theta), -rimThickness/2);
        }
        glEnd();
        glPopMatrix();
        
        // Draw net hanging from the rim
        float netColor[] = {0.9f, 0.9f, 0.9f, 1.0f};  
        glColor3f(0.9f, 0.9f, 0.9f);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, netColor);
        
        float netLength = 0.6f;  
        const int netStrands = 12;  
        
        // Draw net hanging from the rim
        for (int strand = 0; strand < netStrands; strand++) 
        {
            float angle = 2.0f * PI * strand / netStrands;
            float netTopX = hoopRadius * cos(angle);
            float netTopY = hoopHeight;
            float netTopZ = rimZ + hoopRadius * sin(angle);
            glBegin(GL_LINES);
            glVertex3f(netTopX, netTopY, netTopZ);
            float netBottomX = netTopX * 0.3f;  
            float netBottomY = netTopY - netLength;
            float netBottomZ = (rimZ + (netTopZ - rimZ) * 0.3f);  
            glVertex3f(netBottomX, netBottomY, netBottomZ);
            glEnd();
        }
        
        // Draw horizontal net rings 
        for (int ring = 1; ring <= 3; ring++) {
            float ringY = hoopHeight - (netLength * ring / 4.0f);
            float ringRadius = hoopRadius *(1.0f - 0.2f * ring);
            
            glBegin(GL_LINE_LOOP);
            for (int i = 0; i < netStrands; i++) {
                float angle = 2.0f * PI * i / netStrands;
                float x = ringRadius * cos(angle);
                float y = ringY;
                float z = rimZ+ringRadius * sin(angle);
                glVertex3f(x, y, z);
            }
            glEnd();
        }
    }
    
    glPopMatrix();
}

void drawTicketBooth(void) {
    glPushMatrix();
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float brown[] = {0.6f, 0.4f, 0.2f, 1.0f};
    float blue[] = {0.1f, 0.1f, 0.6f, 1.0f};
    float yellow[] ={1.0f, 1.0f, 0.0f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    // Floor
    glColor3f(0.1f, 0.1f, 0.6f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, blue);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f); 
    glVertex3f(-1.5f, 0.0f, -1.5f);  
    glVertex3f(1.5f, 0.0f, -1.5f);   
    glVertex3f(1.5f, 0.0f, 1.5f);    
    glVertex3f(-1.5f, 0.0f, 1.5f);   
    glEnd();
    
    // Enable brick texture for walls
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[2]);
    
    // Front wall with brick texture
    glColor3f(0.6f, 0.4f, 0.2f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, brown);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);  
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.5f, 0.0f, 1.5f);  
    glTexCoord2f(1.0f, 0.0f); glVertex3f(1.5f, 0.0f, 1.5f);    
    glTexCoord2f(1.0f, 1.0f); glVertex3f(1.5f, 3.0f, 1.5f);    
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.5f, 3.0f, 1.5f);   
    glEnd();

    // Back wall with brick texture
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f,-1.0f);  
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.5f, 0.0f,-1.5f);  
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.5f,3.0f, -1.5f);  
    glTexCoord2f(1.0f, 1.0f); glVertex3f(1.5f, 3.0f, -1.5f);   
    glTexCoord2f(1.0f, 0.0f); glVertex3f(1.5f, 0.0f,-1.5f);   
    glEnd();

    // Left wall with brick texture
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);  
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.5f, 0.0f, -1.5f);  
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.5f, 0.0f, 1.5f);   
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.5f, 3.0f, 1.5f);   
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.5f, 3.0f, -1.5f);  
    glEnd();

    // Right wall with brick texture
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);  
    glTexCoord2f(0.0f, 0.0f); glVertex3f(1.5f,0.0f,-1.5f);   
    glTexCoord2f(0.0f, 1.0f); glVertex3f(1.5f, 3.0f, -1.5f);   
    glTexCoord2f(1.0f, 1.0f); glVertex3f(1.5f,3.0f, 1.5f);    
    glTexCoord2f(1.0f, 0.0f); glVertex3f(1.5f, 0.0f, 1.5f);    
    glEnd();
    
    // Disable texture after drawing walls
    glDisable(GL_TEXTURE_2D);

    // Window
    glColor3f(1.0f, 1.0f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, yellow);
    float windowEmission[] = {0.3f, 0.3f,0.0f, 1.0f};  
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION, windowEmission);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);  
    glVertex3f(-0.5f, 1.2f, 1.51f);  
    glVertex3f(0.5f, 1.2f, 1.51f);   
    glVertex3f(0.5f, 2.1f, 1.51f);   
    glVertex3f(-0.5f, 2.1f, 1.51f); 
    glEnd();
   
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);

    // Roof base
    float roofColor[4];
    switch(ticketBoothRoofColor) {
        case 0: 
            roofColor[0] = 1.0f;roofColor[1] = 1.0f;roofColor[2] = 1.0f; roofColor[3] =1.0f;
            break;
        case 1: 
            roofColor[0] = 1.0f; roofColor[1] = 0.0f; roofColor[2]=0.0f;roofColor[3] = 1.0f;
            break;
        case 2: 
            roofColor[0] = 0.0f; roofColor[1] = 0.0f;roofColor[2] = 1.0f; roofColor[3]= 1.0f;
            break;
        case 3: 
            roofColor[0]=0.0f;roofColor[1] = 1.0f; roofColor[2] = 0.0f; roofColor[3] =1.0f;
            break;
    }
    glColor3f(roofColor[0], roofColor[1], roofColor[2]);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, roofColor);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);  
    glVertex3f(-1.8f, 3.0f, -1.8f);  
    glVertex3f(1.8f, 3.0f, -1.8f);  
    glVertex3f(1.8f, 3.0f, 1.8f);   
    glVertex3f(-1.8f, 3.0f, 1.8f);  
    glEnd();

    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV , GL_TEXTURE_ENV_MODE ,GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D,texture[4]);

    // Roof triangles with texture coordinates
    glColor3f(roofColor[0], roofColor[1], roofColor[2]);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, roofColor);
    glBegin(GL_TRIANGLES);
    glNormal3f(0.0f, 0.447f, 0.894f);  
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.8f, 3.0f, 1.8f);  
    glTexCoord2f(0.5f, 1.0f); glVertex3f(0.0f,3.8f, 0.0f);     
    glTexCoord2f(1.0f, 0.0f); glVertex3f(1.8f, 3.0f, 1.8f);
    glEnd();
    
    // Back roof triangle
    glBegin(GL_TRIANGLES);
    glNormal3f(0.0f,0.447f,-0.894f);  
    glTexCoord2f(0.0f,0.0f); glVertex3f(-1.8f, 3.0f,-1.8f);
    glTexCoord2f(1.0f,0.0f); glVertex3f(1.8f,3.0f, -1.8f);
    glTexCoord2f(0.5f,1.0f); glVertex3f(0.0f, 3.8f,0.0f);     
    glEnd();
    
    // Left roof triangle
    glBegin(GL_TRIANGLES);
    glNormal3f(-0.894f, 0.447f, 0.0f);  
    glTexCoord2f(0.0f,0.0f); glVertex3f(-1.8f,3.0f,-1.8f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.8f,3.0f,1.8f);
    glTexCoord2f(0.5f,1.0f); glVertex3f(0.0f, 3.8f, 0.0f);
    glEnd();
    
    // Right roof triangle
    glBegin(GL_TRIANGLES);
    glNormal3f(0.894f, 0.447f, 0.0f);  
    glTexCoord2f(0.0f,0.0f); glVertex3f(1.8f, 3.0f, -1.8f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(1.8f,3.0f,1.8f);
    glTexCoord2f(0.5f,1.0f); glVertex3f(0.0f,3.8f, 0.0f);
    glEnd();
    
    glDisable(GL_TEXTURE_2D);
    
    glPopMatrix();
}

// Shader loading functions
char* ReadShaderText(const char* file) {
    char* buffer = NULL;
    FILE* f = fopen(file, "rt");
    if (!f) {
        printf("Error: Cannot open shader file '%s'\n", file);
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    int n = ftell(f);
    if (n < 0) {
        fclose(f);
        return NULL;
    }
    rewind(f);
    buffer = (char*)malloc(n + 1);
    if (!buffer) {
        fclose(f);
        return NULL;
    }
    size_t bytesRead = fread(buffer, 1, n, f);
    buffer[bytesRead] = 0;
    fclose(f);
    return buffer;
}

int CreateShaderProgram(GLenum type, const char* file) {
    int shader = glCreateShader(type);
    char* source = ReadShaderText(file);
    if (!source) {
        printf("Failed to read shader: %s\n", file);
        return 0;
    }
    glShaderSource(shader, 1, (const char**)&source, NULL);
    free(source);
    glCompileShader(shader);
    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[4096];
        glGetShaderInfoLog(shader, sizeof(log), NULL, log);
        printf("Shader compile error in %s:\n%s\n", file, log);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

int CreateShaderProg(const char* vertFile, const char* fragFile) {
    int prog = glCreateProgram();
    int vert = CreateShaderProgram(GL_VERTEX_SHADER, vertFile);
    int frag = CreateShaderProgram(GL_FRAGMENT_SHADER, fragFile);
    if (!vert || !frag) {
        if (vert) glDeleteShader(vert);
        if (frag) glDeleteShader(frag);
        glDeleteProgram(prog);
        return 0;
    }
    glAttachShader(prog, vert);
    glAttachShader(prog, frag);
    glLinkProgram(prog);
    GLint success = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &success);
    if (!success) {
        char log[4096];
        glGetProgramInfoLog(prog, sizeof(log), NULL, log);
        printf("Shader link error:\n%s\n", log);
        glDeleteProgram(prog);
        glDeleteShader(vert);
        glDeleteShader(frag);
        return 0;
    }
    glDeleteShader(vert);
    glDeleteShader(frag);
    return prog;
}

void LoadDumbbellShaders() {
    dumbbellShaders[1] = CreateShaderProg("wireframe.vert", "wireframe.frag");
    dumbbellShaders[2] = CreateShaderProg("cel.vert", "cel.frag");
    dumbbellShaders[3] = CreateShaderProg("gooch.vert", "gooch.frag");
    dumbbellShaders[4] = CreateShaderProg("gouraud.vert", "gouraud.frag");
    dumbbellShaders[5] = CreateShaderProg("hatching.vert", "hatching.frag");
    dumbbellShaders[6] = CreateShaderProg("checkboard.vert", "checkboard.frag");
    printf("Loaded dumbbell shaders\n");
}

void LoadBalloonShaders() {
    balloonShaderProgram = CreateShaderProg("pattern.vert", "pattern.frag");
    if (balloonShaderProgram > 0) {
        printf("Loaded balloon pattern shader\n");
    } else {
        printf("Warning: Failed to load balloon pattern shader\n");
    }
}

void SetupDumbbellShaderUniforms(int shaderMode) {
    if (shaderMode == 0) return;  
    
    int shader = dumbbellShaders[shaderMode];
    if (shader == 0) return;
    float ambient[3] = {0.3f, 0.3f, 0.3f};
    float diffuse[3] = {1.0f, 1.0f, 1.0f};
    float sceneCenterX = 0.0f;
    float sceneCenterY = 0.0f;
    float sceneCenterZ = 0.0f;
    int effectiveDistance = currentEffectiveDistance;
    
    float lightPos[3] = {
        sceneCenterX + effectiveDistance * cos(orbitalZh * PI / 180.0f),
        sceneCenterY + orbitalYlight,
        sceneCenterZ + effectiveDistance * sin(orbitalZh * PI / 180.0f)
    };
    
    int id;
    if (shaderMode == 1 || shaderMode == 2 || shaderMode == 3 || shaderMode == 4||shaderMode == 5) {
        float zeroMatrix[16] = {0.0f};
        id = glGetUniformLocation(shader, "modelViewMatrix");
        if (id >= 0) glUniformMatrix4fv(id, 1, GL_FALSE, zeroMatrix);
        id = glGetUniformLocation(shader, "projectionMatrix");
        if (id >= 0) glUniformMatrix4fv(id, 1, GL_FALSE, zeroMatrix);
    }
    
    // Material uniforms
    id = glGetUniformLocation(shader, "material_colour");
    if (id >= 0) glUniform3f(id, 0.85f, 0.85f, 0.9f);
    id = glGetUniformLocation(shader, "material_useColour");
    if (id >= 0) glUniform1i(id, 1);
    id = glGetUniformLocation(shader, "material_reflectance");
    if (id >= 0) glUniform1f(id, 0.5f);
    
    // Ambient light
    float ambientForShader[3];
    ambientForShader[0] = ambient[0];
    ambientForShader[1] = ambient[1];
    ambientForShader[2] = ambient[2];
    id = glGetUniformLocation(shader, "ambientLight");
    if (id >= 0) glUniform3fv(id, 1, ambientForShader);
    
    // Point light (for shaders that use it)
    if (shaderMode == 1 || shaderMode == 2 || shaderMode == 4 || shaderMode == 5 || shaderMode == 6) {
        id = glGetUniformLocation(shader, "pointLight_colour");
        if (id >= 0) glUniform3fv(id, 1, diffuse);
        id = glGetUniformLocation(shader, "pointLight_position");
        if (id >= 0) glUniform3fv(id, 1, lightPos);
        id = glGetUniformLocation(shader, "pointLight_intensity");
        if (id >= 0) glUniform1f(id, 1.0f);
        id = glGetUniformLocation(shader, "pointLight_att_constant");
        if (id >= 0) glUniform1f(id, 1.0f);
        id = glGetUniformLocation(shader, "pointLight_att_linear");
        if (id >= 0) glUniform1f(id, 0.09f);
        id = glGetUniformLocation(shader, "pointLight_att_exponent");
        if (id >= 0) glUniform1f(id, 0.032f);
    }
    
    // Directional light
    float lightDir[3];
    float len = sqrt(lightPos[0]*lightPos[0] + lightPos[1]*lightPos[1] + lightPos[2]*lightPos[2]);
    if (len > 0.001f) {
        lightDir[0] = lightPos[0] / len;
        lightDir[1] = lightPos[1] / len;
        lightDir[2] = lightPos[2] / len;
    } else {
        lightDir[0] = 0.5f;
        lightDir[1] = 1.0f;  
        lightDir[2] = 0.5f;
    }
    
    if (shaderMode == 1 || shaderMode == 2 || shaderMode == 3 || shaderMode == 4 || shaderMode == 5 || shaderMode == 6) {
        id = glGetUniformLocation(shader, "directionalLight_colour");
        if (id >= 0) glUniform3fv(id, 1, diffuse);
        id = glGetUniformLocation(shader, "directionalLight_direction");
        if (id >= 0) glUniform3fv(id, 1, lightDir);
        id = glGetUniformLocation(shader, "directionalLight_intensity");
        if (id >= 0) glUniform1f(id, 1.0f);
    }
    
    // Specular power (for shaders that use it)
    if (shaderMode == 2 || shaderMode == 3 || shaderMode == 4) {
        id = glGetUniformLocation(shader, "specularPower");
        if (id >= 0) glUniform1f(id, 32.0f);
    }
}

void drawDumbbell(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    
    // Setup shader if not fixed pipeline
    int barycentricLoc = -1;
    int isWireframe = 0;
    if (dumbbellShaderMode > 0 && dumbbellShaders[dumbbellShaderMode] > 0) {
        glUseProgram(dumbbellShaders[dumbbellShaderMode]);
        SetupDumbbellShaderUniforms(dumbbellShaderMode);
        if (dumbbellShaderMode == 1) {  
            isWireframe = 1;
            barycentricLoc = glGetAttribLocation(dumbbellShaders[dumbbellShaderMode], "barycentric");
        }
    }
    
    // Material properties
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float silver[] = {0.85f, 0.85f, 0.9f, 1.0f};
    float darkGray[] = {0.4f, 0.4f, 0.4f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    // Dumbbell dimensions 
    float sphereRadius = 1.5f;     
    float barRadius = 0.15f;      
    float barLength = 5.0f;       
    float leftSphereCenterX = -barLength/2.0f;  
    float rightSphereCenterX = barLength/2.0f;  
    int segments = 32;             
    int sphereSegments = 20;       
    int sphereRings = 20;          
    glColor3f(0.85f, 0.85f, 0.9f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, silver);
    
    glPushMatrix();
    
    // Draw bar cylinder from left sphere center to right sphere center
    for (int i = 0; i < segments; i++) {
        float angle1 = (float)i / segments * 2.0f * PI;
        float angle2 = (float)(i + 1) / segments * 2.0f * PI;
        
        float y1 = barRadius * cos(angle1);
        float z1 = barRadius * sin(angle1);
        float y2 = barRadius * cos(angle2);
        float z2 = barRadius * sin(angle2);
        
        // Side faces - convert to triangles for wireframe
        if (isWireframe && barycentricLoc >= 0) {
            // First triangle
            glBegin(GL_TRIANGLES);
            glNormal3f(0.0f, cos(angle1), sin(angle1));
            glTexCoord2f((float)i / segments, 0.0f);
            glVertexAttrib3f(barycentricLoc, 1.0f, 0.0f, 0.0f);
            glVertex3f(leftSphereCenterX, y1, z1);
            glTexCoord2f((float)(i + 1) / segments, 0.0f);
            glVertexAttrib3f(barycentricLoc, 0.0f, 1.0f, 0.0f);
            glVertex3f(rightSphereCenterX, y1, z1);
            glNormal3f(0.0f, cos(angle2), sin(angle2));
            glTexCoord2f((float)(i + 1) / segments, 1.0f);
            glVertexAttrib3f(barycentricLoc, 0.0f, 0.0f, 1.0f);
            glVertex3f(rightSphereCenterX, y2, z2);
            glEnd();
            // Second triangle
            glBegin(GL_TRIANGLES);
            glNormal3f(0.0f, cos(angle1), sin(angle1));
            glTexCoord2f((float)i / segments, 0.0f);
            glVertexAttrib3f(barycentricLoc, 1.0f, 0.0f, 0.0f);
            glVertex3f(leftSphereCenterX, y1, z1);
            glNormal3f(0.0f, cos(angle2), sin(angle2));
            glTexCoord2f((float)(i + 1) / segments, 1.0f);
            glVertexAttrib3f(barycentricLoc, 0.0f, 1.0f, 0.0f);
            glVertex3f(rightSphereCenterX, y2, z2);
            glTexCoord2f((float)i / segments, 1.0f);
            glVertexAttrib3f(barycentricLoc, 0.0f, 0.0f, 1.0f);
            glVertex3f(leftSphereCenterX, y2, z2);
            glEnd();
        } else {
            glBegin(GL_QUADS);
            glNormal3f(0.0f, cos(angle1), sin(angle1));
            glTexCoord2f((float)i / segments, 0.0f);
            glVertex3f(leftSphereCenterX, y1, z1);
            glTexCoord2f((float)(i + 1) / segments, 0.0f);
            glVertex3f(rightSphereCenterX, y1, z1);
            glNormal3f(0.0f, cos(angle2), sin(angle2));
            glTexCoord2f((float)(i + 1) / segments, 1.0f);
            glVertex3f(rightSphereCenterX, y2, z2);
            glTexCoord2f((float)i / segments, 1.0f);
            glVertex3f(leftSphereCenterX, y2, z2);
            glEnd();
        }
        glBegin(GL_TRIANGLES);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.5f, 0.5f);
        if (isWireframe && barycentricLoc >= 0) glVertexAttrib3f(barycentricLoc, 1.0f, 0.0f, 0.0f);
        glVertex3f(leftSphereCenterX, 0.0f, 0.0f);
        glTexCoord2f((float)i / segments, 0.0f);
        if (isWireframe && barycentricLoc >= 0) glVertexAttrib3f(barycentricLoc, 0.0f, 1.0f, 0.0f);
        glVertex3f(leftSphereCenterX, y1, z1);
        glTexCoord2f((float)(i + 1) / segments, 0.0f);
        if (isWireframe && barycentricLoc >= 0) glVertexAttrib3f(barycentricLoc, 0.0f, 0.0f, 1.0f);
        glVertex3f(leftSphereCenterX, y2, z2);
        
        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.5f, 0.5f);
        if (isWireframe && barycentricLoc >= 0) glVertexAttrib3f(barycentricLoc, 1.0f, 0.0f, 0.0f);
        glVertex3f(rightSphereCenterX, 0.0f, 0.0f);
        glTexCoord2f((float)(i + 1) / segments, 0.0f);
        if (isWireframe && barycentricLoc >= 0) glVertexAttrib3f(barycentricLoc, 0.0f, 1.0f, 0.0f);
        glVertex3f(rightSphereCenterX, y2, z2);
        glTexCoord2f((float)i / segments, 0.0f);
        if (isWireframe && barycentricLoc >= 0) glVertexAttrib3f(barycentricLoc, 0.0f, 0.0f, 1.0f);
        glVertex3f(rightSphereCenterX, y1, z1);
        glEnd();
    }
    
    glPopMatrix();
    
    // Draw left spherical weight 
    glColor3f(0.4f, 0.4f, 0.4f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, darkGray);
    glPushMatrix();
    glTranslatef(leftSphereCenterX, 0.0f, 0.0f);
    
    // Draw sphere using spherical coordinates
    for (int ph = 0; ph < sphereRings; ph++) {
        float phi1 = (float)ph / sphereRings * PI;
        float phi2 = (float)(ph + 1) / sphereRings * PI;
        
        if (isWireframe && barycentricLoc >= 0) {
            // Draw as triangles with barycentric coordinates for wireframe
            for (int th = 0; th < sphereSegments; th++) {
                float theta1 = (float)th / sphereSegments * 2.0f * PI;
                float theta2 = (float)(th + 1) / sphereSegments * 2.0f * PI;
                
                // Calculate vertices
                float x1 = sphereRadius * sin(phi1) * cos(theta1);
                float y1 = sphereRadius * cos(phi1);
                float z1 = sphereRadius * sin(phi1) * sin(theta1);
                float nx1 = x1 / sphereRadius;
                float ny1 = y1 / sphereRadius;
                float nz1 = z1 / sphereRadius;
                
                float x2 = sphereRadius * sin(phi1) * cos(theta2);
                float y2 = sphereRadius * cos(phi1);
                float z2 = sphereRadius * sin(phi1) * sin(theta2);
                float nx2 = x2 / sphereRadius;
                float ny2 = y2 / sphereRadius;
                float nz2 = z2 / sphereRadius;
                
                float x3 = sphereRadius * sin(phi2) * cos(theta1);
                float y3 = sphereRadius * cos(phi2);
                float z3 = sphereRadius * sin(phi2) * sin(theta1);
                float nx3 = x3 / sphereRadius;
                float ny3 = y3 / sphereRadius;
                float nz3 = z3 / sphereRadius;
                
                float x4 = sphereRadius * sin(phi2) * cos(theta2);
                float y4 = sphereRadius * cos(phi2);
                float z4 = sphereRadius * sin(phi2) * sin(theta2);
                float nx4 = x4 / sphereRadius;
                float ny4 = y4 / sphereRadius;
                float nz4 = z4 / sphereRadius;
                
                // First triangle
                glBegin(GL_TRIANGLES);
                glNormal3f(nx1, ny1, nz1);
                glTexCoord2f((float)th / sphereSegments, (float)ph / sphereRings);
                glVertexAttrib3f(barycentricLoc, 1.0f, 0.0f, 0.0f);
                glVertex3f(x1, y1, z1);
                glNormal3f(nx2, ny2, nz2);
                glTexCoord2f((float)(th + 1) / sphereSegments, (float)ph / sphereRings);
                glVertexAttrib3f(barycentricLoc, 0.0f, 1.0f, 0.0f);
                glVertex3f(x2, y2, z2);
                glNormal3f(nx3, ny3, nz3);
                glTexCoord2f((float)th / sphereSegments, (float)(ph + 1) / sphereRings);
                glVertexAttrib3f(barycentricLoc, 0.0f, 0.0f, 1.0f);
                glVertex3f(x3, y3, z3);
                glEnd();
                
                // Second triangle
                glBegin(GL_TRIANGLES);
                glNormal3f(nx2, ny2, nz2);
                glTexCoord2f((float)(th + 1) / sphereSegments, (float)ph / sphereRings);
                glVertexAttrib3f(barycentricLoc, 1.0f, 0.0f, 0.0f);
                glVertex3f(x2, y2, z2);
                glNormal3f(nx4, ny4, nz4);
                glTexCoord2f((float)(th + 1) / sphereSegments, (float)(ph + 1) / sphereRings);
                glVertexAttrib3f(barycentricLoc, 0.0f, 1.0f, 0.0f);
                glVertex3f(x4, y4, z4);
                glNormal3f(nx3, ny3, nz3);
                glTexCoord2f((float)th / sphereSegments, (float)(ph + 1) / sphereRings);
                glVertexAttrib3f(barycentricLoc, 0.0f, 0.0f, 1.0f);
                glVertex3f(x3, y3, z3);
                glEnd();
            }
        } else {
            // Normal drawing mode
            glBegin(GL_QUAD_STRIP);
            for (int th = 0; th <= sphereSegments; th++)
             {
                float theta = (float)th / sphereSegments *2.0f * PI;
                float x1 = sphereRadius *sin(phi1) * cos(theta);
                float y1 = sphereRadius * cos(phi1);
                float z1 = sphereRadius * sin(phi1) * sin(theta);
                
                float x2 = sphereRadius*sin(phi2) * cos(theta);
                float y2 =sphereRadius * cos(phi2);
                float z2 = sphereRadius * sin(phi2) * sin(theta);
                float nx1 = x1 / sphereRadius;
                float ny1 = y1 / sphereRadius;
                float nz1 = z1 / sphereRadius;
                
                float nx2 = x2/ sphereRadius;
                float ny2 = y2 /sphereRadius;
                float nz2 = z2 / sphereRadius;
                
                glNormal3f(nx1, ny1, nz1);
                glTexCoord2f((float)th / sphereSegments, (float)ph / sphereRings);
                glVertex3f(x1, y1, z1);
                glNormal3f(nx2, ny2, nz2);
                glTexCoord2f((float)th / sphereSegments, (float)(ph + 1) / sphereRings);
                glVertex3f(x2, y2, z2);
            }
            glEnd();
        }
    }
    
    glPopMatrix();
    // Draw right spherical weight 
    glPushMatrix();
    glTranslatef(rightSphereCenterX, 0.0f, 0.0f);
    for (int ph = 0; ph < sphereRings; ph++) {
        float phi1 = (float)ph / sphereRings * PI;
        float phi2 = (float)(ph + 1) / sphereRings * PI;
        
        if (isWireframe && barycentricLoc >= 0) {
            // Draw as triangles with barycentric coordinates for wireframe
            for (int th = 0; th < sphereSegments; th++) {
                float theta1 = (float)th / sphereSegments * 2.0f * PI;
                float theta2 = (float)(th + 1) / sphereSegments * 2.0f * PI;
                
                // Calculate vertices
                float x1 = sphereRadius * sin(phi1) * cos(theta1);
                float y1 = sphereRadius * cos(phi1);
                float z1 = sphereRadius *sin(phi1) * sin(theta1);
                float nx1 = x1/ sphereRadius;
                float ny1 =y1 / sphereRadius;
                float nz1 = z1 / sphereRadius;
                
                float x2 = sphereRadius* sin(phi1) * cos(theta2);
                float y2 = sphereRadius * cos(phi1);
                float z2 = sphereRadius * sin(phi1) * sin(theta2);
                float nx2 = x2 / sphereRadius;
                float ny2 = y2 / sphereRadius;
                float nz2 = z2 / sphereRadius;
                
                float x3 = sphereRadius * sin(phi2) * cos(theta1);
                float y3 = sphereRadius * cos(phi2);
                float z3 = sphereRadius * sin(phi2) * sin(theta1);
                float nx3 = x3 /sphereRadius;
                float ny3 = y3 / sphereRadius;
                float nz3 = z3 / sphereRadius;
                
                float x4 = sphereRadius * sin(phi2) * cos(theta2);
                float y4 = sphereRadius * cos(phi2);
                float z4 = sphereRadius * sin(phi2) * sin(theta2);
                float nx4 = x4 / sphereRadius;
                float ny4 = y4 / sphereRadius;
                float nz4 = z4 / sphereRadius;
                
                // First triangle
                glBegin(GL_TRIANGLES);
                glNormal3f(nx1, ny1, nz1);
                glTexCoord2f((float)th / sphereSegments, (float)ph / sphereRings);
                glVertexAttrib3f(barycentricLoc, 1.0f, 0.0f, 0.0f);
                glVertex3f(x1, y1, z1);
                glNormal3f(nx2, ny2, nz2);
                glTexCoord2f((float)(th + 1) / sphereSegments, (float)ph / sphereRings);
                glVertexAttrib3f(barycentricLoc, 0.0f, 1.0f, 0.0f);
                glVertex3f(x2, y2, z2);
                glNormal3f(nx3, ny3, nz3);
                glTexCoord2f((float)th / sphereSegments, (float)(ph + 1) / sphereRings);
                glVertexAttrib3f(barycentricLoc, 0.0f, 0.0f, 1.0f);
                glVertex3f(x3, y3, z3);
                glEnd();
                
                // Second triangle
                glBegin(GL_TRIANGLES);
                glNormal3f(nx2, ny2, nz2);
                glTexCoord2f((float)(th + 1) / sphereSegments, (float)ph / sphereRings);
                glVertexAttrib3f(barycentricLoc, 1.0f, 0.0f, 0.0f);
                glVertex3f(x2, y2, z2);
                glNormal3f(nx4, ny4, nz4);
                glTexCoord2f((float)(th + 1) / sphereSegments, (float)(ph + 1) / sphereRings);
                glVertexAttrib3f(barycentricLoc, 0.0f, 1.0f, 0.0f);
                glVertex3f(x4, y4, z4);
                glNormal3f(nx3, ny3, nz3);
                glTexCoord2f((float)th / sphereSegments, (float)(ph + 1) / sphereRings);
                glVertexAttrib3f(barycentricLoc, 0.0f, 0.0f, 1.0f);
                glVertex3f(x3, y3, z3);
                glEnd();
            }
        } else {
            glBegin(GL_QUAD_STRIP);
            for (int th = 0; th <= sphereSegments; th++)
             {
                float theta = (float)th / sphereSegments *2.0f * PI;
                float x1 = sphereRadius *sin(phi1) * cos(theta);
                float y1 = sphereRadius * cos(phi1);
                float z1 = sphereRadius * sin(phi1) * sin(theta);
                
                float x2 = sphereRadius*sin(phi2) * cos(theta);
                float y2 =sphereRadius * cos(phi2);
                float z2 = sphereRadius * sin(phi2) * sin(theta);
                float nx1 = x1 / sphereRadius;
                float ny1 = y1 / sphereRadius;
                float nz1 = z1 / sphereRadius;
                
                float nx2 = x2/ sphereRadius;
                float ny2 = y2 /sphereRadius;
                float nz2 = z2 / sphereRadius;
                
                glNormal3f(nx1, ny1, nz1);
                glTexCoord2f((float)th / sphereSegments, (float)ph / sphereRings);
                glVertex3f(x1, y1, z1);
                glNormal3f(nx2, ny2, nz2);
                glTexCoord2f((float)th / sphereSegments, (float)(ph + 1) / sphereRings);
                glVertex3f(x2, y2, z2);
            }
            glEnd();
        }
    }
    
    glPopMatrix();
    
    // Disable shader
    if (isWireframe && barycentricLoc >= 0) {
    }
    if (dumbbellShaderMode > 0) {
        glUseProgram(0);
    }
    
    glPopMatrix();
}

void drawSilverFloor(float x,float y, float z, float width, float depth) {
    glPushMatrix();
    glTranslatef(x, y, z);
    
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float silver[] = {0.75f, 0.75f, 0.8f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 128.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    glColor3f(0.75f, 0.75f, 0.8f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, silver);
    
    float w = width / 2.0f;
    float d = depth / 2.0f;
    float thickness = 0.1f;
    
    // Top surface
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-w, 0.0f, -d);
    glVertex3f(w, 0.0f, -d);
    glVertex3f(w, 0.0f, d);
    glVertex3f(-w, 0.0f, d);
    glEnd();
    
    // Bottom surface
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-w, -thickness, -d);
    glVertex3f(-w, -thickness, d);
    glVertex3f(w, -thickness, d);
    glVertex3f(w, -thickness, -d);
    glEnd();
    
    // Edges
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-w, 0.0f, -d);
    glVertex3f(-w, -thickness, -d);
    glVertex3f(w, 0.0f, -d);
    glVertex3f(w, -thickness, -d);
    glEnd();
    
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(w, 0.0f, d);
    glVertex3f(w, -thickness, d);
    glVertex3f(-w, 0.0f, d);
    glVertex3f(-w, -thickness, d);
    glEnd();
    
    glBegin(GL_QUAD_STRIP);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-w, 0.0f, d);
    glVertex3f(-w, -thickness, d);
    glVertex3f(-w, 0.0f, -d);
    glVertex3f(-w, -thickness, -d);
    glEnd();
    
    glBegin(GL_QUAD_STRIP);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(w, 0.0f, -d);
    glVertex3f(w, -thickness, -d);
    glVertex3f(w, 0.0f, d);
    glVertex3f(w, -thickness, d);
    glEnd();
    
    glPopMatrix();
}

// Helper function to draw a cylinder
void drawCylinder(float radius, float height, int segments) {
    // Side
    for (int i = 0; i < segments; i++) {
        float angle1 = (float)i / segments * 2.0f * PI;
        float angle2 = (float)(i + 1) / segments * 2.0f * PI;
        
        float x1 = radius * cos(angle1);
        float z1 = radius * sin(angle1);
        float x2 = radius * cos(angle2);
        float z2 = radius * sin(angle2);
        
        glBegin(GL_QUADS);
        glNormal3f(cos(angle1), 0.0f, sin(angle1));
        glVertex3f(x1, 0.0f, z1);
        glVertex3f(x1, height, z1);
        glNormal3f(cos(angle2), 0.0f, sin(angle2));
        glVertex3f(x2, height, z2);
        glVertex3f(x2, 0.0f, z2);
        glEnd();
    }
    
    // Top cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, height, 0.0f);
    for (int i = 0; i <= segments; i++) {
        float angle = (float)i / segments * 2.0f * PI;
        glVertex3f(radius * cos(angle), height, radius * sin(angle));
    }
    glEnd();
    
    // Bottom cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int i = 0; i <= segments; i++) {
        float angle = (float)i / segments * 2.0f * PI;
        glVertex3f(radius * cos(angle), 0.0f, radius * sin(angle));
    }
    glEnd();
}

// Draw sphere function
void drawSphere(float radius, int slices, int stacks) {
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    for (int j = 0; j < stacks; j++) {
        float theta1 = (float)j / stacks * PI;
        float theta2 = (float)(j + 1) / stacks * PI;
        
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= slices; i++) {
            float theta3 = (float)i / slices * 2.0f * PI;
            
            float x1 = radius * sin(theta1) * cos(theta3);
            float y1 = radius * cos(theta1);
            float z1 = radius * sin(theta1) * sin(theta3);
            float nx1 = x1 / radius;
            float ny1 = y1 / radius;
            float nz1 = z1 / radius;
            
            float x2 = radius * sin(theta2) * cos(theta3);
            float y2 = radius * cos(theta2);
            float z2 = radius * sin(theta2) * sin(theta3);
            float nx2 = x2 / radius;
            float ny2 = y2 / radius;
            float nz2 = z2 / radius;
            
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2, y2, z2);
        }
        glEnd();
    }
}

// Helper function to draw a rectangular bar
void drawRectBar(float width, float height, float depth) {
    float w = width / 2.0f;
    float h = height / 2.0f;
    float d = depth / 2.0f;
    
    // Front
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-w, -h, d);
    glVertex3f(w, -h, d);
    glVertex3f(w, h, d);
    glVertex3f(-w, h, d);
    glEnd();
    
    // Back
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-w, -h, -d);
    glVertex3f(-w, h, -d);
    glVertex3f(w, h, -d);
    glVertex3f(w, -h, -d);
    glEnd();
    
    // Top
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-w, h, -d);
    glVertex3f(-w, h, d);
    glVertex3f(w, h, d);
    glVertex3f(w, h, -d);
    glEnd();
    
    // Bottom
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-w, -h, -d);
    glVertex3f(w, -h, -d);
    glVertex3f(w, -h, d);
    glVertex3f(-w, -h, d);
    glEnd();
    
    // Left
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-w, -h, -d);
    glVertex3f(-w, -h, d);
    glVertex3f(-w, h, d);
    glVertex3f(-w, h, -d);
    glEnd();
    
    // Right
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(w, -h, -d);
    glVertex3f(w, h, -d);
    glVertex3f(w, h, d);
    glVertex3f(w, -h, d);
    glEnd();
}

void drawPullUpBar(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float metal[] = {0.5f, 0.5f, 0.5f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    glColor3f(0.5f, 0.5f, 0.5f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, metal);
    
    float barLength = 1.5f;
    float barHeight = 2.2f;
    float barRadius = 0.05f;
    float postRadius = 0.08f;
    
    // Left vertical post 
    glPushMatrix();
    glTranslatef(-barLength / 2.0f, 0.0f, 0.0f);
    drawCylinder(postRadius, barHeight, 16);
    glPopMatrix();
    
    // Right vertical post 
    glPushMatrix();
    glTranslatef(barLength / 2.0f, 0.0f, 0.0f);
    drawCylinder(postRadius, barHeight, 16);
    glPopMatrix();
    
    // Horizontal bar
    glPushMatrix();
    glTranslatef(barLength / 2.0f, barHeight, 0.0f);  
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);  
    drawCylinder(barRadius, barLength, 16); 
    glPopMatrix();
    
    glPopMatrix();
}

void drawScoreboard(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float darkGray[] = {0.2f, 0.2f, 0.2f, 1.0f};
    float metalGray[] = {0.4f, 0.4f, 0.4f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    float boardWidth = 24.0f;
    float boardHeight = 15.0f;
    float boardDepth = 0.5f;
    float frameThickness = 0.4f;
    
    // Metal frame - top bar
    glColor3f(0.4f, 0.4f, 0.4f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, metalGray);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-boardWidth / 2.0f -frameThickness, boardHeight / 2.0f, -boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness, boardHeight / 2.0f, -boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness, boardHeight / 2.0f + frameThickness, -boardDepth);
    glVertex3f(-boardWidth / 2.0f -frameThickness, boardHeight/ 2.0f +frameThickness, -boardDepth);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-boardWidth / 2.0f - frameThickness, boardHeight / 2.0f, boardDepth);
    glVertex3f(-boardWidth / 2.0f -frameThickness,boardHeight / 2.0f + frameThickness, boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness, boardHeight / 2.0f + frameThickness, boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness, boardHeight / 2.0f, boardDepth);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-boardWidth / 2.0f - frameThickness, boardHeight /2.0f, -boardDepth);
    glVertex3f(-boardWidth /2.0f- frameThickness, boardHeight / 2.0f + frameThickness, -boardDepth);
    glVertex3f(-boardWidth / 2.0f - frameThickness, boardHeight / 2.0f + frameThickness,boardDepth);
    glVertex3f(-boardWidth / 2.0f -frameThickness, boardHeight / 2.0f, boardDepth);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(boardWidth / 2.0f + frameThickness,boardHeight / 2.0f,-boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness, boardHeight / 2.0f, boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness, boardHeight / 2.0f + frameThickness, boardDepth);
    glVertex3f(boardWidth /2.0f + frameThickness, boardHeight / 2.0f + frameThickness, -boardDepth);
    glEnd();
    
    // Metal frame - bottom bar
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-boardWidth / 2.0f - frameThickness, -boardHeight / 2.0f - frameThickness, -boardDepth);
    glVertex3f(-boardWidth / 2.0f - frameThickness, -boardHeight / 2.0f - frameThickness, boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness, -boardHeight / 2.0f - frameThickness, boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness,-boardHeight / 2.0f - frameThickness, -boardDepth);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-boardWidth / 2.0f - frameThickness, -boardHeight /2.0f, -boardDepth);
    glVertex3f(boardWidth / 2.0f +frameThickness, -boardHeight / 2.0f, -boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness, -boardHeight / 2.0f, boardDepth);
    glVertex3f(-boardWidth / 2.0f - frameThickness, -boardHeight / 2.0f, boardDepth);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-boardWidth / 2.0f - frameThickness, -boardHeight / 2.0f - frameThickness, -boardDepth);
    glVertex3f(-boardWidth / 2.0f -frameThickness, -boardHeight / 2.0f, -boardDepth);
    glVertex3f(-boardWidth / 2.0f - frameThickness, -boardHeight / 2.0f, boardDepth);
    glVertex3f(-boardWidth / 2.0f - frameThickness, -boardHeight /2.0f - frameThickness, boardDepth);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(boardWidth / 2.0f + frameThickness, -boardHeight / 2.0f -frameThickness, -boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness, -boardHeight / 2.0f - frameThickness, boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness, -boardHeight / 2.0f, boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness,-boardHeight / 2.0f, -boardDepth);
    glEnd();
    
    // Metal frame - left side bar
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-boardWidth / 2.0f - frameThickness, boardHeight/ 2.0f + frameThickness, -boardDepth);
    glVertex3f(-boardWidth / 2.0f - frameThickness, boardHeight / 2.0f +frameThickness, boardDepth);
    glVertex3f(-boardWidth / 2.0f - frameThickness, -boardHeight / 2.0f - frameThickness, boardDepth);
    glVertex3f(-boardWidth / 2.0f -frameThickness, -boardHeight / 2.0f - frameThickness, -boardDepth);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-boardWidth / 2.0f, boardHeight/ 2.0f, -boardDepth);
    glVertex3f(-boardWidth / 2.0f,-boardHeight /2.0f, -boardDepth);
    glVertex3f(-boardWidth / 2.0f, -boardHeight / 2.0f, boardDepth);
    glVertex3f(-boardWidth / 2.0f, boardHeight / 2.0f, boardDepth);
    glEnd();
    
    // Metal frame - right side bar
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(boardWidth / 2.0f, boardHeight / 2.0f, -boardDepth);
    glVertex3f(boardWidth / 2.0f, boardHeight / 2.0f, boardDepth);
    glVertex3f(boardWidth / 2.0f, -boardHeight / 2.0f, boardDepth);
    glVertex3f(boardWidth / 2.0f, -boardHeight / 2.0f, -boardDepth);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(boardWidth / 2.0f + frameThickness, boardHeight /2.0f + frameThickness, -boardDepth);
    glVertex3f(boardWidth / 2.0f +frameThickness, -boardHeight/ 2.0f - frameThickness, -boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness, -boardHeight / 2.0f - frameThickness, boardDepth);
    glVertex3f(boardWidth / 2.0f + frameThickness, boardHeight / 2.0f + frameThickness, boardDepth);
    glEnd();
    
    // Scoreboard display with texture
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[15]);
    
    // Set texture wrapping to clamp for proper display
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(-boardWidth / 2.0f, -boardHeight/ 2.0f, boardDepth+ 0.01f);
    glTexCoord2f(1.0f, 0.0f);
    glVertex3f(boardWidth / 2.0f, -boardHeight / 2.0f, boardDepth+0.01f);
    glTexCoord2f(1.0f, 1.0f);
    glVertex3f(boardWidth / 2.0f,boardHeight / 2.0f, boardDepth + 0.01f);
    glTexCoord2f(0.0f, 1.0f);
    glVertex3f(-boardWidth / 2.0f, boardHeight / 2.0f, boardDepth + 0.01f);
    glEnd();
    
    glDisable(GL_TEXTURE_2D);
    
    // Back panel of the scoreboard
    glColor3f(0.3f, 0.3f, 0.3f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, darkGray);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-boardWidth / 2.0f, -boardHeight / 2.0f, -boardDepth - 0.01f);
    glVertex3f(boardWidth / 2.0f, -boardHeight / 2.0f, -boardDepth - 0.01f);
    glVertex3f(boardWidth / 2.0f, boardHeight / 2.0f, -boardDepth - 0.01f);
    glVertex3f(-boardWidth / 2.0f, boardHeight / 2.0f, -boardDepth - 0.01f);
    glEnd();
    
    // Thick edges connecting front and back
    glColor3f(0.4f, 0.4f, 0.4f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, metalGray);
    
    // Top edge
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-boardWidth / 2.0f, boardHeight / 2.0f, boardDepth + 0.01f);
    glVertex3f(boardWidth / 2.0f, boardHeight / 2.0f, boardDepth + 0.01f);
    glVertex3f(boardWidth / 2.0f, boardHeight / 2.0f, -boardDepth - 0.01f);
    glVertex3f(-boardWidth / 2.0f, boardHeight / 2.0f, -boardDepth - 0.01f);
    glEnd();
    
    // Bottom edge
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-boardWidth / 2.0f,-boardHeight / 2.0f, boardDepth + 0.01f);
    glVertex3f(-boardWidth / 2.0f, -boardHeight / 2.0f, -boardDepth- 0.01f);
    glVertex3f(boardWidth / 2.0f, -boardHeight /2.0f, -boardDepth - 0.01f);
    glVertex3f(boardWidth /2.0f, -boardHeight / 2.0f, boardDepth + 0.01f);
    glEnd();
    
    // Left edge
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-boardWidth / 2.0f, boardHeight / 2.0f, boardDepth + 0.01f);
    glVertex3f(-boardWidth / 2.0f, -boardHeight / 2.0f, boardDepth + 0.01f);
    glVertex3f(-boardWidth / 2.0f,-boardHeight / 2.0f, -boardDepth -0.01f);
    glVertex3f(-boardWidth / 2.0f, boardHeight / 2.0f, -boardDepth - 0.01f);
    glEnd();
    
    // Right edge
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(boardWidth / 2.0f, boardHeight / 2.0f, boardDepth + 0.01f);
    glVertex3f(boardWidth /2.0f, boardHeight / 2.0f, -boardDepth - 0.01f);
    glVertex3f(boardWidth / 2.0f, -boardHeight / 2.0f,-boardDepth - 0.01f);
    glVertex3f(boardWidth / 2.0f, -boardHeight / 2.0f,boardDepth + 0.01f);
    glEnd();
    
    // Metal support posts
    glColor3f(0.4f, 0.4f, 0.4f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, metalGray);
    
    const int postSegments = 16;
    float postRadius = 0.15f;
    float postHeight = boardHeight + 3.0f;
    
    // Left support post
    glPushMatrix();
    glTranslatef(-boardWidth / 2.0f - 0.5f,-postHeight, -0.5f);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= postSegments; i++) {
        float angle = 2.0f * PI * i / postSegments;
        float x = postRadius * cos(angle);
        float z = postRadius * sin(angle);
        glNormal3f(cos(angle), 0.0f, sin(angle));
        glVertex3f(x, 0.0f, z);
        glVertex3f(x, postHeight, z);
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, postHeight,0.0f);
    for (int i = 0; i <= postSegments; i++)
     {
        float angle = 2.0f * PI *i / postSegments;
        float x = postRadius * cos(angle);
        float z = postRadius * sin(angle);
        glVertex3f(x, postHeight, z);
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int i = 0; i <= postSegments; i++) {
        float angle = 2.0f * PI * i / postSegments;
        float x = postRadius * cos(angle);
        float z = postRadius * sin(angle);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    glPopMatrix();
    
    // Right support post
    glPushMatrix();
    glTranslatef(boardWidth / 2.0f + 0.5f, -postHeight, -0.5f);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= postSegments; i++) {
        float angle = 2.0f * PI * i / postSegments;
        float x = postRadius * cos(angle);
        float z = postRadius * sin(angle);
        glNormal3f(cos(angle), 0.0f, sin(angle));
        glVertex3f(x, 0.0f, z);
        glVertex3f(x, postHeight, z);
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, postHeight, 0.0f);
    for (int i = 0; i <= postSegments; i++) {
        float angle = 2.0f * PI * i / postSegments;
        float x = postRadius * cos(angle);
        float z = postRadius * sin(angle);
        glVertex3f(x, postHeight, z);
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int i = 0; i <= postSegments; i++) {
        float angle = 2.0f * PI * i / postSegments;
        float x = postRadius * cos(angle);
        float z = postRadius * sin(angle);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    glPopMatrix();
    
    glPopMatrix();
}

void drawSwimmingPool(void) {
    glPushMatrix();
  
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float water[] = {0.2f,0.6f, 0.9f,1.0f};
    float poolWall[] ={0.7f,0.9f,1.0f,1.0f};
    float poolBottom[] = {0.4f,0.7f,0.9f,1.0f};
    float deck[] = {0.6f, 0.6f, 0.6f, 1.0f};
    float steps[] ={0.8f, 0.7f, 0.6f, 1.0f};
    float handrail[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float waterSpecular[] ={0.8f, 0.9f, 1.0f, 1.0f};  
   
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny * 1.5f);  
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,waterSpecular);  
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION,black);
    
    // Water surface with texture
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[3]);
    glColor3f(0.2f, 0.6f,0.9f);
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE,water);
    glBegin(GL_QUADS);
    glNormal3f(0.0f,1.0f,0.0f); 
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-4.0f, 0.0f, -2.0f);  
    glTexCoord2f(1.0f,0.0f); glVertex3f(4.0f,0.0f, -2.0f);   
    glTexCoord2f(1.0f, 1.0f);glVertex3f(4.0f, 0.0f,2.0f);    
    glTexCoord2f(0.0f,1.0f); glVertex3f(-4.0f, 0.0f, 2.0f);   
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    // Pool walls with brick texture
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE,GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D,texture[9]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    glColor3f(0.7f,0.9f,1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, poolWall);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);  
    glTexCoord2f(0.0f, 0.0f);glVertex3f(-4.0f, -1.5f, 2.0f);  
    glTexCoord2f(8.0f, 0.0f);glVertex3f(4.0f,-1.5f, 2.0f);   
    glTexCoord2f(8.0f,2.0f); glVertex3f(4.0f, 0.0f,2.0f);    
    glTexCoord2f(0.0f, 2.0f); glVertex3f(-4.0f, 0.0f, 2.0f);  
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);  
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-4.0f, -1.5f,-2.0f); 
    glTexCoord2f(0.0f,2.0f);glVertex3f(-4.0f, 0.0f, -2.0f);  
    glTexCoord2f(8.0f, 2.0f); glVertex3f(4.0f,0.0f, -2.0f);   
    glTexCoord2f(8.0f,0.0f); glVertex3f(4.0f, -1.5f, -2.0f);  
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);  
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-4.0f, -1.5f, -2.0f); 
    glTexCoord2f(4.0f,0.0f); glVertex3f(-4.0f, -1.5f,2.0f);  
    glTexCoord2f(4.0f,2.0f); glVertex3f(-4.0f, 0.0f, 2.0f);  
    glTexCoord2f(0.0f,2.0f); glVertex3f(-4.0f,0.0f, -2.0f); 
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);  
    glTexCoord2f(0.0f,0.0f); glVertex3f(4.0f, -1.5f, -2.0f);  
    glTexCoord2f(0.0f, 2.0f);glVertex3f(4.0f,0.0f, -2.0f);   
    glTexCoord2f(4.0f, 2.0f); glVertex3f(4.0f,0.0f, 2.0f);    
    glTexCoord2f(4.0f,0.0f); glVertex3f(4.0f, -1.5f,2.0f);   
    glEnd();
    
    glDisable(GL_TEXTURE_2D);
    
    // Pool bottom (darker blue)
    glColor3f(0.4f, 0.7f, 0.9f);
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE,poolBottom);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);  
    glVertex3f(-4.0f, -1.5f, -2.0f); 
    glVertex3f(4.0f,-1.5f, -2.0f);  
    glVertex3f(4.0f, -1.5f,2.0f);   
    glVertex3f(-4.0f, -1.5f, 2.0f); 
    glEnd();
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE,GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[10]);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    glColor3f(0.6f, 0.6f, 0.6f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, deck);
    
    float deckThickness = 0.3f;  
    
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);  
    glTexCoord2f(0.0f,0.0f); glVertex3f(-5.0f, 0.0f,2.0f);  
    glTexCoord2f(3.4f, 0.0f);glVertex3f(-1.6f, 0.0f, 2.0f);   
    glTexCoord2f(3.4f,1.0f); glVertex3f(-1.6f,0.0f,3.0f);   
    glTexCoord2f(0.0f,1.0f); glVertex3f(-5.0f,0.0f, 3.0f);  
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    // Bottom surface
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);  
    glVertex3f(-5.0f,-deckThickness, 2.0f);  
    glVertex3f(-5.0f, -deckThickness, 3.0f);   
    glVertex3f(-1.6f,-deckThickness,3.0f);   
    glVertex3f(-1.6f,-deckThickness, 2.0f);  
    glEnd();
    
    // Front face
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);  
    glVertex3f(-5.0f, -deckThickness, 2.0f);  
    glVertex3f(-1.6f, -deckThickness, 2.0f);   
    glVertex3f(-1.6f,0.0f,2.0f);   
    glVertex3f(-5.0f,0.0f, 2.0f);  
    glEnd();
    
    // Back face
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);  
    glVertex3f(-5.0f, -deckThickness, 3.0f);  
    glVertex3f(-5.0f,0.0f, 3.0f);   
    glVertex3f(-1.6f, 0.0f, 3.0f);   
    glVertex3f(-1.6f, -deckThickness,3.0f);  
    glEnd();
    
    // Left face
    glBegin(GL_QUADS);
    glNormal3f(-1.0f,0.0f, 0.0f);  
    glVertex3f(-5.0f, -deckThickness, 2.0f);  
    glVertex3f(-5.0f,0.0f,2.0f);   
    glVertex3f(-5.0f,0.0f, 3.0f);   
    glVertex3f(-5.0f,-deckThickness,3.0f);  
    glEnd();
    
    // Right face
    glBegin(GL_QUADS);
    glNormal3f(1.0f,0.0f, 0.0f);  
    glVertex3f(-1.6f,-deckThickness, 2.0f);  
    glVertex3f(-1.6f, -deckThickness, 3.0f);   
    glVertex3f(-1.6f, 0.0f, 3.0f);   
    glVertex3f(-1.6f,0.0f, 2.0f);  
    glEnd();
   
    // Top surface with swimming deck texture
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE,GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[10]);
    
    // Set texture wrapping to repeat
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
    
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f,0.0f);  
    glTexCoord2f(0.0f,0.0f); glVertex3f(1.6f, 0.0f,2.0f);  
    glTexCoord2f(3.4f, 0.0f);glVertex3f(5.0f,0.0f,2.0f);   
    glTexCoord2f(3.4f, 1.0f);glVertex3f(5.0f, 0.0f, 3.0f);   
    glTexCoord2f(0.0f,1.0f); glVertex3f(1.6f,0.0f,3.0f);  
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    // Bottom surface
    glBegin(GL_QUADS);
    glNormal3f(0.0f,-1.0f, 0.0f); 
    glVertex3f(1.6f,-deckThickness, 2.0f);  
    glVertex3f(1.6f,-deckThickness, 3.0f);   
    glVertex3f(5.0f,-deckThickness, 3.0f);   
    glVertex3f(5.0f,-deckThickness, 2.0f);  
    glEnd();
    
    // Front face
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);  
    glVertex3f(1.6f, -deckThickness, 2.0f);  
    glVertex3f(5.0f, -deckThickness, 2.0f);   
    glVertex3f(5.0f, 0.0f, 2.0f);   
    glVertex3f(1.6f, 0.0f, 2.0f);  
    glEnd();
    
    // Back face
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);  
    glVertex3f(1.6f, -deckThickness,3.0f);  
    glVertex3f(1.6f, 0.0f, 3.0f);   
    glVertex3f(5.0f, 0.0f, 3.0f);   
    glVertex3f(5.0f,-deckThickness,3.0f);  
    glEnd();
    
    // Left face
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);  
    glVertex3f(1.6f, -deckThickness,2.0f);  
    glVertex3f(1.6f, 0.0f,2.0f);   
    glVertex3f(1.6f,0.0f,3.0f);   
    glVertex3f(1.6f,-deckThickness,3.0f);  
    glEnd();
    
    // Right face
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);  
    glVertex3f(5.0f,-deckThickness, 2.0f);  
    glVertex3f(5.0f,-deckThickness, 3.0f);   
    glVertex3f(5.0f,0.0f, 3.0f);   
    glVertex3f(5.0f,0.0f, 2.0f);  
    glEnd();
    
    // Front deck with swimming deck texture
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[10]);
    
    // Set texture wrapping to repeat
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);  
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-5.0f, 0.0f, -3.0f); 
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-5.0f, 0.0f, -2.0f); 
    glTexCoord2f(10.0f, 1.0f); glVertex3f(5.0f, 0.0f, -2.0f);  
    glTexCoord2f(10.0f, 0.0f); glVertex3f(5.0f, 0.0f, -3.0f);  
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    // Bottom surface
    glBegin(GL_QUADS);
    glNormal3f(0.0f,-1.0f, 0.0f);  
    glVertex3f(-5.0f,-deckThickness, -3.0f); 
    glVertex3f(5.0f,-deckThickness, -3.0f);  
    glVertex3f(5.0f, -deckThickness, -2.0f);  
    glVertex3f(-5.0f, -deckThickness, -2.0f);  
    glEnd();
    
    // Front face
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f); 
    glVertex3f(-5.0f, -deckThickness, -3.0f); 
    glVertex3f(-5.0f, 0.0f, -3.0f);  
    glVertex3f(5.0f, 0.0f, -3.0f);  
    glVertex3f(5.0f, -deckThickness, -3.0f);  
    glEnd();
    
    // Back face
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);  
    glVertex3f(-5.0f, -deckThickness, -2.0f); 
    glVertex3f(5.0f, -deckThickness, -2.0f);  
    glVertex3f(5.0f, 0.0f, -2.0f);  
    glVertex3f(-5.0f, 0.0f, -2.0f);  
    glEnd();
    
    // Left face
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);  
    glVertex3f(-5.0f,-deckThickness, -3.0f); 
    glVertex3f(-5.0f, -deckThickness, -2.0f);  
    glVertex3f(-5.0f,0.0f, -2.0f);  
    glVertex3f(-5.0f, 0.0f, -3.0f);  
    glEnd();
    
    // Right face
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f,0.0f);  
    glVertex3f(5.0f,-deckThickness,-3.0f);  
    glVertex3f(5.0f, 0.0f, -3.0f);  
    glVertex3f(5.0f, 0.0f, -2.0f);  
    glVertex3f(5.0f, -deckThickness,-2.0f);  
    glEnd();
    // Top surface
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[10]);
    
    // Set texture wrapping to repeat
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
    
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);  
    glTexCoord2f(0.0f, 0.0f);glVertex3f(-5.0f, 0.0f,-2.0f); 
    glTexCoord2f(1.0f,0.0f); glVertex3f(-4.0f,0.0f, -2.0f); 
    glTexCoord2f(1.0f, 4.0f); glVertex3f(-4.0f, 0.0f, 2.0f);  
    glTexCoord2f(0.0f,4.0f);glVertex3f(-5.0f, 0.0f, 2.0f);  
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    // Bottom surface
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);  
    glVertex3f(-5.0f,-deckThickness,-2.0f); 
    glVertex3f(-5.0f, -deckThickness,2.0f);  
    glVertex3f(-4.0f, -deckThickness,2.0f);  
    glVertex3f(-4.0f,-deckThickness, -2.0f);  
    glEnd();
    
    // Front face
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f,-1.0f);  
    glVertex3f(-5.0f, -deckThickness,-2.0f); 
    glVertex3f(-4.0f,-deckThickness, -2.0f);  
    glVertex3f(-4.0f, 0.0f, -2.0f);  
    glVertex3f(-5.0f,0.0f,-2.0f);  
    glEnd();
    
    // Back face
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f,1.0f);  
    glVertex3f(-5.0f,-deckThickness, 2.0f);  
    glVertex3f(-5.0f, 0.0f,2.0f);  
    glVertex3f(-4.0f,0.0f, 2.0f);  
    glVertex3f(-4.0f, -deckThickness, 2.0f);  
    glEnd();
    
    // Left face
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);  
    glVertex3f(-5.0f, -deckThickness, -2.0f); 
    glVertex3f(-5.0f,0.0f,-2.0f);  
    glVertex3f(-5.0f,0.0f, 2.0f);  
    glVertex3f(-5.0f,-deckThickness,2.0f);  
    glEnd();
    
    // Right face
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f);  
    glVertex3f(-4.0f, -deckThickness, -2.0f);  
    glVertex3f(-4.0f, -deckThickness, 2.0f);  
    glVertex3f(-4.0f, 0.0f, 2.0f);  
    glVertex3f(-4.0f, 0.0f, -2.0f);  
    glEnd();

    // Top surface
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[10]);
    
    // Set texture wrapping to repeat
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f,0.0f);  
    glTexCoord2f(0.0f,0.0f); glVertex3f(4.0f, 0.0f,-2.0f);  
    glTexCoord2f(1.0f, 0.0f);glVertex3f(5.0f,0.0f, -2.0f);  
    glTexCoord2f(1.0f, 4.0f); glVertex3f(5.0f,0.0f, 2.0f);   
    glTexCoord2f(0.0f,4.0f); glVertex3f(4.0f, 0.0f, 2.0f);   
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    // Bottom surface
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);  
    glVertex3f(4.0f, -deckThickness,-2.0f);  
    glVertex3f(4.0f,-deckThickness,2.0f);   
    glVertex3f(5.0f, -deckThickness,2.0f);   
    glVertex3f(5.0f,-deckThickness,-2.0f);  
    glEnd();
    
    // Front face
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);  
    glVertex3f(4.0f,-deckThickness,-2.0f);  
    glVertex3f(5.0f,-deckThickness,-2.0f);  
    glVertex3f(5.0f, 0.0f, -2.0f);  
    glVertex3f(4.0f, 0.0f, -2.0f);  
    glEnd();
    
    // Back face
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);  
    glVertex3f(4.0f, -deckThickness, 2.0f);   
    glVertex3f(4.0f, 0.0f, 2.0f);   
    glVertex3f(5.0f, 0.0f, 2.0f);   
    glVertex3f(5.0f, -deckThickness, 2.0f);  
    glEnd();
    
    // Left face
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f); 
    glVertex3f(4.0f,-deckThickness, -2.0f);  
    glVertex3f(4.0f,0.0f,-2.0f);  
    glVertex3f(4.0f, 0.0f, 2.0f);   
    glVertex3f(4.0f, -deckThickness,2.0f);  
    glEnd();
    
    // Right face
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f); 
    glVertex3f(5.0f, -deckThickness,-2.0f);  
    glVertex3f(5.0f,-deckThickness,2.0f);  
    glVertex3f(5.0f,0.0f, 2.0f);  
    glVertex3f(5.0f, 0.0f, -2.0f);  
    glEnd();
    
    // Diving board steps 
    glColor3f(0.8f, 0.7f, 0.6f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, steps);
    
    for (int i = 0; i < 6; i++) {
        float stepY = 0.3f-0.25f-(i* 0.25f);  
        float stepZ = 2.0f + (i * 0.4f);     
        
        // Step top surface
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);  
        glVertex3f(-1.5f, stepY, stepZ);      
        glVertex3f(1.5f, stepY,stepZ);       
        glVertex3f(1.5f, stepY, stepZ + 0.4f); 
        glVertex3f(-1.5f,stepY, stepZ+ 0.4f); 
        glEnd();
   
        // Step front face
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f,1.0f);  
        glVertex3f(-1.5f,stepY - 0.25f, stepZ + 0.4f);
        glVertex3f(1.5f, stepY -0.25f, stepZ +0.4f);  
        glVertex3f(1.5f, stepY, stepZ+ 0.4f);          
        glVertex3f(-1.5f, stepY, stepZ +0.4f);         
        glEnd();
        
        // Step left face
        glBegin(GL_QUADS);
        glNormal3f(-1.0f, 0.0f, 0.0f);  
        glVertex3f(-1.5f,stepY - 0.25f, stepZ);        
        glVertex3f(-1.5f,stepY -0.25f,stepZ+ 0.4f); 
        glVertex3f(-1.5f, stepY,stepZ + 0.4f);         
        glVertex3f(-1.5f,stepY,stepZ);               
        glEnd();
  
        // Step right face
        glBegin(GL_QUADS);
        glNormal3f(1.0f, 0.0f, 0.0f);  
        glVertex3f(1.5f, stepY - 0.25f, stepZ);         
        glVertex3f(1.5f,stepY,stepZ);                
        glVertex3f(1.5f, stepY,stepZ +0.4f);          
        glVertex3f(1.5f,stepY -0.25f,stepZ + 0.4f);  
        glEnd();
    }

    // Handrails with HandRail texture 
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[11]);
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, handrail);
    
    // Left handrail - vertical posts
    for (int i =0; i< 6;i++) {
        float stepY = -0.125f -(i * 0.25f); 
        float stepZ = 2.0f + (i *0.4f);      
        
        // Front face of post
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);  
        glTexCoord2f(0.0f,0.0f);glVertex3f(-1.6f, stepY, stepZ + 0.2f);        
        glTexCoord2f(1.0f, 0.0f);glVertex3f(-1.5f,stepY, stepZ + 0.2f);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.5f, stepY + 0.4f, stepZ + 0.2f); 
        glTexCoord2f(0.0f,1.0f);glVertex3f(-1.6f, stepY + 0.4f, stepZ + 0.2f); 
        glEnd();
        
        // Back face of post
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f,-1.0f);  
        glTexCoord2f(0.0f,0.0f); glVertex3f(-1.5f,stepY, stepZ + 0.2f);        
        glTexCoord2f(1.0f,0.0f); glVertex3f(-1.6f, stepY, stepZ + 0.2f);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.6f, stepY + 0.4f, stepZ + 0.2f); 
        glTexCoord2f(0.0f,1.0f); glVertex3f(-1.5f, stepY +0.4f, stepZ + 0.2f); 
        glEnd();
        
        // Left face of post
        glBegin(GL_QUADS);
        glNormal3f(-1.0f, 0.0f, 0.0f);  
        glTexCoord2f(0.0f, 0.0f);glVertex3f(-1.6f, stepY, stepZ + 0.2f);        
        glTexCoord2f(1.0f,0.0f); glVertex3f(-1.6f, stepY, stepZ + 0.2f);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.6f, stepY + 0.4f, stepZ + 0.2f); 
        glTexCoord2f(0.0f,1.0f); glVertex3f(-1.6f, stepY + 0.4f, stepZ + 0.2f); 
        glEnd();
        
        // Right face of post
        glBegin(GL_QUADS);
        glNormal3f(1.0f, 0.0f, 0.0f);  
        glTexCoord2f(0.0f,0.0f); glVertex3f(-1.5f, stepY, stepZ + 0.2f);        
        glTexCoord2f(1.0f,0.0f);glVertex3f(-1.5f, stepY, stepZ + 0.2f);        
        glTexCoord2f(1.0f, 1.0f);glVertex3f(-1.5f, stepY + 0.4f, stepZ + 0.2f); 
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.5f, stepY + 0.4f, stepZ + 0.2f); 
        glEnd();
        
        // Top face of post
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.6f, stepY + 0.4f, stepZ + 0.2f);        
        glTexCoord2f(1.0f,0.0f);glVertex3f(-1.5f, stepY + 0.4f, stepZ + 0.2f);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.5f, stepY + 0.4f, stepZ + 0.2f); 
        glTexCoord2f(0.0f,1.0f);glVertex3f(-1.6f, stepY + 0.4f, stepZ + 0.2f); 
        glEnd();
    }
    
    // Left handrail - continuous horizontal top rail
    for (int i = 0; i < 5; i++) {
        float stepY1 = -0.125f - (i * 0.25f) + 0.4f; 
        float stepZ1 = 2.0f + (i * 0.4f) + 0.2f;
        float stepY2 = -0.125f - ((i+1) * 0.25f) + 0.4f; 
        float stepZ2 = 2.0f + ((i+1) * 0.4f) + 0.2f;
        
        // Top face
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.6f, stepY1, stepZ1);        
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.5f, stepY1, stepZ1);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.5f, stepY2, stepZ2); 
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.6f, stepY2, stepZ2); 
        glEnd();
        
        // Bottom face
        glBegin(GL_QUADS);
        glNormal3f(0.0f, -1.0f, 0.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.5f, stepY1 - 0.05f, stepZ1);        
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.6f, stepY1 - 0.05f, stepZ1);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.6f, stepY2 - 0.05f, stepZ2); 
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.5f, stepY2 - 0.05f, stepZ2); 
        glEnd();
        
        // Front face
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.6f, stepY1 - 0.05f, stepZ1);        
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.5f, stepY1 - 0.05f, stepZ1);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.5f, stepY1, stepZ1); 
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.6f, stepY1, stepZ1); 
        glEnd();
        
        // Back face
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, -1.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.5f, stepY1 - 0.05f, stepZ1);        
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.6f, stepY1 - 0.05f, stepZ1);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.6f, stepY1, stepZ1); 
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.5f, stepY1, stepZ1); 
        glEnd();
    }
    
    // Right handrail - vertical posts
    for (int i = 0; i < 6; i++) {
        float stepY = -0.125f - (i * 0.25f); 
        float stepZ = 2.0f + (i * 0.4f);      
        
        // Front face of post
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(1.5f, stepY, stepZ + 0.2f);         
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.6f, stepY, stepZ + 0.2f);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.6f, stepY + 0.4f, stepZ + 0.2f);  
        glTexCoord2f(0.0f, 1.0f); glVertex3f(1.5f, stepY + 0.4f, stepZ + 0.2f);  
        glEnd();
        
        // Back face of post
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, -1.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(1.6f, stepY, stepZ + 0.2f);         
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.5f, stepY, stepZ + 0.2f);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.5f, stepY + 0.4f, stepZ + 0.2f);  
        glTexCoord2f(0.0f, 1.0f); glVertex3f(1.6f, stepY + 0.4f, stepZ + 0.2f);  
        glEnd();
        
        // Left face of post
        glBegin(GL_QUADS);
        glNormal3f(-1.0f, 0.0f, 0.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(1.5f, stepY, stepZ + 0.2f);         
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.5f, stepY, stepZ + 0.2f);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.5f, stepY + 0.4f, stepZ + 0.2f);  
        glTexCoord2f(0.0f, 1.0f); glVertex3f(1.5f, stepY + 0.4f, stepZ + 0.2f);  
        glEnd();
        
        // Right face of post
        glBegin(GL_QUADS);
        glNormal3f(1.0f, 0.0f, 0.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(1.6f, stepY, stepZ + 0.2f);         
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.6f, stepY, stepZ + 0.2f);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.6f, stepY + 0.4f, stepZ + 0.2f);  
        glTexCoord2f(0.0f, 1.0f); glVertex3f(1.6f, stepY + 0.4f, stepZ + 0.2f);  
        glEnd();
        
        // Top face of post
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(1.5f, stepY + 0.4f, stepZ + 0.2f);         
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.6f, stepY + 0.4f, stepZ + 0.2f);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.6f, stepY + 0.4f, stepZ + 0.2f);  
        glTexCoord2f(0.0f, 1.0f); glVertex3f(1.5f, stepY + 0.4f, stepZ + 0.2f);  
        glEnd();
    }
    
    // Right handrail - continuous horizontal top rail
    for (int i = 0; i < 5; i++) {
        float stepY1 = -0.125f - (i * 0.25f) + 0.4f; 
        float stepZ1 = 2.0f + (i * 0.4f) + 0.2f;
        float stepY2 = -0.125f - ((i+1) * 0.25f) + 0.4f; 
        float stepZ2 = 2.0f + ((i+1) * 0.4f) + 0.2f;
        
        // Top face
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(1.5f, stepY1, stepZ1);         
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.6f, stepY1, stepZ1);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.6f, stepY2, stepZ2);  
        glTexCoord2f(0.0f, 1.0f); glVertex3f(1.5f, stepY2,stepZ2);  
        glEnd();
        
        // Bottom face
        glBegin(GL_QUADS);
        glNormal3f(0.0f, -1.0f, 0.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(1.6f, stepY1 -0.05f, stepZ1);         
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.5f, stepY1 - 0.05f, stepZ1);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.5f, stepY2 - 0.05f, stepZ2);  
        glTexCoord2f(0.0f, 1.0f);glVertex3f(1.6f, stepY2 - 0.05f, stepZ2);  
        glEnd();
        
        // Front face
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(1.5f, stepY1 -0.05f, stepZ1);         
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.6f, stepY1 - 0.05f, stepZ1);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.6f, stepY1,stepZ1);  
        glTexCoord2f(0.0f, 1.0f);glVertex3f(1.5f, stepY1, stepZ1);  
        glEnd();
        
        // Back face
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, -1.0f);  
        glTexCoord2f(0.0f, 0.0f); glVertex3f(1.6f, stepY1 - 0.05f,stepZ1);         
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.5f, stepY1 - 0.05f, stepZ1);        
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.5f, stepY1, stepZ1);  
        glTexCoord2f(0.0f, 1.0f);glVertex3f(1.6f, stepY1, stepZ1);  
        glEnd();
    }
    
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void drawForearm(float x, float y, float z, float length,float radius)
 {
    glPushMatrix();
    glTranslatef(x, y,z);

    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float skin[] = {1.0f, 0.8f, 0.6f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION, black);
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE, skin);
    
    const int segments = 16;

    // Cylinder side
    for (int i = 0; i < segments; i++) {
        float angle1 = (float)i / segments * 2.0f * PI;
        float angle2 = (float)(i + 1) /segments * 2.0f * PI;
        
        float x1 = radius * cos(angle1);
        float z1= radius * sin(angle1);
        float x2 = radius* cos(angle2);
        float z2 =radius * sin(angle2);

        // Calculate normals
        float nx1 = x1 / radius;
        float nz1 = z1/ radius;
        float nx2 = x2 / radius;
        float nz2 = z2 /radius;

        glBegin(GL_TRIANGLES);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, 0.0f,z1);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2,0.0f, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, length, z1);
        
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f, z2);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2,length, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, length, z1);
        glEnd();
    }

    // Top cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);  
    glVertex3f(0.0f, length, 0.0f);  
    for (int i = 0; i <=segments; i++) {
        float angle =(float)i / segments * 2.0f * PI;
        float x = radius* cos(angle);
        float z= radius * sin(angle);
        glNormal3f(0.0f,1.0f, 0.0f);  
        glVertex3f(x,length, z);
    }
    glEnd();

    // Bottom cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);  
    glVertex3f(0.0f,0.0f,0.0f);  
    for (int i = 0; i <= segments;i++) 
    {
        float angle = (float)i /segments*2.0f*PI;
        float x = radius * cos(angle);
        float z= radius* sin(angle);
        glNormal3f(0.0f, -1.0f, 0.0f);  
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    
    glPopMatrix();
}

void drawPalm(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);

    // Set material properties for lighting
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float skin[] = {1.0f, 0.8f, 0.6f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, skin);

    const int segments = 16;
    const int rings = 8;
    const float radiusX = 0.2f;  
    const float radiusY = 0.2f; 
    const float radiusZ = 0.2f;  

    for (int i =0; i< rings;i++) {
        float phi1 =(float)i / rings * PI;
        float phi2 = (float)(i + 1) / rings * PI;
        
        for (int j = 0; j < segments; j++) 
        {
            float theta1 = (float)j /segments * 2.0f * PI;
            float theta2 = (float)(j + 1) / segments * 2.0f * PI;
            float x1 = radiusX * sin(phi1)* cos(theta1);
            float y1 =radiusY * cos(phi1);
            float z1 = radiusZ* sin(phi1) * sin(theta1);
            
            float x2 =radiusX * sin(phi1) * cos(theta2);
            float y2 = radiusY *cos(phi1);
            float z2 = radiusZ * sin(phi1) *sin(theta2);
            float x3 =radiusX* sin(phi2) * cos(theta1);
            float y3 = radiusY * cos(phi2);
            float z3 = radiusZ *sin(phi2) * sin(theta1);
            
            float x4 =radiusX * sin(phi2) * cos(theta2);
            float y4 = radiusY* cos(phi2);
            float z4 = radiusZ * sin(phi2)* sin(theta2);
            
            // Calculate normals 
            float nx1=x1 / radiusX;
            float ny1 = y1 / radiusY;
            float nz1=z1 / radiusZ;
            float nx2 =x2/radiusX;
            float ny2 = y2 /radiusY;
            float nz2 = z2/radiusZ;
            float nx3 = x3/radiusX;
            float ny3=y3/radiusY;
            float nz3 = z3 / radiusZ;
            float nx4 =x4 /radiusX;
            float ny4=y4/radiusY;
            float nz4 =z4 /radiusZ;
            
            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1,z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2, z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4, y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3,z3);
            glEnd();
        }
    }
    
    glPopMatrix();
}

void drawMickeyHand(float x, float y, float z, int isLeftHand) {
    glPushMatrix();
    glTranslatef(x, y, z);

    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float skin[] = {1.0f, 0.8f, 0.6f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    // Forearm (black)
    glColor3f(0.0f,0.0f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    glPushMatrix();
    glRotatef(180.0f, 0.0f, 0.0f,1.0f);  
    drawForearm(0.0f, 0.0f,0.0f, 1.0f, 0.1f);  
    glPopMatrix();
 
    // Palm (yellow)
    glColor3f(1.0f,1.0f, 0.0f);  
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, skin);
    glPushMatrix();
    glRotatef(180.0f, 0.0f,0.0f, 1.0f);  
    drawPalm(0.0f, 0.9f, 0.0f); 
    glPopMatrix();
    glPopMatrix();
}

void drawMickeyMouse(void) {
    glPushMatrix();

    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float yellow[] = {1.0f, 1.0f, 0.0f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    // Head (black)
    glColor3f(0.0f, 0.0f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);  
    glPushMatrix();
    glTranslatef(0.0f,0.8f, -0.3f);  
    glScalef(0.8f, 0.8f, 0.8f); 

    const int segments= 20;
    const int rings = 10;
    const float radius =1.0f;
    
    for (int i =0; i< rings;i++) {
        float phi1 = (float)i/ rings * PI;
        float phi2 = (float)(i + 1) /rings * PI;
        
        for (int j = 0; j < segments; j++) {
            float theta1 = (float)j / segments * 2.0f * PI;
            float theta2 = (float)(j + 1) /segments* 2.0f * PI;
            float x1 = radius * sin(phi1) * cos(theta1);
            float y1 = radius* cos(phi1);
            float z1 =radius * sin(phi1) * sin(theta1); 
            float x2 =radius * sin(phi1) *cos(theta2);
            float y2 = radius* cos(phi1);
            float z2=radius * sin(phi1)* sin(theta2);
            
            float x3 =radius * sin(phi2) *cos(theta1);
            float y3 = radius *cos(phi2);
            float z3 = radius * sin(phi2)* sin(theta1);
            
            float x4 = radius * sin(phi2)* cos(theta2);
            float y4 =radius* cos(phi2);
            float z4 = radius * sin(phi2) *sin(theta2);

            // Calculate normal 
            float nx1 = x1/radius;
            float ny1 =y1 / radius;
            float nz1 = z1 / radius;
            float nx2 = x2 /radius;
            float ny2=y2 / radius;
            float nz2 = z2 / radius;
            float nx3 = x3 /radius;
            float ny3= y3/ radius;
            float nz3=z3 /radius;
            float nx4 = x4/ radius;
            float ny4= y4 /radius;
            float nz4= z4 /radius;

            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);  
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4, y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glEnd();
        }
    }
    glPopMatrix();
    
    // Eyes (white)
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, white);
    glPushMatrix();
    glTranslatef(-0.25f, 1.0f, 0.3f);  
    glScalef(0.15f, 0.15f, 0.15f);
    const int eyeSegments = 16;
    const int eyeRings = 8;
    const float eyeRadius = 1.0f;
    
    for (int i = 0; i < eyeRings; i++) {
        float phi1 = (float)i / eyeRings * PI;
        float phi2 =(float)(i + 1) / eyeRings * PI;
        for (int j =0; j <eyeSegments; j++) {
            float theta1 =(float)j / eyeSegments * 2.0f * PI;
            float theta2 = (float)(j + 1) / eyeSegments * 2.0f * PI;
            float x1 = eyeRadius * sin(phi1) * cos(theta1);
            float y1 = eyeRadius * cos(phi1);
            float z1 = eyeRadius * sin(phi1) * sin(theta1);           
            float x2= eyeRadius* sin(phi1) * cos(theta2);
            float y2 = eyeRadius * cos(phi1);
            float z2 =eyeRadius *sin(phi1) * sin(theta2);
            float x3 = eyeRadius * sin(phi2) *cos(theta1);
            float y3 =eyeRadius * cos(phi2);
            float z3 = eyeRadius * sin(phi2) * sin(theta1);
            
            float x4 =eyeRadius * sin(phi2) * cos(theta2);
            float y4 = eyeRadius * cos(phi2);
            float z4 = eyeRadius *sin(phi2) * sin(theta2);

            // Calculate normal 
            float nx1 = x1 / eyeRadius;
            float ny1=y1 / eyeRadius;
            float nz1 =z1 / eyeRadius;
            float nx2 = x2 / eyeRadius;
            float ny2 = y2 / eyeRadius;
            float nz2 =z2/ eyeRadius;
            float nx3 = x3 / eyeRadius;
            float ny3 = y3 / eyeRadius;
            float nz3 = z3 / eyeRadius;
            float nx4 =x4 /eyeRadius;
            float ny4= y4 / eyeRadius;
            float nz4=z4 / eyeRadius;

            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1,y1,z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3,y3,z3);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4,y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3,z3);
            glEnd();
        }
    }
    glPopMatrix();
 
    glPushMatrix();
    glTranslatef(0.25f, 1.0f, 0.3f);  
    glScalef(0.15f, 0.15f, 0.15f);
    
    for (int i = 0; i < eyeRings; i++) {
        float phi1 = (float)i / eyeRings * PI;
        float phi2 = (float)(i + 1) / eyeRings * PI;
        
        for (int j = 0;j < eyeSegments; j++) {
            float theta1 = (float)j / eyeSegments * 2.0f * PI;
            float theta2 = (float)(j + 1) / eyeSegments * 2.0f * PI;
            float x1 = eyeRadius * sin(phi1) * cos(theta1);
            float y1 = eyeRadius * cos(phi1);
            float z1 =eyeRadius* sin(phi1) *sin(theta1); 
            float x2 = eyeRadius * sin(phi1)* cos(theta2);
            float y2 = eyeRadius *cos(phi1);
            float z2 =eyeRadius * sin(phi1) * sin(theta2);
            
            float x3 =eyeRadius* sin(phi2) * cos(theta1);
            float y3 = eyeRadius *cos(phi2);
            float z3 = eyeRadius * sin(phi2)* sin(theta1);   
            float x4 = eyeRadius* sin(phi2) * cos(theta2);
            float y4= eyeRadius * cos(phi2);
            float z4 = eyeRadius * sin(phi2) *sin(theta2);

            // Calculate normal 
            float nx1 = x1 /eyeRadius;
            float ny1 = y1 / eyeRadius;
            float nz1 = z1 / eyeRadius;
            float nx2 = x2 / eyeRadius;
            float ny2 = y2 / eyeRadius;
            float nz2 =z2 / eyeRadius;
            float nx3= x3 / eyeRadius;
            float ny3 = y3 / eyeRadius;
            float nz3=z3 / eyeRadius;
            float nx4 = x4 / eyeRadius;
            float ny4 =y4 / eyeRadius;
            float nz4= z4 / eyeRadius;

            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1,z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4,y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glEnd();
        }
    }
    glPopMatrix();
    
    // Mouth (white)
    glColor3f(1.0f,1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, white);
    glPushMatrix();
    glTranslatef(0.0f,0.6f, 0.4f); 
    glRotatef(90.0f,1.0f, 0.0f, 0.0f);  
    glScalef(0.3f, 0.1f,0.1f);
    const int mouthSegments = 32;
    const float mouthRadius= 1.0f;
    
    glBegin(GL_LINE_STRIP);
    for (int i = 0;i <=mouthSegments; i++) {
        float angle = (float)i/ mouthSegments * PI;  
        float x = mouthRadius * cos(angle);
        float y= mouthRadius *sin(angle);
        glVertex3f(x, y, 0.0f);
    }
    glEnd();
    glPopMatrix();
    
    // Left ear (black)
    glColor3f(0.0f,0.0f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    glPushMatrix();
    glTranslatef(-1.2f, 1.0f,-0.3f);  
    glScalef(0.4f,0.4f, 0.4f);  
 
    for (int i =0; i< rings;i++) {
        float phi1 =(float)i / rings * PI;
        float phi2 = (float)(i + 1) /rings * PI;
        
        for (int j = 0; j < segments; j++) {
            float theta1 =(float)j /segments * 2.0f * PI;
            float theta2 = (float)(j + 1) / segments * 2.0f * PI;

            float x1 = radius* sin(phi1) * cos(theta1);
            float y1= radius * cos(phi1);
            float z1 = radius* sin(phi1) *sin(theta1);
            
            float x2 = radius *sin(phi1) * cos(theta2);
            float y2= radius * cos(phi1);
            float z2 = radius *sin(phi1)* sin(theta2);
            
            float x3 = radius * sin(phi2) * cos(theta1);
            float y3= radius* cos(phi2);
            float z3 = radius * sin(phi2)* sin(theta1);
            
            float x4= radius * sin(phi2) *cos(theta2);
            float y4 = radius *cos(phi2);
            float z4= radius* sin(phi2)* sin(theta2);

            // Calculate normal 
            float nx1 = x1 / radius;
            float ny1 = y1 / radius;
            float nz1 = z1 / radius;
            float nx2 = x2 / radius;
            float ny2 = y2 / radius;
            float nz2 = z2 / radius;
            float nx3 =x3 / radius;
            float ny3=y3 / radius;
            float nz3 = z3 / radius;
            float nx4=x4 / radius;
            float ny4 = y4 / radius;
            float nz4=z4 / radius;

            glBegin(GL_TRIANGLES);
            glNormal3f(nx1,ny1, nz1);
            glVertex3f(x1,y1,z1);
            glNormal3f(nx2,ny2,nz2);
            glVertex3f(x2,y2, z2);
            glNormal3f(nx3,ny3,nz3);
            glVertex3f(x3, y3, z3);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2, y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4,y4,z4);
            glNormal3f(nx3,ny3,nz3);
            glVertex3f(x3,y3,z3);
            glEnd();
        }
    }
    glPopMatrix();

    // Right ear (black)
    glColor3f(0.0f, 0.0f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    glPushMatrix();
    glTranslatef(1.2f,1.0f, -0.3f);  
    glScalef(0.4f, 0.4f, 0.4f);  
    
    for (int i =0; i< rings;i++) {
        float phi1 = (float)i / rings * PI;
        float phi2 =(float)(i + 1) / rings * PI;
        
        for (int j = 0; j < segments; j++) {
            float theta1 = (float)j / segments * 2.0f * PI;
            float theta2 = (float)(j + 1) /segments * 2.0f * PI;

            float x1 = radius * sin(phi1) * cos(theta1);
            float y1 = radius * cos(phi1);
            float z1 = radius *sin(phi1) * sin(theta1);
            
            float x2 = radius * sin(phi1) * cos(theta2);
            float y2 =radius * cos(phi1);
            float z2 = radius * sin(phi1) *sin(theta2);
            float x3 = radius * sin(phi2) * cos(theta1);
            float y3 = radius *cos(phi2);
            float z3 = radius *sin(phi2) *sin(theta1);
            
            float x4 = radius *sin(phi2) * cos(theta2);
            float y4 = radius * cos(phi2);
            float z4 = radius *sin(phi2) * sin(theta2);

            // Calculate normal 
            float nx1 = x1 / radius;
            float ny1 = y1 /radius;
            float nz1 = z1 / radius;
            float nx2 = x2/ radius;
            float ny2 = y2 / radius;
            float nz2 = z2 / radius;
            float nx3 = x3/radius;
            float ny3 = y3 / radius;
            float nz3 = z3 / radius;
            float nx4 = x4 / radius;
            float ny4 = y4 / radius;
            float nz4 = z4 /radius;

            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2, y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);   
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4,y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glEnd();
        }
    }
    glPopMatrix();

    // Body (yellow)
    glColor3f(1.0f, 0.84f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, yellow);
    glPushMatrix();
    glTranslatef(0.0f,-0.5f, -0.2f);   

    const int bodySegments = 16;
    const float bodyRadius =0.6f;
    const float bodyHeight = 1.0f;
    for (int i = 0;i < bodySegments;i++) {
        float angle1 = (float)i / bodySegments * 2.0f * PI;
        float angle2 = (float)(i + 1)/ bodySegments * 2.0f * PI;
        
        float x1 = bodyRadius * cos(angle1);
        float z1 = bodyRadius * sin(angle1);
        float x2= bodyRadius* cos(angle2);
        float z2 = bodyRadius* sin(angle2);

        // Calculate normals 
        float nx1 = x1 / bodyRadius;
        float nz1= z1 /bodyRadius;
        float nx2 = x2/ bodyRadius;
        float nz2 =z2 /bodyRadius;

        glBegin(GL_TRIANGLES);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, 0.0f, z1);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2,0.0f, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, bodyHeight, z1);
        
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f, z2);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2,bodyHeight, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, bodyHeight,z1);
        glEnd();
    }
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);  
    glVertex3f(0.0f, bodyHeight, 0.0f);  
    for (int i = 0; i <= bodySegments; i++) {
        float angle = (float)i / bodySegments* 2.0f * PI;
        float x = bodyRadius * cos(angle);
        float z =bodyRadius * sin(angle);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(x, bodyHeight, z);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);  
    glVertex3f(0.0f,0.0f,0.0f);  
    for (int i = 0; i <=bodySegments; i++)
     {
        float angle = (float)i / bodySegments * 2.0f * PI;
        float x = bodyRadius *cos(angle);
        float z = bodyRadius * sin(angle);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    
    glPopMatrix();

    // Shorts (black)
    glColor3f(0.0f,0.0f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    glPushMatrix();
    glTranslatef(0.0f, -1.0f,-0.2f);   
    const int shortsSegments = 16;
    const float shortsRadius =0.5f;
    const float shortsHeight = 0.8f;
    for (int i = 0; i < shortsSegments; i++) {
        float angle1 = (float)i / shortsSegments * 2.0f * PI;
        float angle2= (float)(i + 1)/ shortsSegments * 2.0f * PI;
        
        float x1 = shortsRadius * cos(angle1);
        float z1 = shortsRadius *sin(angle1);
        float x2 = shortsRadius * cos(angle2);
        float z2= shortsRadius * sin(angle2);
        
        // Calculate normals 
        float nx1 = x1 /shortsRadius;
        float nz1 = z1/ shortsRadius;
        float nx2 = x2/shortsRadius;
        float nz2 = z2 /shortsRadius;
        
        glBegin(GL_TRIANGLES);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, 0.0f, z1);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f,z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, shortsHeight, z1);
        
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f, z2);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, shortsHeight, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1,shortsHeight, z1);
        glEnd();
    }

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);  
    glVertex3f(0.0f, shortsHeight, 0.0f);  
    for (int i = 0; i <= shortsSegments; i++) {
        float angle = (float)i /shortsSegments * 2.0f * PI;
        float x= shortsRadius * cos(angle);
        float z = shortsRadius * sin(angle);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(x, shortsHeight, z);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);  
    glVertex3f(0.0f,0.0f,0.0f);  
    for (int i = 0; i <= shortsSegments; i++) {
        float angle = (float)i / shortsSegments * 2.0f * PI;
        float x = shortsRadius * cos(angle);
        float z = shortsRadius* sin(angle);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    glPopMatrix();
    
    // Left leg (black)
    glColor3f(0.0f, 0.0f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    glPushMatrix();
    glTranslatef(-0.2f, -1.6f, -0.3f);  
 
    const int legSegments = 16;
    const float legRadius = 0.15f;
    const float legHeight = 0.7f;
    for (int i = 0; i < legSegments; i++) {
        float angle1 = (float)i / legSegments * 2.0f * PI;
        float angle2 = (float)(i + 1) /legSegments * 2.0f * PI;
        
        float x1 = legRadius * cos(angle1);
        float z1= legRadius * sin(angle1);
        float x2 = legRadius* cos(angle2);
        float z2 = legRadius * sin(angle2);

        // Calculate normals 
        float nx1 =x1 / legRadius;
        float nz1 = z1 / legRadius;
        float nx2 = x2 / legRadius;
        float nz2 =z2 / legRadius;

        glBegin(GL_TRIANGLES);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, 0.0f, z1);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2,0.0f, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, legHeight, z1);
        
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f, z2);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, legHeight, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, legHeight, z1);
        glEnd();
    }

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f,1.0f, 0.0f);  
    glVertex3f(0.0f, legHeight,0.0f);  
    for (int i = 0; i <= legSegments; i++) {
        float angle = (float)i/ legSegments *2.0f * PI;
        float x = legRadius * cos(angle);
        float z = legRadius *sin(angle);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(x, legHeight, z);
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);  
    glVertex3f(0.0f,0.0f,0.0f);  
    for (int i = 0; i <= legSegments;i++) {
        float angle = (float)i /legSegments *2.0f * PI;
        float x = legRadius* cos(angle);
        float z = legRadius * sin(angle);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    
    glPopMatrix();

    // Right leg (black)
    glColor3f(0.0f, 0.0f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    glPushMatrix();
    glTranslatef(0.2f, -1.6f, -0.3f);  
   
    for (int i = 0; i < legSegments;i++) {
        float angle1 = (float)i /legSegments * 2.0f *PI;
        float angle2 =(float)(i + 1)/ legSegments* 2.0f * PI;
        
        float x1= legRadius * cos(angle1);
        float z1 = legRadius* sin(angle1);
        float x2 = legRadius * cos(angle2);
        float z2 = legRadius *sin(angle2);

        // Calculate normals 
        float nx1 = x1/ legRadius;
        float nz1 = z1 / legRadius;
        float nx2 = x2 / legRadius;
        float nz2 = z2 /legRadius;

        glBegin(GL_TRIANGLES);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1,0.0f, z1);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, legHeight, z1);
        
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f,z2);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, legHeight, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1,legHeight, z1);
        glEnd();
    }
 
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);  
    glVertex3f(0.0f, legHeight, 0.0f);  
    for (int i = 0; i<= legSegments; i++) {
        float angle = (float)i/ legSegments * 2.0f * PI;
        float x = legRadius * cos(angle);
        float z= legRadius * sin(angle);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(x, legHeight, z);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);  
    glVertex3f(0.0f,0.0f,0.0f);  
    for (int i = 0; i <= legSegments; i++) {
        float angle = (float)i / legSegments * 2.0f * PI;
        float x = legRadius * cos(angle);
        float z = legRadius* sin(angle);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    
    glPopMatrix();
    
    // Left shoe (yellow)
    glColor3f(1.0f,1.0f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, yellow);
    glPushMatrix();
    glTranslatef(-0.2f, -1.6f, -0.3f);  
    const int shoeSegments = 16;
    const int shoeRings = 8;
    const float shoeRadiusX =0.15f;  
    const float shoeRadiusZ = 0.2f;  
    const float shoeHeight = 0.2f;

    for (int i = 0; i < shoeRings; i++) {
        float phi1 = (float)i / shoeRings* PI / 2.0f;  
        float phi2 = (float)(i + 1) / shoeRings * PI / 2.0f;
        
        for (int j = 0; j < shoeSegments; j++) {
            float theta1 = (float)j / shoeSegments * 2.0f * PI;
            float theta2 = (float)(j + 1) / shoeSegments * 2.0f * PI;

            float x1 =shoeRadiusX * sin(phi1) * cos(theta1);
            float y1 =shoeHeight * cos(phi1);
            float z1 = shoeRadiusZ * sin(phi1) * sin(theta1);
            float x2 = shoeRadiusX * sin(phi1) *cos(theta2);
            float y2 = shoeHeight * cos(phi1);
            float z2 = shoeRadiusZ * sin(phi1) * sin(theta2);
            
            float x3 = shoeRadiusX* sin(phi2) * cos(theta1);
            float y3 =shoeHeight * cos(phi2);
            float z3 = shoeRadiusZ* sin(phi2) * sin(theta1);
            
            float x4 = shoeRadiusX * sin(phi2)*cos(theta2);
            float y4= shoeHeight * cos(phi2);
            float z4 = shoeRadiusZ * sin(phi2)* sin(theta2);
        
            // Calculate normals 
            float nx1 = x1 / shoeRadiusX;
            float ny1 = y1 / shoeHeight;
            float nz1 = z1 / shoeRadiusZ;
            float nx2=x2 / shoeRadiusX;
            float ny2 = y2 / shoeHeight;
            float nz2= z2 / shoeRadiusZ;
            float nx3 = x3 / shoeRadiusX;
            float ny3 = y3 / shoeHeight;
            float nz3 =z3 / shoeRadiusZ;
            float nx4 = x4 / shoeRadiusX;
            float ny4 = y4 / shoeHeight;
            float nz4 =z4 / shoeRadiusZ;

            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1,z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4,y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glEnd();
        }
    }
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f); 
    glVertex3f(0.0f,0.0f,0.0f);  
    for (int i = 0; i <=shoeSegments; i++) {
        float angle = (float)i / shoeSegments * 2.0f * PI;
        float x =shoeRadiusX * cos(angle);
        float z = shoeRadiusZ* sin(angle);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    
    glPopMatrix();
 
    // Right shoe (yellow)
    glColor3f(1.0f,1.0f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, yellow);
    glPushMatrix();
    glTranslatef(0.2f,-1.6f, -0.3f);  

    for (int i = 0; i < shoeRings; i++) {
        float phi1 = (float)i /shoeRings * PI / 2.0f;  
        float phi2 = (float)(i + 1) / shoeRings *PI / 2.0f;
        
        for (int j = 0; j < shoeSegments; j++) {
            float theta1 = (float)j / shoeSegments * 2.0f *PI;
            float theta2 = (float)(j + 1) /shoeSegments * 2.0f * PI;
            

            float x1 =shoeRadiusX * sin(phi1) * cos(theta1);
            float y1 = shoeHeight * cos(phi1);
            float z1 = shoeRadiusZ *sin(phi1) * sin(theta1);
            
            float x2 = shoeRadiusX * sin(phi1) * cos(theta2);
            float y2 =shoeHeight * cos(phi1);
            float z2 = shoeRadiusZ * sin(phi1) * sin(theta2);
            
            float x3 = shoeRadiusX * sin(phi2) * cos(theta1);
            float y3 = shoeHeight *cos(phi2);
            float z3 = shoeRadiusZ * sin(phi2) *sin(theta1);
            
            float x4 = shoeRadiusX * sin(phi2) * cos(theta2);
            float y4 =shoeHeight * cos(phi2);
            float z4 = shoeRadiusZ * sin(phi2) * sin(theta2);

            // Calculate normals 
            float nx1 = x1 /shoeRadiusX;
            float ny1 = y1 / shoeHeight;
            float nz1 = z1 / shoeRadiusZ;
            float nx2 = x2 /shoeRadiusX;
            float ny2 = y2/ shoeHeight;
            float nz2 = z2 / shoeRadiusZ;
            float nx3 =x3 / shoeRadiusX;
            float ny3=y3 / shoeHeight;
            float nz3 =z3 / shoeRadiusZ;
            float nx4 = x4 / shoeRadiusX;
            float ny4 = y4 / shoeHeight;
            float nz4 = z4/ shoeRadiusZ;

            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4, y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3,y3, z3);
            glEnd();
        }
    }

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);  
    glVertex3f(0.0f,0.0f,0.0f);  
    for (int i = 0; i <= shoeSegments; i++) {
        float angle =(float)i / shoeSegments * 2.0f * PI;
        float x = shoeRadiusX * cos(angle);
        float z = shoeRadiusZ *sin(angle);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.6f, 0.0f, -0.3f);  
    glRotatef(-30.0f, 0.0f, 0.0f, 1.0f);  
    drawMickeyHand(0.0f, 0.0f, 0.0f, 1);  
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.6f, 0.0f, -0.3f);  
    glRotatef(30.0f, 0.0f, 0.0f, 1.0f);  
    drawMickeyHand(0.0f, 0.0f, 0.0f, 0);  
    glPopMatrix();
    
    glPopMatrix();
}

void drawMickeyMouseVariant(void) {
    glPushMatrix();
 
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    float lightBlue[] = {0.5f, 0.8f, 1.0f, 1.0f};
    
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    // Head (white)
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, white);  
    glPushMatrix();
    glTranslatef(0.0f, 0.8f, -0.3f);  
    glScalef(0.8f, 0.8f, 0.8f); 

    const int segments = 20;
    const int rings = 10;
    const float radius = 1.0f;
    
    for (int i =0; i< rings;i++) {
        float phi1 = (float)i / rings * PI;
        float phi2 = (float)(i + 1) / rings * PI;
        
        for (int j = 0; j < segments; j++) {
            float theta1 = (float)j / segments * 2.0f * PI;
            float theta2 = (float)(j + 1) / segments * 2.0f * PI;
            float x1 = radius * sin(phi1) * cos(theta1);
            float y1 =radius * cos(phi1);
            float z1 = radius * sin(phi1)* sin(theta1);
            float x2 = radius * sin(phi1) * cos(theta2);
            float y2 = radius* cos(phi1);
            float z2=radius * sin(phi1)* sin(theta2);
            float x3 = radius * sin(phi2) * cos(theta1);
            float y3= radius * cos(phi2);
            float z3 = radius * sin(phi2)* sin(theta1);
            float x4 = radius * sin(phi2) * cos(theta2);
            float y4 =radius * cos(phi2);
            float z4 = radius *sin(phi2) *sin(theta2);

            // Calculate normals 
            float nx1 = x1 /radius;
            float ny1=y1 / radius;
            float nz1= z1 / radius;
            float nx2 =x2 / radius;
            float ny2 = y2 / radius;
            float nz2 = z2 / radius;
            float nx3 = x3 / radius;
            float ny3 =y3 / radius;
            float nz3 = z3 / radius;
            float nx4 = x4 / radius;
            float ny4 = y4 / radius;
            float nz4 = z4 / radius;

            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4, y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glEnd();
        }
    }
    glPopMatrix();
    
    // Left eye (black)
    glColor3f(0.0f, 0.0f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);  
    glPushMatrix();
    glTranslatef(-0.25f, 1.0f, 0.3f);  
    glScalef(0.15f, 0.15f, 0.15f);
    
    const int eyeSegments = 16;
    const int eyeRings = 8;
    const float eyeRadius = 1.0f;
    
    for (int i = 0; i < eyeRings; i++) {
        float phi1 = (float)i / eyeRings * PI;
        float phi2 = (float)(i + 1) / eyeRings * PI;
        
        for (int j = 0; j < eyeSegments; j++) {
            float theta1 = (float)j / eyeSegments * 2.0f * PI;
            float theta2 = (float)(j + 1) / eyeSegments * 2.0f * PI;
            float x1 = eyeRadius * sin(phi1) * cos(theta1);
            float y1 = eyeRadius* cos(phi1);
            float z1 = eyeRadius * sin(phi1) *sin(theta1);
            float x2 = eyeRadius * sin(phi1) * cos(theta2);
            float y2 = eyeRadius * cos(phi1);
            float z2 = eyeRadius* sin(phi1) * sin(theta2);
            
            float x3 = eyeRadius * sin(phi2) * cos(theta1);
            float y3 =eyeRadius * cos(phi2);
            float z3 = eyeRadius * sin(phi2) * sin(theta1);
            
            float x4 = eyeRadius * sin(phi2) * cos(theta2);
            float y4 =eyeRadius * cos(phi2);
            float z4 = eyeRadius * sin(phi2) *sin(theta2);

            // Calculate normals 
            float nx1 = x1 / eyeRadius;
            float ny1 = y1/eyeRadius;
            float nz1 = z1 / eyeRadius;
            float nx2 = x2/eyeRadius;
            float ny2 = y2/eyeRadius;
            float nz2 = z2 / eyeRadius;
            float nx3 =x3 / eyeRadius;
            float ny3= y3 / eyeRadius;
            float nz3 =z3 / eyeRadius;
            float nx4= x4 / eyeRadius;
            float ny4= y4 / eyeRadius;
            float nz4 =z4 / eyeRadius;

            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3,y3, z3);
            
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4, y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glEnd();
        }
    }
    glPopMatrix();
    
    // Right eye (black)
    glPushMatrix();
    glTranslatef(0.25f, 1.0f, 0.3f);  
    glScalef(0.15f, 0.15f, 0.15f);
    
    for (int i = 0; i < eyeRings; i++) {
        float phi1 = (float)i / eyeRings * PI;
        float phi2 = (float)(i + 1) / eyeRings * PI;
        
        for (int j = 0; j < eyeSegments; j++) {
            float theta1 = (float)j / eyeSegments * 2.0f * PI;
            float theta2 =(float)(j + 1) / eyeSegments * 2.0f * PI;
            float x1 =eyeRadius * sin(phi1) * cos(theta1);
            float y1=eyeRadius * cos(phi1);
            float z1= eyeRadius * sin(phi1) * sin(theta1);
            float x2=eyeRadius *sin(phi1) * cos(theta2);
            float y2=eyeRadius * cos(phi1);
            float z2=eyeRadius * sin(phi1) * sin(theta2);
            
            float x3 = eyeRadius *sin(phi2) * cos(theta1);
            float y3= eyeRadius * cos(phi2);
            float z3 = eyeRadius * sin(phi2) *sin(theta1);
            float x4 = eyeRadius * sin(phi2) * cos(theta2);
            float y4 = eyeRadius * cos(phi2);
            float z4 = eyeRadius*sin(phi2) * sin(theta2);

            // Calculate normals 
            float nx1 = x1 / eyeRadius;
            float ny1 = y1 / eyeRadius;
            float nz1 = z1 / eyeRadius;
            float nx2 =x2 / eyeRadius;
            float ny2 = y2 / eyeRadius;
            float nz2= z2 / eyeRadius;
            float nx3 = x3 / eyeRadius;
            float ny3 =y3 / eyeRadius;
            float nz3 = z3 / eyeRadius;
            float nx4 = x4 / eyeRadius;
            float ny4 = y4 / eyeRadius;
            float nz4 = z4 / eyeRadius;
            
            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3,z3);
            
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4, y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3,y3, z3);
            glEnd();
        }
    }
    glPopMatrix();
    
    // Mouth
    glColor3f(0.0f, 0.0f, 0.0f);  
    glPushMatrix();
    glTranslatef(0.0f, 0.6f, 0.3f); 
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f); 
    glScalef(0.3f, 0.1f, 0.1f);
    
    const int mouthSegments = 32;
    const float mouthRadius = 1.0f;
 
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= mouthSegments; i++) {
        float angle = (float)i / mouthSegments * PI;  
        float x = mouthRadius * cos(angle);
        float y = mouthRadius * sin(angle);
        glVertex3f(x, y, 0.0f);
    }
    glEnd();
    
    glPopMatrix();
    
    // Left ear (white)
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, white);
    glPushMatrix();
    glTranslatef(-1.2f, 1.0f, -0.3f);  
    glScalef(0.4f, 0.4f, 0.4f);  
 
    for (int i =0; i< rings;i++) {
        float phi1 = (float)i / rings * PI;
        float phi2 = (float)(i + 1) / rings * PI;
        
        for (int j = 0; j < segments; j++) {
            float theta1 = (float)j / segments * 2.0f * PI;
            float theta2 = (float)(j + 1) /segments * 2.0f *PI;

            float x1= radius * sin(phi1) * cos(theta1);
            float y1 = radius* cos(phi1);
            float z1 = radius *sin(phi1) * sin(theta1);
            float x2= radius * sin(phi1) * cos(theta2);
            float y2=radius * cos(phi1);
            float z2 =radius* sin(phi1) * sin(theta2);
            
            float x3= radius* sin(phi2) * cos(theta1);
            float y3 = radius * cos(phi2);
            float z3 =radius *sin(phi2) * sin(theta1); 
            float x4 = radius * sin(phi2) * cos(theta2);
            float y4 = radius * cos(phi2);
            float z4= radius*sin(phi2) *sin(theta2);
            
            // Calculate normals 
            float nx1 = x1 / radius;
            float ny1 = y1 / radius;
            float nz1 =z1 / radius;
            float nx2 = x2/radius;
            float ny2 = y2 / radius;
            float nz2=z2 / radius;
            float nx3 = x3 / radius;
            float ny3 = y3 / radius;
            float nz3 = z3 / radius;
            float nx4=x4 / radius;
            float ny4 = y4 / radius;
            float nz4=z4/radius;
            
            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1,z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4,y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glEnd();
        }
    }
    glPopMatrix();

    // Right ear (white)
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, white);
    glPushMatrix();
    glTranslatef(1.2f, 1.0f, -0.3f);  
    glScalef(0.4f,0.4f, 0.4f);  
    
    for (int i = 0;i < rings; i++) {
        float phi1 =(float)i / rings * PI;
        float phi2 = (float)(i + 1) / rings * PI;
        
        for (int j = 0; j < segments; j++) {
            float theta1 = (float)j / segments * 2.0f * PI;
            float theta2 = (float)(j + 1) / segments * 2.0f * PI;
            float x1 = radius *sin(phi1) * cos(theta1);
            float y1 = radius * cos(phi1);
            float z1 = radius*sin(phi1) * sin(theta1);
            float x2 = radius* sin(phi1) * cos(theta2);
            float y2 = radius * cos(phi1);
            float z2=radius * sin(phi1)* sin(theta2);
            float x3 = radius * sin(phi2) * cos(theta1);
            float y3 = radius * cos(phi2);
            float z3 = radius * sin(phi2) * sin(theta1);
            
            float x4 = radius * sin(phi2) * cos(theta2);
            float y4 = radius * cos(phi2);
            float z4= radius *sin(phi2) *sin(theta2);
            
            // Calculate normals 
            float nx1 = x1 / radius;
            float ny1 = y1 / radius;
            float nz1 = z1 / radius;
            float nx2 = x2 /radius;
            float ny2 = y2/ radius;
            float nz2 = z2 / radius;
            float nx3 =x3 / radius;
            float ny3 = y3 / radius;
            float nz3=z3 / radius;
            float nx4 = x4 / radius;
            float ny4=y4 / radius;
            float nz4 = z4 / radius;
            
            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4, y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glEnd();
        }
    }
    glPopMatrix();
    
    // Body 
    glColor3f(0.5f, 0.8f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, lightBlue);  
    glPushMatrix();
    glTranslatef(0.0f, -0.5f, -0.2f);   

    const int bodySegments = 16;
    const float bodyRadius = 0.6f;
    const float bodyHeight = 1.0f;
    for (int i = 0; i < bodySegments; i++) {
        float angle1 = (float)i / bodySegments * 2.0f * PI;
        float angle2 = (float)(i + 1) / bodySegments * 2.0f * PI;
        
        float x1 = bodyRadius *cos(angle1);
        float z1 = bodyRadius * sin(angle1);
        float x2 =bodyRadius * cos(angle2);
        float z2 = bodyRadius * sin(angle2);

        // Calculate normals 
        float nx1 = x1 / bodyRadius;
        float nz1 =z1 / bodyRadius;
        float nx2=x2/bodyRadius;
        float nz2 = z2/bodyRadius;
        
        glBegin(GL_TRIANGLES);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, 0.0f, z1);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1,bodyHeight, z1);
        
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f, z2);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, bodyHeight, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, bodyHeight, z1);
        glEnd();
    }

    // Top cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, bodyHeight, 0.0f);  
    for (int i = 0; i<= bodySegments; i++) {
        float angle = (float)i / bodySegments * 2.0f * PI;
        float x = bodyRadius * cos(angle);
        float z = bodyRadius *sin(angle);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(x, bodyHeight, z);
    }
    glEnd();

    // Bottom cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.0f,0.0f,0.0f);  
    for (int i = 0; i <= bodySegments; i++) {
        float angle = (float)i / bodySegments * 2.0f * PI;
        float x =bodyRadius * cos(angle);
        float z = bodyRadius*sin(angle);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();

    glPopMatrix();
    
    // Shorts (white)
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, white);
    glPushMatrix();
    glTranslatef(0.0f, -1.0f, -0.2f);   
    const int shortsSegments = 16;
    const float shortsRadius = 0.5f;
    const float shortsHeight = 0.8f;
    for (int i = 0; i < shortsSegments; i++) {
        float angle1 =(float)i / shortsSegments* 2.0f* PI;
        float angle2 = (float)(i + 1)/ shortsSegments *2.0f * PI;
        
        float x1 = shortsRadius *cos(angle1);
        float z1 = shortsRadius * sin(angle1);
        float x2 = shortsRadius* cos(angle2);
        float z2 =shortsRadius * sin(angle2);

        // Calculate normals 
        float nx1 = x1 / shortsRadius;
        float nz1=z1/shortsRadius;
        float nx2=x2 /shortsRadius;
        float nz2 = z2/ shortsRadius;
        
        glBegin(GL_TRIANGLES);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, 0.0f, z1);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, shortsHeight, z1);
        
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f, z2);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, shortsHeight, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, shortsHeight, z1);
        glEnd();
    }

    // Top cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f,shortsHeight, 0.0f);  
    for (int i = 0;i <= shortsSegments; i++) {
        float angle = (float)i /shortsSegments * 2.0f * PI;
        float x = shortsRadius* cos(angle);
        float z= shortsRadius *sin(angle);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(x, shortsHeight, z);
    }
    glEnd();
    
    // Bottom cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.0f,0.0f,0.0f);  
    for (int i = 0; i <= shortsSegments; i++) {
        float angle =(float)i / shortsSegments * 2.0f * PI;
        float x = shortsRadius * cos(angle);
        float z = shortsRadius * sin(angle);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    
    glPopMatrix();
    
    // Left leg 
    glColor3f(0.5f, 0.8f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, lightBlue);
    glPushMatrix();
    glTranslatef(-0.2f, -1.6f, -0.3f);  

    const int legSegments = 16;
    const float legRadius= 0.15f;
    const float legHeight = 0.7f;
    
    for (int i = 0; i < legSegments; i++) {
        float angle1 = (float)i/ legSegments * 2.0f * PI;
        float angle2 = (float)(i + 1) / legSegments * 2.0f * PI;
        
        float x1 = legRadius * cos(angle1);
        float z1=legRadius * sin(angle1);
        float x2 = legRadius * cos(angle2);
        float z2 = legRadius * sin(angle2);

        // Calculate normals 
        float nx1 = x1 / legRadius;
        float nz1 =z1 / legRadius;
        float nx2 =x2/legRadius;
        float nz2=z2 / legRadius;
        
        glBegin(GL_TRIANGLES);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, 0.0f, z1);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, legHeight, z1);
        
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f, z2);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, legHeight, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, legHeight, z1);
        glEnd();
    }

    // Top cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, legHeight, 0.0f);  
    for (int i = 0; i <= legSegments; i++) {
        float angle = (float)i / legSegments * 2.0f * PI;
        float x = legRadius * cos(angle);
        float z = legRadius * sin(angle);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(x, legHeight, z);
    }
    glEnd();
    
    // Bottom cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.0f,0.0f,0.0f);  
    for (int i = 0; i <= legSegments; i++) {
        float angle = (float)i / legSegments * 2.0f * PI;
        float x = legRadius * cos(angle);
        float z = legRadius * sin(angle);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    glPopMatrix();
    
    // Right leg 
    glColor3f(0.5f, 0.8f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, lightBlue);
    glPushMatrix();
    glTranslatef(0.2f,-1.6f, -0.3f);  
   
    for (int i = 0; i < legSegments; i++) {
        float angle1 = (float)i / legSegments * 2.0f * PI;
        float angle2 = (float)(i + 1)/ legSegments * 2.0f * PI;
        
        float x1 = legRadius* cos(angle1);
        float z1=legRadius * sin(angle1);
        float x2 = legRadius * cos(angle2);
        float z2 = legRadius * sin(angle2);

        // Calculate normals 
        float nx1 =x1 / legRadius;
        float nz1 =z1/legRadius;
        float nx2=x2 / legRadius;
        float nz2=z2 / legRadius;
        
        glBegin(GL_TRIANGLES);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, 0.0f, z1);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2,0.0f, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, legHeight, z1);
        
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2, 0.0f, z2);
        glNormal3f(nx2, 0.0f, nz2);
        glVertex3f(x2,legHeight, z2);
        glNormal3f(nx1, 0.0f, nz1);
        glVertex3f(x1, legHeight,z1);
        glEnd();
    }
 
    // Top cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, legHeight, 0.0f);  
    for (int i = 0; i <= legSegments; i++) {
        float angle= (float)i / legSegments* 2.0f * PI;
        float x = legRadius * cos(angle);
        float z =legRadius *sin(angle);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(x, legHeight, z);
    }
    glEnd();
    
    // Bottom cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.0f,0.0f,0.0f);  
    for (int i= 0; i <= legSegments; i++) {
        float angle = (float)i /legSegments * 2.0f * PI;
        float x =legRadius* cos(angle);
        float z= legRadius * sin(angle);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    
    glPopMatrix();
    
    // Left shoe
    glColor3f(0.0f,0.0f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);  
    glPushMatrix();
    glTranslatef(-0.2f, -1.6f,-0.3f);  
    const int shoeSegments = 16;
    const int shoeRings = 8;
    const float shoeRadiusX = 0.15f;  
    const float shoeRadiusZ = 0.2f;  
    const float shoeHeight= 0.2f;

    for (int i = 0; i<shoeRings; i++) {
        float phi1 = (float)i /shoeRings * PI / 2.0f;  
        float phi2 =(float)(i + 1) /shoeRings * PI/ 2.0f;
        
        for (int j = 0; j < shoeSegments; j++) {
            float theta1 = (float)j /shoeSegments * 2.0f * PI;
            float theta2 = (float)(j + 1) / shoeSegments * 2.0f * PI;
            float x1 = shoeRadiusX * sin(phi1) * cos(theta1);
            float y1 =shoeHeight * cos(phi1);
            float z1 = shoeRadiusZ * sin(phi1) * sin(theta1);
            float x2=shoeRadiusX* sin(phi1) * cos(theta2);
            float y2 = shoeHeight * cos(phi1);
            float z2 =shoeRadiusZ * sin(phi1)* sin(theta2);
            
            float x3 = shoeRadiusX * sin(phi2) * cos(theta1);
            float y3 = shoeHeight *cos(phi2);
            float z3=shoeRadiusZ * sin(phi2) *sin(theta1);
            float x4 = shoeRadiusX*sin(phi2) * cos(theta2);
            float y4=shoeHeight * cos(phi2);
            float z4 =shoeRadiusZ * sin(phi2) * sin(theta2);
        
            // Calculate normals 
            float nx1 = x1 / shoeRadiusX;
            float ny1 = y1 / shoeHeight;
            float nz1 =z1 / shoeRadiusZ;
            float nx2 = x2 / shoeRadiusX;
            float ny2= y2 / shoeHeight;
            float nz2 = z2 / shoeRadiusZ;
            float nx3=x3 / shoeRadiusX;
            float ny3 = y3 / shoeHeight;
            float nz3 =z3/shoeRadiusZ;
            float nx4 = x4 / shoeRadiusX;
            float ny4=y4 / shoeHeight;
            float nz4 = z4/shoeRadiusZ;
            
            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);  
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4, y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glEnd();
        }
    }

    // Bottom cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.0f,0.0f,0.0f);  
    for (int i = 0; i<= shoeSegments; i++) {
        float angle = (float)i /shoeSegments * 2.0f * PI;
        float x = shoeRadiusX * cos(angle);
        float z= shoeRadiusZ * sin(angle);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    
    glPopMatrix();

    // Right shoe (black)
    glColor3f(0.0f,0.0f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    glPushMatrix();
    glTranslatef(0.2f, -1.6f, -0.3f);  

    for (int i = 0; i < shoeRings; i++) {
        float phi1 = (float)i / shoeRings * PI / 2.0f;  
        float phi2 =(float)(i + 1)/ shoeRings* PI / 2.0f;
        
        for (int j = 0; j < shoeSegments; j++) {
            float theta1 = (float)j / shoeSegments * 2.0f * PI;
            float theta2 = (float)(j + 1) / shoeSegments * 2.0f * PI;
            
            float x1 = shoeRadiusX * sin(phi1) * cos(theta1);
            float y1 =shoeHeight * cos(phi1);
            float z1 = shoeRadiusZ *sin(phi1) * sin(theta1);
            
            float x2 =shoeRadiusX * sin(phi1) * cos(theta2);
            float y2= shoeHeight * cos(phi1);
            float z2 =shoeRadiusZ *sin(phi1) *sin(theta2);
            
            float x3 = shoeRadiusX * sin(phi2) * cos(theta1);
            float y3 =shoeHeight * cos(phi2);
            float z3 = shoeRadiusZ * sin(phi2)*sin(theta1);
            float x4 = shoeRadiusX *sin(phi2) * cos(theta2);
            float y4= shoeHeight * cos(phi2);
            float z4 = shoeRadiusZ *sin(phi2) * sin(theta2);
            // Calculate normals 
            float nx1 =x1 / shoeRadiusX;
            float ny1 = y1 / shoeHeight;
            float nz1 = z1 / shoeRadiusZ;
            float nx2= x2 / shoeRadiusX;
            float ny2 = y2 / shoeHeight;
            float nz2=z2 / shoeRadiusZ;
            float nx3 = x3 / shoeRadiusX;
            float ny3 = y3 / shoeHeight;
            float nz3=z3/ shoeRadiusZ;
            float nx4 = x4 /shoeRadiusX;
            float ny4 = y4/ shoeHeight;
            float nz4 = z4/shoeRadiusZ;
            
            glBegin(GL_TRIANGLES);
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2,y2,z2);
            glNormal3f(nx4, ny4, nz4);
            glVertex3f(x4, y4, z4);
            glNormal3f(nx3, ny3, nz3);
            glVertex3f(x3, y3, z3);
            glEnd();
        }
    }

    // Bottom cap
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.0f,0.0f,0.0f);  
    for (int i = 0; i <= shoeSegments; i++) {
        float angle = (float)i / shoeSegments * 2.0f * PI;
        float x = shoeRadiusX * cos(angle);
        float z = shoeRadiusZ * sin(angle);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    
    glPopMatrix();
    
    // Arms 
    glColor3f(0.5f, 0.8f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, lightBlue);  
    glPushMatrix();
    glTranslatef(-0.6f, 0.0f, -0.3f);  
    glRotatef(-30.0f, 0.0f, 0.0f, 1.0f);  
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.0f);
    glColor3f(0.0f, 0.0f, 0.0f);
    glPushMatrix();
    glRotatef(180.0f, 0.0f, 0.0f, 1.0f);  
    drawForearm(0.0f, 0.0f, 0.0f, 1.0f, 0.1f);  
    glPopMatrix();
    glColor3f(0.5f, 0.8f, 1.0f);  
    glPushMatrix();
    glRotatef(180.0f, 0.0f, 0.0f, 1.0f);  
    drawPalm(0.0f, 0.9f, 0.0f); 
    glPopMatrix();
    
    glPopMatrix();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.6f, 0.0f, -0.3f);  
    glRotatef(30.0f, 0.0f, 0.0f, 1.0f);  
    
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.0f);
    
    glColor3f(0.0f, 0.0f, 0.0f);
    glPushMatrix();
    glRotatef(180.0f, 0.0f, 0.0f, 1.0f);  
    drawForearm(0.0f, 0.0f, 0.0f, 1.0f, 0.1f);  
    glPopMatrix();
    glColor3f(0.5f, 0.8f, 1.0f);  
    glPushMatrix();
    glRotatef(180.0f, 0.0f, 0.0f, 1.0f);  
    drawPalm(0.0f, 0.9f, 0.0f); 
    glPopMatrix();
    glPopMatrix();
    glPopMatrix();
    glPopMatrix();
}

// Fireworks 
void updateFireworks(float deltaTime) {
    float currentTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    
    // Launch fireworks 
    if (fireworksEnabled && currentTime - lastFireworkTime > fireworkInterval) 
    {
        float x = -5.0f + (rand() % 100) / 10.0f;  
        float y = FIREWORK_LAUNCH_HEIGHT;
        float z = -20.0f - (rand() % 100) / 10.0f;  
        launchFirework(x, y, z);
        lastFireworkTime = currentTime;
    }
    for (int i = 0; i < MAX_FIREWORKS; i++) 
    {
        if (fireworks[i].active)
        {
            Firework* fw =&fireworks[i];
            
            // Check if firework should explode
            if (!fw->exploded && currentTime >= fw->explosionTime) 
            {
                createFireworkParticles(i, fw->particles[0].x, fw->particles[0].y, fw->particles[0].z);
                fw->exploded = 1;
                playExplosionSound();
            }
            
            // Update particles
            for (int j = 0; j < fw->numParticles; j++) 
            {
                if (fw->particles[j].active) 
                {
                    FireworkParticle* p = &fw->particles[j];
                    p->x += p->vx * deltaTime;
                    p->y += p->vy * deltaTime;
                    p->z +=p->vz *deltaTime;
                    if (fw->exploded) 
                    {
                        p->vy -= 9.8f*deltaTime;
                        p->vx *= 0.998f;
                        p->vy *= 0.998f;
                        p->vz *= 0.998f; 
                        // trail length
                        p->trailLength += sqrt(p->vx*p->vx + p->vy*p->vy + p->vz*p->vz)*deltaTime;
                    }
                    
                    if (fw->exploded) 
                    {
                        p->life-=deltaTime;
                        if (p->life > 0.0f) 
                        {
                            p->alpha = p->life / p->maxLife;
                            if (p->life < p->maxLife * 0.1f) {
                                p->alpha = (p->life / (p->maxLife *0.1f)) * 0.1f;
                            }
                        } else {
                            p->alpha = 0.0f;
                        }
                        p->size *= 0.999f;
                        if (p->size < 0.01f) {
                            p->active = 0;
                        }
                    }
                    
                    if (p->life <= 0.0f) {
                        p->active = 0;
                    }
                }
            }
            
            int allDead = 1;
            for (int j = 0; j < fw->numParticles; j++) 
            {
                if (fw->particles[j].active) {
                    allDead = 0;
                    break;
                }
            }
            
            if (allDead && fw->exploded) {
                fw->active = 0;
            }
        }
    }
}

// Fireworks 
void drawFireworks() {
    int hasActiveFireworks = 0;
    for (int i = 0; i < MAX_FIREWORKS; i++) 
    {
        if (fireworks[i].active) {
            hasActiveFireworks = 1;
            break;
        }
    }

    if (!fireworksEnabled && !hasActiveFireworks) 
    {
        return;
    }
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushMatrix();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_COLOR_MATERIAL);  
    
    for (int i = 0; i <MAX_FIREWORKS; i++)
     {
        if (fireworks[i].active) 
        {
            for (int j = 0; j < fireworks[i].numParticles; j++) 
            {
                if (fireworks[i].particles[j].active) {
                    FireworkParticle* p = &fireworks[i].particles[j];
                    if (j == 0 && !fireworks[i].exploded) 
                    {
                        glPushMatrix();
                        float trailLength = 0.3f;  
                        // Calculate trail start position 
                        float trailStartX =p->x - p->vx *trailLength;
                        float trailStartY = p->y - p->vy *trailLength;
                        float trailStartZ = p->z -p->vz * trailLength;
                        
                        // Draw trail as a line with fading 
                        glLineWidth(3.0f);  
                        glBegin(GL_LINES);
                            glColor4f(1.0f, 0.5f, 0.2f, 0.4f);  
                            glVertex3f(trailStartX, trailStartY, trailStartZ);
                            glColor4f(1.0f, 0.9f, 0.3f, 0.7f);  
                            glVertex3f(p->x, p->y, p->z);
                        glEnd();
                        glTranslatef(p->x, p->y, p->z);
                        glColor4f(1.0f, 0.7f, 0.2f, 0.8f);  
                        
                        // Draw as a small sphere
                        float shellSize = 0.02f;  
                        drawSphere(shellSize, 8, 8);  
                        
                        glPopMatrix();
                    } else if (fireworks[i].exploded) 
                    {
                        // Draw explosion particles normal
                        glPushMatrix();
                        glTranslatef(p->x, p->y,p->z);
                        glColor4f(p->r,p->g, p->b,p->alpha);
        
                        float size =p->size *(0.5f + 0.5f * p->life);
                        glBegin(GL_QUADS);
                            glVertex3f(-size, -size, 0);
                            glVertex3f(size, -size, 0);
                            glVertex3f(size, size, 0);
                            glVertex3f(-size, size, 0);
                        glEnd();
                        if (p->trailLength > 0.1f)
                         {
                            glColor4f(p->r * 0.5f,p->g*0.5f, p->b*0.5f, p->alpha * 0.3f);
                            glBegin(GL_LINES);
                                glVertex3f(0, 0, 0);
                                glVertex3f(-p->vx * 0.1f, -p->vy * 0.1f, -p->vz * 0.1f);
                            glEnd();
                        }
                        glPopMatrix();
                    }
                }
            }
        }
    }
    
    glPopMatrix();
    
    glPopAttrib();
}

// Animation function 
void idle(void) {
    static float orbitalLastTime = 0;
    
    float currentTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    
    if (orbitalMove) {
        float orbitalDeltaTime = currentTime - orbitalLastTime;
        float adjustedSpeed = orbitalSpeed * (15.0f / (float)currentEffectiveDistance);
        orbitalZh += adjustedSpeed * orbitalDeltaTime;
        if (orbitalZh >= 360.0f) orbitalZh -= 360.0f;
        if (orbitalZh < 0) orbitalZh += 360.0f;
    }
    
    float rotationSpeed = 0.5f;
    if (!stadiumAnimationPaused) {
        stadiumTextureOffset = currentTime * rotationSpeed;
        while (stadiumTextureOffset >= 8.0f) stadiumTextureOffset -=8.0f;
        while (stadiumTextureOffset < 0.0f) stadiumTextureOffset+= 8.0f;
    }
    
    // Update fountain water drops 
    updateFountainDrops(fountainDrops1, fountainVertices1, 0.5f);
    updateFountainDrops(fountainDrops2, fountainVertices2, 0.5f);
    
    // Update helicopter rotor animation 
    helicopterRotorAngle -= 5.0f;
    if (helicopterRotorAngle < 0.0f) helicopterRotorAngle += 360.0f;
    
    // Update helicopter circular path around stadium 
    helicopterCircularAngle -= helicopterOrbitSpeed;
    if (helicopterCircularAngle < 0.0f) helicopterCircularAngle += 360.0f;
    
    // Update fireworks
    float deltaTime = currentTime - orbitalLastTime;
    updateFireworks(deltaTime);
    
    // Update balloon shader animation times
    #define MS_IN_THE_ANIMATION_CYCLE 50000
    float timeSpanVertex = 10.0f;
    float timeSpanFragment = 10.0f;
    
    if (balloonAnimateVertices) {
        int msVertex = glutGet(GLUT_ELAPSED_TIME);
        msVertex = msVertex % MS_IN_THE_ANIMATION_CYCLE;
        balloonVertexTime = timeSpanVertex * msVertex / (float)MS_IN_THE_ANIMATION_CYCLE;
    }
    
    if (balloonAnimateFragments) {
        int msFragment = glutGet(GLUT_ELAPSED_TIME);
        msFragment = msFragment % MS_IN_THE_ANIMATION_CYCLE;
        balloonFragmentTime = timeSpanFragment * msFragment / (float)MS_IN_THE_ANIMATION_CYCLE;
    }
    
    orbitalLastTime = currentTime;
    
    glutPostRedisplay();
}

void drawTorus(float innerRadius, float outerRadius, int sides, int rings) {
    float ringStep = 2.0f * PI / rings;
    float sideStep = 2.0f * PI / sides;
    
    for (int i = 0; i < rings; i++) {
        float ringAngle1 = i * ringStep;
        float ringAngle2 = (i + 1) * ringStep;
        
        float cosRing1 = cos(ringAngle1);
        float sinRing1 = sin(ringAngle1);
        float cosRing2 = cos(ringAngle2);
        float sinRing2 = sin(ringAngle2);
        
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= sides; j++) {
            float sideAngle = j * sideStep;
            float cosSide = cos(sideAngle);
            float sinSide =sin(sideAngle);
            
            // Calculate position on torus
            float radius = outerRadius + innerRadius *cosSide;
            float x1 = radius * cosRing1;
            float z1 =radius * sinRing1;
            float y1 = innerRadius* sinSide;
            
            float x2 = radius * cosRing2;
            float z2 = radius * sinRing2;
            float y2 =innerRadius * sinSide;
            
            // Calculate normal
            float nx1 = cosSide * cosRing1;
            float ny1 = sinSide;
            float nz1 =cosSide * sinRing1;
            float nx2 = cosSide *cosRing2;
            float ny2 = sinSide;
            float nz2 = cosSide *sinRing2;
            
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2, y2,z2);
        }
        glEnd();
    }
}

// car
void drawCar(void) {
    float r = 0.0f, g = 0.0f, b =0.0f;  
    float textureRepeatU = 5.0f;  
    float textureRepeatV = 5.0f;  
    
    glEnable(GL_COLOR_MATERIAL);
    
    // Scale the car to make it larger
    glScalef(5.0f, 5.0f, 5.0f);
    
    // Enable texture for car body
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[16]);  
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glColor3f(1.0f, 1.0f, 1.0f);  
    
    // Draw car body using quads
    glBegin(GL_QUADS);
    
    // Front body - top
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.2f, 0.4f, 0.6f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(0.6f, 0.5f, 0.6f);
    glTexCoord2f(textureRepeatU, textureRepeatV); glVertex3f(0.6f, 0.5f,0.2f);
    glTexCoord2f(0.0f, textureRepeatV); glVertex3f(0.2f, 0.4f, 0.2f);
    
    // Front body - bottom
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.2f, 0.4f, 0.6f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(0.6f, 0.2f, 0.6f);
    glTexCoord2f(textureRepeatU, textureRepeatV); glVertex3f(0.6f,0.2f, 0.2f);
    glTexCoord2f(0.0f, textureRepeatV); glVertex3f(0.2f, 0.2f, 0.2f);
    
    // Front body - front face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.2f, 0.2f, 0.6f);
    glTexCoord2f(0.0f, textureRepeatV);glVertex3f(0.2f, 0.4f, 0.6f);
    glTexCoord2f(textureRepeatU, textureRepeatV); glVertex3f(0.2f,0.4f,0.2f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(0.2f, 0.2f, 0.2f);
    
    // Front body - back face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.6f, 0.2f, 0.6f);
    glTexCoord2f(0.0f, textureRepeatV); glVertex3f(0.6f, 0.5f, 0.6f);
    glTexCoord2f(textureRepeatU, textureRepeatV);glVertex3f(0.6f, 0.5f, 0.2f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(0.6f, 0.2f, 0.2f);
    
    // Front body - left side
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.2f, 0.2f, 0.6f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(0.6f, 0.2f, 0.6f);
    glTexCoord2f(textureRepeatU, textureRepeatV); glVertex3f(0.6f, 0.5f, 0.6f);
    glTexCoord2f(0.0f, textureRepeatV); glVertex3f(0.2f, 0.4f, 0.6f);
    
    // Front body - right side
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.2f, 0.2f, 0.2f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(0.6f, 0.2f, 0.2f);
    glTexCoord2f(textureRepeatU, textureRepeatV);glVertex3f(0.6f, 0.5f, 0.2f);
    glTexCoord2f(0.0f, textureRepeatV); glVertex3f(0.2f, 0.4f, 0.2f);
    
    // Top cover
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.7f, 0.65f, 0.6f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(0.7f, 0.65f, 0.2f);
    glTexCoord2f(textureRepeatU, textureRepeatV); glVertex3f(1.7f, 0.65f, 0.2f);
    glTexCoord2f(0.0f, textureRepeatV); glVertex3f(1.7f, 0.65f, 0.6f);
    
    // Back guard - top
    glTexCoord2f(0.0f, 0.0f); glVertex3f(1.8f, 0.5f, 0.6f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(1.8f, 0.5f, 0.2f);
    glTexCoord2f(textureRepeatU, textureRepeatV); glVertex3f(2.1f, 0.4f, 0.2f);
    glTexCoord2f(0.0f, textureRepeatV);glVertex3f(2.1f,0.4f, 0.6f);
    
    // Back guard - bottom
    glTexCoord2f(0.0f, 0.0f); glVertex3f(2.1f, 0.2f, 0.6f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(2.1f, 0.2f, 0.2f);
    glTexCoord2f(textureRepeatU, textureRepeatV); glVertex3f(1.8f, 0.2f, 0.6f);
    glTexCoord2f(0.0f, textureRepeatV); glVertex3f(1.8f, 0.2f, 0.6f);
    
    // Back guard - back face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(2.1f, 0.4f, 0.6f);
    glTexCoord2f(0.0f, textureRepeatV); glVertex3f(2.1f, 0.4f, 0.2f);
    glTexCoord2f(textureRepeatU, textureRepeatV); glVertex3f(2.1f, 0.2f, 0.2f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(2.1f, 0.2f, 0.6f);
    
    // Back guard - left side
    glTexCoord2f(0.0f, 0.0f); glVertex3f(1.8f, 0.2f, 0.2f);
    glTexCoord2f(0.0f, textureRepeatV); glVertex3f(1.8f, 0.5f, 0.2f);
    glTexCoord2f(textureRepeatU, textureRepeatV); glVertex3f(2.1f, 0.4f, 0.2f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(2.1f, 0.2f, 0.2f);
    
    // Back guard - right side
    glTexCoord2f(0.0f, 0.0f); glVertex3f(1.8f, 0.2f, 0.6f);
    glTexCoord2f(0.0f, textureRepeatV); glVertex3f(1.8f, 0.5f, 0.6f);
    glTexCoord2f(textureRepeatU, textureRepeatV); glVertex3f(2.1f, 0.4f, 0.6f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(2.1f, 0.2f, 0.6f);
    
    // Middle body - top
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.6f, 0.5f, 0.6f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(0.6f, 0.2f, 0.6f);
    glTexCoord2f(textureRepeatU, textureRepeatV); glVertex3f(1.8f, 0.2f, 0.6f);
    glTexCoord2f(0.0f, textureRepeatV); glVertex3f(1.8f, 0.5f, 0.6f);
    
    // Middle body - bottom
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.6f, 0.2f, 0.6f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(0.6f, 0.2f, 0.2f);
    glTexCoord2f(textureRepeatU, textureRepeatV); glVertex3f(1.8f, 0.2f, 0.2f);
    glTexCoord2f(0.0f, textureRepeatV); glVertex3f(1.8f, 0.2f, 0.6f);
    
    // Middle body - back face
    glTexCoord2f(0.0f, 0.0f); glVertex3f(0.6f, 0.5f, 0.2f);
    glTexCoord2f(0.0f, textureRepeatV); glVertex3f(0.6f, 0.2f, 0.2f);
    glTexCoord2f(textureRepeatU, textureRepeatV); glVertex3f(1.8f, 0.2f, 0.2f);
    glTexCoord2f(textureRepeatU, 0.0f); glVertex3f(1.8f, 0.5f, 0.2f);
    glEnd();
    
    // Disable texture before drawing windows
    glDisable(GL_TEXTURE_2D);
    
    // Windows 
    glBegin(GL_QUADS);
    glColor3f(1.0f, 0.84f, 0.0f);  
    glVertex3f(0.77f, 0.63f, 0.2f);
    glVertex3f(0.75f, 0.5f, 0.2f);
    glVertex3f(1.2f, 0.5f, 0.2f);
    glVertex3f(1.22f, 0.63f, 0.2f);
    glVertex3f(1.27f, 0.63f,0.2f);
    glVertex3f(1.25f, 0.5f, 0.2f);
    glVertex3f(1.65f, 0.5f, 0.2f);
    glVertex3f(1.67f, 0.63f, 0.2f);

    glColor3f(r, g, b);
    glVertex3f(0.7f, 0.65f, 0.2f);
    glVertex3f(0.7f, 0.5f, 0.2f);
    glVertex3f(0.75f, 0.5f, 0.2f);
    glVertex3f(0.77f, 0.65f, 0.2f);
    
    glVertex3f(1.2f, 0.65f, 0.2f);
    glVertex3f(1.2f, 0.5f, 0.2f);
    glVertex3f(1.25f, 0.5f, 0.2f);
    glVertex3f(1.27f, 0.65f, 0.2f);
    
    glVertex3f(1.65f, 0.65f, 0.2f);
    glVertex3f(1.65f, 0.5f, 0.2f);
    glVertex3f(1.7f, 0.5f, 0.2f);
    glVertex3f(1.7f, 0.65f, 0.2f);
    
    // Top line strip (right side)
    glVertex3f(0.75f, 0.65f, 0.2f);
    glVertex3f(0.75f, 0.63f, 0.2f);
    glVertex3f(1.7f, 0.63f, 0.2f);
    glVertex3f(1.7f, 0.65f, 0.2f);
    
    // Top line strip (left side)
    glVertex3f(0.75f, 0.65f, 0.6f);
    glVertex3f(0.75f, 0.63f, 0.6f);
    glVertex3f(1.7f, 0.63f, 0.6f);
    glVertex3f(1.7f, 0.65f, 0.6f);
    
    glColor3f(1.0f, 0.84f, 0.0f); 
    glVertex3f(0.77f, 0.63f, 0.6f);
    glVertex3f(0.75f, 0.5f, 0.6f);
    glVertex3f(1.2f, 0.5f, 0.6f);
    glVertex3f(1.22f, 0.63f, 0.6f);

    glVertex3f(1.27f, 0.63f, 0.6f);
    glVertex3f(1.25f, 0.5f, 0.6f);
    glVertex3f(1.65f, 0.5f, 0.6f);
    glVertex3f(1.67f, 0.63f, 0.6f);
    
    glColor3f(r, g, b);
    glVertex3f(0.7f, 0.65f, 0.6f);
    glVertex3f(0.7f, 0.5f, 0.6f);
    glVertex3f(0.75f, 0.5f, 0.6f);
    glVertex3f(0.77f, 0.65f, 0.6f);
    
    glVertex3f(1.2f, 0.65f, 0.6f);
    glVertex3f(1.2f, 0.5f, 0.6f);
    glVertex3f(1.25f, 0.5f, 0.6f);
    glVertex3f(1.27f, 0.65f, 0.6f);
    
    glVertex3f(1.65f, 0.65f, 0.6f);
    glVertex3f(1.65f, 0.5f, 0.6f);
    glVertex3f(1.7f, 0.5f, 0.6f);
    glVertex3f(1.7f, 0.65f, 0.6f);
    
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.75f, 0.75f, 0.8f);  
    glVertex3f(0.6f, 0.5f, 0.6f);
    glVertex3f(0.6f, 0.5f, 0.2f);
    glVertex3f(0.7f, 0.65f, 0.2f);
    glVertex3f(0.7f, 0.65f, 0.6f);
    
    glVertex3f(1.7f, 0.65f, 0.6f);
    glVertex3f(1.7f, 0.65f, 0.2f);
    glVertex3f(1.8f, 0.5f, 0.2f);
    glVertex3f(1.8f, 0.5f, 0.6f);
    glEnd();
    
    // Draw triangular sections 
    glBegin(GL_TRIANGLES);
    glColor3f(0.75f, 0.75f, 0.8f);  
    glVertex3f(0.6f, 0.5f, 0.6f);
    glVertex3f(0.7f, 0.65f, 0.6f);
    glVertex3f(0.7f, 0.5f, 0.6f);
    
    glVertex3f(0.6f, 0.5f, 0.2f);
    glVertex3f(0.7f, 0.65f, 0.2f);
    glVertex3f(0.7f, 0.5f, 0.2f);
    
    glVertex3f(1.7f, 0.65f, 0.2f);
    glVertex3f(1.8f, 0.5f, 0.2f);
    glVertex3f(1.7f, 0.5f, 0.2f);
    
    glVertex3f(1.7f, 0.65f, 0.6f);
    glVertex3f(1.8f, 0.5f, 0.6f);
    glVertex3f(1.7f, 0.5f, 0.6f);
    glEnd();
    
    // Draw wheels
    glPushMatrix();
    glColor3f(0.7f, 0.7f, 0.7f);
    glBegin(GL_LINES);
    for (int theta = 0; theta < 360; theta += 40) {
        float angle = theta * PI / 180.0f;
        glVertex3f(0.6f, 0.2f, 0.62f);
        glVertex3f(0.6f + 0.08f * cos(angle), 0.2f + 0.08f * sin(angle), 0.62f);
    }
    glEnd();
    glBegin(GL_LINES);
    for (int theta = 0; theta < 360; theta += 40) {
        float angle = theta * PI / 180.0f;
        glVertex3f(0.6f, 0.2f, 0.18f);
        glVertex3f(0.6f + 0.08f * cos(angle), 0.2f + 0.08f * sin(angle), 0.18f);
    }
    glEnd();

    glBegin(GL_LINES);
    for (int theta = 0; theta < 360; theta += 40)
     {
        float angle = theta * PI / 180.0f;
        glVertex3f(1.7f, 0.2f, 0.18f);
        glVertex3f(1.7f + 0.08f * cos(angle), 0.2f + 0.08f * sin(angle), 0.18f);
    }
    glEnd();
 
    glBegin(GL_LINES);
    for (int theta = 0; theta < 360; theta += 40) {
        float angle = theta * PI / 180.0f;
        glVertex3f(1.7f, 0.2f, 0.62f);
        glVertex3f(1.7f + 0.08f * cos(angle), 0.2f + 0.08f * sin(angle), 0.62f);
    }
    glEnd();
    
    // Draw wheel toruses (tires)
    glColor3f(0.0f, 0.0f, 0.0f);
    
    // Front left wheel
    glPushMatrix();
    glTranslatef(0.6f, 0.2f, 0.6f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);  
    drawTorus(0.025f, 0.07f, 10, 25);
    glPopMatrix();
    
    // Front right wheel
    glPushMatrix();
    glTranslatef(0.6f, 0.2f, 0.18f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);  
    drawTorus(0.025f, 0.07f, 10, 25);
    glPopMatrix();
    
    // Back left wheel
    glPushMatrix();
    glTranslatef(1.7f, 0.2f, 0.62f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);  
    drawTorus(0.025f, 0.07f, 10, 25);
    glPopMatrix();
    
    // Back right wheel
    glPushMatrix();
    glTranslatef(1.7f, 0.2f, 0.18f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);  
    drawTorus(0.025f, 0.07f, 10, 25);
    glPopMatrix();
    
    glPopMatrix();
}

void drawChair(void) {
    glPushMatrix();
    
    // Set material properties
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    // Chair seat 
    glColor3f(0.6f, 0.4f, 0.2f);
    glBegin(GL_QUADS);
    
    // Front
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-2.0f, -0.2f, 2.0f);
    glVertex3f(2.0f, -0.2f, 2.0f);
    glVertex3f(2.0f, 0.2f, 2.0f);
    glVertex3f(-2.0f, 0.2f, 2.0f);
    
    // Right
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(2.0f, -0.2f, -2.0f);
    glVertex3f(2.0f, 0.2f, -2.0f);
    glVertex3f(2.0f, 0.2f, 2.0f);
    glVertex3f(2.0f, -0.2f, 2.0f);
    
    // Back
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-2.0f, -0.2f, -2.0f);
    glVertex3f(-2.0f, 0.2f, -2.0f);
    glVertex3f(2.0f, 0.2f, -2.0f);
    glVertex3f(2.0f, -0.2f, -2.0f);
    
    // Left
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-2.0f, -0.2f, -2.0f);
    glVertex3f(-2.0f, -0.2f, 2.0f);
    glVertex3f(-2.0f, 0.2f, 2.0f);
    glVertex3f(-2.0f, 0.2f, -2.0f);
    
    // Top
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(2.0f, 0.2f, 2.0f);
    glVertex3f(-2.0f, 0.2f, 2.0f);
    glVertex3f(-2.0f, 0.2f, -2.0f);
    glVertex3f(2.0f, 0.2f, -2.0f);
    
    // Bottom
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(2.0f, -0.2f, 2.0f);
    glVertex3f(-2.0f, -0.2f, 2.0f);
    glVertex3f(-2.0f, -0.2f, -2.0f);
    glVertex3f(2.0f, -0.2f, -2.0f);
    
    // Front right leg
    // Front
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(1.8f, -0.2f, 1.6f);
    glVertex3f(1.4f, -0.2f, 1.6f);
    glVertex3f(1.4f, -3.0f, 1.6f);
    glVertex3f(1.8f, -3.0f, 1.6f);
    
    // Back
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(1.8f, -0.2f, 1.2f);
    glVertex3f(1.4f, -0.2f, 1.2f);
    glVertex3f(1.4f, -3.0f, 1.2f);
    glVertex3f(1.8f, -3.0f, 1.2f);
    
    // Right
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(1.8f, -0.2f, 1.6f);
    glVertex3f(1.8f, -0.2f, 1.2f);
    glVertex3f(1.8f, -3.0f, 1.2f);
    glVertex3f(1.8f, -3.0f, 1.6f);
    
    // Left
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(1.4f, -0.2f, 1.6f);
    glVertex3f(1.4f, -0.2f, 1.2f);
    glVertex3f(1.4f, -3.0f, 1.2f);
    glVertex3f(1.4f, -3.0f, 1.6f);
    
    // Back right leg
    // Front
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(1.8f, -0.2f, -1.2f);
    glVertex3f(1.4f, -0.2f, -1.2f);
    glVertex3f(1.4f, -3.0f, -1.2f);
    glVertex3f(1.8f, -3.0f, -1.2f);
    
    // Back
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(1.8f, -0.2f, -1.6f);
    glVertex3f(1.4f, -0.2f, -1.6f);
    glVertex3f(1.4f, -3.0f, -1.6f);
    glVertex3f(1.8f, -3.0f, -1.6f);
    
    // Right
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(1.8f, -0.2f, -1.6f);
    glVertex3f(1.8f, -0.2f, -1.2f);
    glVertex3f(1.8f, -3.0f, -1.2f);
    glVertex3f(1.8f, -3.0f, -1.6f);
    
    // Left
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(1.4f, -0.2f, -1.6f);
    glVertex3f(1.4f, -0.2f, -1.2f);
    glVertex3f(1.4f, -3.0f, -1.2f);
    glVertex3f(1.4f, -3.0f, -1.6f);
    
    // Front left leg
    // Front
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-1.8f, -0.2f, 1.6f);
    glVertex3f(-1.4f, -0.2f, 1.6f);
    glVertex3f(-1.4f, -3.0f, 1.6f);
    glVertex3f(-1.8f, -3.0f, 1.6f);
    
    // Back
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-1.8f, -0.2f, 1.2f);
    glVertex3f(-1.4f, -0.2f, 1.2f);
    glVertex3f(-1.4f, -3.0f, 1.2f);
    glVertex3f(-1.8f, -3.0f, 1.2f);
    
    // Right
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(-1.8f, -0.2f, 1.6f);
    glVertex3f(-1.8f, -0.2f, 1.2f);
    glVertex3f(-1.8f, -3.0f, 1.2f);
    glVertex3f(-1.8f, -3.0f, 1.6f);
    
    // Left
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-1.4f, -0.2f, 1.6f);
    glVertex3f(-1.4f, -0.2f, 1.2f);
    glVertex3f(-1.4f, -3.0f, 1.2f);
    glVertex3f(-1.4f, -3.0f, 1.6f);
    
    // Back left leg
    // Front
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-1.8f, -0.2f, -1.2f);
    glVertex3f(-1.4f, -0.2f, -1.2f);
    glVertex3f(-1.4f, -3.0f, -1.2f);
    glVertex3f(-1.8f, -3.0f, -1.2f);
    
    // Back
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-1.8f, -0.2f, -1.6f);
    glVertex3f(-1.4f, -0.2f, -1.6f);
    glVertex3f(-1.4f, -3.0f, -1.6f);
    glVertex3f(-1.8f, -3.0f, -1.6f);
    
    // Right
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(-1.8f, -0.2f, -1.6f);
    glVertex3f(-1.8f, -0.2f, -1.2f);
    glVertex3f(-1.8f, -3.0f, -1.2f);
    glVertex3f(-1.8f, -3.0f, -1.6f);
    
    // Left
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-1.4f, -0.2f, -1.6f);
    glVertex3f(-1.4f, -0.2f, -1.2f);
    glVertex3f(-1.4f, -3.0f, -1.2f);
    glVertex3f(-1.4f, -3.0f, -1.6f);
    
    glEnd();
    
    // Chair back (brown - matching table color)
    glColor3f(0.6f, 0.4f, 0.2f);
    glBegin(GL_QUADS);
    
    // Front
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-1.8f, 0.2f, -1.8f);
    glVertex3f(1.8f, 0.2f, -1.8f);
    glVertex3f(1.8f, 3.5f, -1.8f);
    glVertex3f(-1.8f, 3.5f, -1.8f);
    
    // Back
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-1.8f, 0.2f, -2.0f);
    glVertex3f(1.8f, 0.2f, -2.0f);
    glVertex3f(1.8f, 3.5f, -2.0f);
    glVertex3f(-1.8f, 3.5f, -2.0f);
    
    // Left
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-1.8f, 0.2f, -2.0f);
    glVertex3f(-1.8f, 3.5f, -2.0f);
    glVertex3f(-1.8f, 3.5f, -1.8f);
    glVertex3f(-1.8f, 0.2f, -1.8f);
    
    // Right
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(1.8f, 0.2f, -2.0f);
    glVertex3f(1.8f, 3.5f, -2.0f);
    glVertex3f(1.8f, 3.5f, -1.8f);
    glVertex3f(1.8f, 0.2f, -1.8f);
    
    // Top
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-1.8f, 3.5f, -2.0f);
    glVertex3f(-1.8f, 3.5f, -1.8f);
    glVertex3f(1.8f, 3.5f, -1.8f);
    glVertex3f(1.8f, 3.5f, -2.0f);
    
    glEnd();
    
    glPopMatrix();
}

void drawTable(void) {
    glPushMatrix();
    
    // Set material properties
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, black);
    
    // Table top (brown)
    glColor3f(0.6f, 0.4f, 0.2f);
    glBegin(GL_QUADS);
    
    // Top surface
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-3.0f, 2.5f, -1.5f);
    glVertex3f(3.0f, 2.5f, -1.5f);
    glVertex3f(3.0f, 2.5f, 1.5f);
    glVertex3f(-3.0f, 2.5f, 1.5f);
    
    // Bottom surface
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-3.0f, 2.3f, -1.5f);
    glVertex3f(-3.0f, 2.3f, 1.5f);
    glVertex3f(3.0f, 2.3f, 1.5f);
    glVertex3f(3.0f, 2.3f, -1.5f);
    
    // Front edge
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-3.0f, 2.3f, 1.5f);
    glVertex3f(-3.0f, 2.5f, 1.5f);
    glVertex3f(3.0f, 2.5f, 1.5f);
    glVertex3f(3.0f, 2.3f, 1.5f);
    
    // Back edge
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-3.0f, 2.3f, -1.5f);
    glVertex3f(3.0f, 2.3f, -1.5f);
    glVertex3f(3.0f, 2.5f, -1.5f);
    glVertex3f(-3.0f, 2.5f, -1.5f);
    
    // Left edge
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-3.0f, 2.3f, -1.5f);
    glVertex3f(-3.0f, 2.5f, -1.5f);
    glVertex3f(-3.0f, 2.5f, 1.5f);
    glVertex3f(-3.0f, 2.3f, 1.5f);
    
    // Right edge
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(3.0f, 2.3f, -1.5f);
    glVertex3f(3.0f, 2.3f, 1.5f);
    glVertex3f(3.0f, 2.5f, 1.5f);
    glVertex3f(3.0f, 2.5f, -1.5f);
    
    glEnd();
    
    // Table legs (dark brown)
    glColor3f(0.4f, 0.25f, 0.1f);
    glBegin(GL_QUADS);
    
    // Front right leg
    // Front face
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(2.6f, 2.3f, 1.2f);
    glVertex3f(2.2f, 2.3f, 1.2f);
    glVertex3f(2.2f, -0.2f, 1.2f);
    glVertex3f(2.6f, -0.2f, 1.2f);
    
    // Back face
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(2.6f, 2.3f, 0.8f);
    glVertex3f(2.2f, 2.3f, 0.8f);
    glVertex3f(2.2f, -0.2f, 0.8f);
    glVertex3f(2.6f, -0.2f, 0.8f);
    
    // Right face
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(2.6f, 2.3f, 1.2f);
    glVertex3f(2.6f, 2.3f, 0.8f);
    glVertex3f(2.6f, -0.2f, 0.8f);
    glVertex3f(2.6f, -0.2f, 1.2f);
    
    // Left face
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(2.2f, 2.3f, 1.2f);
    glVertex3f(2.2f, -0.2f, 1.2f);
    glVertex3f(2.2f, -0.2f, 0.8f);
    glVertex3f(2.2f, 2.3f, 0.8f);
    
    // Front left leg
    // Front face
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-2.6f, 2.3f, 1.2f);
    glVertex3f(-2.2f, 2.3f, 1.2f);
    glVertex3f(-2.2f, -0.2f, 1.2f);
    glVertex3f(-2.6f, -0.2f, 1.2f);
    
    // Back face
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-2.6f, 2.3f, 0.8f);
    glVertex3f(-2.2f, 2.3f, 0.8f);
    glVertex3f(-2.2f, -0.2f, 0.8f);
    glVertex3f(-2.6f, -0.2f, 0.8f);
    
    // Right face
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(-2.2f, 2.3f, 1.2f);
    glVertex3f(-2.2f, 2.3f, 0.8f);
    glVertex3f(-2.2f, -0.2f, 0.8f);
    glVertex3f(-2.2f, -0.2f, 1.2f);
    
    // Left face
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-2.6f, 2.3f, 1.2f);
    glVertex3f(-2.6f, -0.2f, 1.2f);
    glVertex3f(-2.6f, -0.2f, 0.8f);
    glVertex3f(-2.6f, 2.3f, 0.8f);
    
    // Back right leg
    // Front face
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(2.6f, 2.3f, -1.2f);
    glVertex3f(2.2f, 2.3f, -1.2f);
    glVertex3f(2.2f, -0.2f, -1.2f);
    glVertex3f(2.6f, -0.2f, -1.2f);
    
    // Back face
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(2.6f, 2.3f, -0.8f);
    glVertex3f(2.2f, 2.3f, -0.8f);
    glVertex3f(2.2f, -0.2f, -0.8f);
    glVertex3f(2.6f, -0.2f, -0.8f);
    
    // Right face
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(2.6f, 2.3f, -1.2f);
    glVertex3f(2.6f, 2.3f, -0.8f);
    glVertex3f(2.6f, -0.2f, -0.8f);
    glVertex3f(2.6f, -0.2f, -1.2f);
    
    // Left face
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(2.2f, 2.3f, -1.2f);
    glVertex3f(2.2f, -0.2f, -1.2f);
    glVertex3f(2.2f, -0.2f, -0.8f);
    glVertex3f(2.2f, 2.3f, -0.8f);
    
    // Back left leg
    // Front face
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-2.6f, 2.3f, -1.2f);
    glVertex3f(-2.2f, 2.3f, -1.2f);
    glVertex3f(-2.2f, -0.2f, -1.2f);
    glVertex3f(-2.6f, -0.2f, -1.2f);
    
    // Back face
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-2.6f, 2.3f, -0.8f);
    glVertex3f(-2.2f, 2.3f, -0.8f);
    glVertex3f(-2.2f, -0.2f, -0.8f);
    glVertex3f(-2.6f, -0.2f, -0.8f);
    
    // Right face
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(-2.2f, 2.3f, -1.2f);
    glVertex3f(-2.2f, 2.3f, -0.8f);
    glVertex3f(-2.2f, -0.2f, -0.8f);
    glVertex3f(-2.2f, -0.2f, -1.2f);
    
    // Left face
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-2.6f, 2.3f, -1.2f);
    glVertex3f(-2.6f, -0.2f, -1.2f);
    glVertex3f(-2.6f, -0.2f, -0.8f);
    glVertex3f(-2.6f, 2.3f, -0.8f);
    
    glEnd();
    
    glPopMatrix();
}

// helicopter 
void drawHelicopter(void) {
    glPushMatrix();
    float rotorSpeed = helicopterVerticalY > 0.0f ? 2.0f : 1.0f;
    float d = helicopterRotorAngle * rotorSpeed;

    glRotatef(helicopterRotationY, 0.0f, 1.0f, 0.0f);
    glTranslatef(0.0f, helicopterVerticalY, 0.0f);
    
    if (helicopterVerticalY > 0.0f) {
        glRotatef(helicopterInclinationFlight, 0.0f, 0.0f, 1.0f);
    }
    
    // Set material properties
    float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    float blackEmission[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, white);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, blackEmission);
    
    // Define black and gold colors
    float gold[] = {0.8f, 0.6f, 0.2f, 1.0f};
    float black[] = {0.1f, 0.1f, 0.1f, 1.0f};
    float darkBlack[] = {0.05f, 0.05f, 0.05f, 1.0f};
    
    // SECONDARY ROTOR
    glPushMatrix();
    glTranslatef(5.7f, 3.2f, 0.3f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    
    // Secondary Rotor's Axis
    glPushMatrix();
    glColor3f(0.8f, 0.6f, 0.2f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, gold);
    glScalef(0.4f, 1.0f, 0.4f);
    drawCylinder(0.2f, 0.5f, 16);
    glPopMatrix();
    
    glTranslatef(0.0f, 0.3f, 0.0f);
    glRotatef(d, 0.0f, 1.0f, 0.0f);
    
    // Black Helices (scaled in X axis)
    glPushMatrix();
    glScalef(1.2f, 0.1f, 0.4f);
    glColor3f(0.1f, 0.1f, 0.1f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    
    // First Helice 
    glPushMatrix();
    glTranslatef(-0.5f, 0.0f, 0.0f);
    drawSphere(0.5f, 16, 16);
    glPopMatrix();
    // Second Helice (Black #2)
    glTranslatef(0.5f, 0.0f, 0.0f);
    drawSphere(0.5f, 16, 16);
    glPopMatrix();
    
    // Black Helices (scaled in Z axis)
    glPushMatrix();
    glScalef(0.4f, 0.1f, 1.2f);
    glColor3f(0.1f, 0.1f, 0.1f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    
    // Third Helice (Black #1)
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.5f);
    drawSphere(0.5f, 16, 16);
    glPopMatrix();
    
    // Fourth Helice (Black #2)
    glTranslatef(0.0f, 0.0f, 0.5f);
    drawSphere(0.5f, 16, 16);
    glPopMatrix();
    glPopMatrix();
    
    // MAIN ROTOR
    glPushMatrix();
    glTranslatef(0.75f, 3.0f, 0.0f);
    // Main Rotor Axis
    glPushMatrix();
    glColor3f(0.8f, 0.6f, 0.2f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, gold);
    glScalef(0.4f, 0.8f, 0.4f);
    drawCylinder(0.2f, 0.5f, 16);
    glPopMatrix();
    
    glTranslatef(0.0f, 0.25f, 0.0f);
    glRotatef(d, 0.0f, 1.0f, 0.0f);
    
    // Black Helices (scaled in X axis)
    glPushMatrix();
    glScalef(4.0f, 0.1f, 0.5f);
    glColor3f(0.1f, 0.1f, 0.1f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    
    // First Helice (Black no. 1)
    glPushMatrix();
    glTranslatef(-0.5f, 0.0f, 0.0f);
    drawSphere(0.5f, 16, 16);
    glPopMatrix();
    
    // Second Helice (Black no. 2)
    glTranslatef(0.5f, 0.0f, 0.0f);
    drawSphere(0.5f, 16, 16);
    glPopMatrix();
    
    // Black Helices 
    glPushMatrix();
    glScalef(0.5f, 0.1f, 4.0f);
    glColor3f(0.1f, 0.1f, 0.1f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    
    // Third Helice (Black no. 1)
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.5f);
    drawSphere(0.5f, 16, 16);
    glPopMatrix();
    
    // Fourth Helice (Black no. 2)
    glTranslatef(0.0f, 0.0f, 0.5f);
    drawSphere(0.5f, 16, 16);
    glPopMatrix();
    glPopMatrix();
    
    // HELICOPTER'S BODY
    // CABIN'S DOOR #1 
    glDisable(GL_TEXTURE_2D);
    glPushMatrix();
    glTranslatef(0.2f, 1.8f, 1.20f);
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    //glScalef(1.65f, 0.75f, 1.2f);
    drawRectBar(0.75f, 0.75f, 0.1f);
    glPopMatrix();
    
    // CABIN'S DOOR #2 
    glPushMatrix();
    glTranslatef(0.2f, 1.8f, -1.20f);
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, black);
    //glScalef(1.6f,0.75f,1.2f);
    drawRectBar(0.75f, 0.75f, 0.1f);
    glPopMatrix();
    
    // Enable texture for cabin body only
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[17]);  
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glColor3f(1.0f, 1.0f, 1.0f);  
    float whiteMaterial[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, whiteMaterial);
    
    // CABIN 
    glPushMatrix();
    glTranslatef(0.45f, 1.85f, 0.0f);
    glScalef(4.8f, 2.4f, 2.4f);
   
    float cabinRadius = 0.5f;
    int cabinSlices = 16;
    int cabinStacks = 16;
    for (int j = 0; j < cabinStacks; j++) {
        float theta1 = (float)j / cabinStacks * PI;
        float theta2 = (float)(j + 1) / cabinStacks * PI;
        
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= cabinSlices; i++) {
            float theta3 = (float)i / cabinSlices * 2.0f * PI;
            
            float x1 = cabinRadius * sin(theta1) * cos(theta3);
            float y1 = cabinRadius * cos(theta1);
            float z1 = cabinRadius * sin(theta1) * sin(theta3);
            float nx1 = x1 / cabinRadius;
            float ny1 = y1 / cabinRadius;
            float nz1 = z1 / cabinRadius;
            
            float x2 = cabinRadius * sin(theta2) * cos(theta3);
            float y2 = cabinRadius * cos(theta2);
            float z2 = cabinRadius * sin(theta2) * sin(theta3);
            float nx2 = x2 / cabinRadius;
            float ny2 = y2 / cabinRadius;
            float nz2 = z2 / cabinRadius;
            
            // Texture coordinates
            float u = (float)i / cabinSlices;
            float v1 = (float)j / cabinStacks;
            float v2 = (float)(j + 1) / cabinStacks;
            
            glNormal3f(nx1, ny1, nz1);
            glTexCoord2f(u, v1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glTexCoord2f(u, v2);
            glVertex3f(x2, y2, z2);
        }
        glEnd();
    }
    glPopMatrix();

    glDisable(GL_TEXTURE_2D);
    
    // CABIN'S WINDOW 
    glPushMatrix();
    glTranslatef(-1.45f, 2.4f, 0.0f);
    glRotatef(-46.0f, 0.0f, 0.0f, 1.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, darkBlack);
    drawRectBar(0.4f, 1.2f, 0.8f);
    glPopMatrix();
    
    // Enable texture for tails
    glEnable(GL_TEXTURE_2D);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texture[17]);  
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glColor3f(1.0f, 1.0f, 1.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, whiteMaterial);
    
    // TAIL #1 
    glPushMatrix();
    glRotatef(15.0f, 0.0f, 0.0f, 1.0f);
    glTranslatef(4.4f, 1.0f, 0.0f);
    glScalef(3.2f, 0.8f, 0.8f);
    float tail1Radius = 0.5f;
    int tail1Slices = 16;
    int tail1Stacks = 16;
    for (int j = 0; j < tail1Stacks; j++) {
        float theta1 = (float)j / tail1Stacks * PI;
        float theta2 = (float)(j + 1) / tail1Stacks * PI;
        
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= tail1Slices; i++) {
            float theta3 = (float)i / tail1Slices* 2.0f * PI;
            
            float x1 = tail1Radius *sin(theta1) * cos(theta3);
            float y1 = tail1Radius * cos(theta1);
            float z1 = tail1Radius * sin(theta1) *sin(theta3);
            float nx1 = x1 / tail1Radius;
            float ny1 = y1 / tail1Radius;
            float nz1 = z1 / tail1Radius;
            
            float x2 = tail1Radius * sin(theta2) * cos(theta3);
            float y2 = tail1Radius * cos(theta2);
            float z2 = tail1Radius * sin(theta2) * sin(theta3);
            float nx2 = x2 / tail1Radius;
            float ny2 = y2 / tail1Radius;
            float nz2 = z2 / tail1Radius;
            
            // Texture coordinates
            float u = (float)i / tail1Slices;
            float v1 = (float)j / tail1Stacks;
            float v2 = (float)(j + 1) / tail1Stacks;
            
            glNormal3f(nx1, ny1, nz1);
            glTexCoord2f(u, v1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glTexCoord2f(u, v2);
            glVertex3f(x2, y2, z2);
        }
        glEnd();
    }
    glPopMatrix();
    
    // TAIL #2 
    glPushMatrix();
    glTranslatef(5.6f, 3.0f, 0.0f);
    glRotatef(60.0f, 0.0f, 0.0f, 1.0f);
    glScalef(1.6f, 0.64f, 0.64f);
    float tail2Radius = 0.5f;
    int tail2Slices = 16;
    int tail2Stacks = 16;
    for (int j = 0; j < tail2Stacks; j++) {
        float theta1 = (float)j / tail2Stacks * PI;
        float theta2 = (float)(j + 1) / tail2Stacks * PI;
        
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= tail2Slices; i++) {
            float theta3 = (float)i / tail2Slices * 2.0f * PI;
            
            float x1 = tail2Radius *sin(theta1) *cos(theta3);
            float y1 =tail2Radius * cos(theta1);
            float z1 = tail2Radius *sin(theta1) *sin(theta3);
            float nx1 = x1 / tail2Radius;
            float ny1 = y1 / tail2Radius;
            float nz1 = z1 /tail2Radius;
            
            float x2 = tail2Radius * sin(theta2)*cos(theta3);
            float y2 = tail2Radius *cos(theta2);
            float z2 = tail2Radius* sin(theta2) *sin(theta3);
            float nx2 = x2 / tail2Radius;
            float ny2 = y2 / tail2Radius;
            float nz2 = z2 /tail2Radius;
            float u = (float)i/tail2Slices;
            float v1 = (float)j / tail2Stacks;
            float v2 = (float)(j + 1) / tail2Stacks;
            
            glNormal3f(nx1, ny1, nz1);
            glTexCoord2f(u, v1);
            glVertex3f(x1, y1, z1);
            glNormal3f(nx2, ny2, nz2);
            glTexCoord2f(u, v2);
            glVertex3f(x2, y2, z2);
        }
        glEnd();
    }
    glPopMatrix();
   
    glDisable(GL_TEXTURE_2D);
    
    // BASE'S AXIS 
    glPushMatrix();
    glTranslatef(0.4f, 0.5f, 0.0f);
    glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
    glScalef(1.2f, 1.2f, 1.2f);
    
    glPushMatrix();
    glPushMatrix();
    glTranslatef(0.44f, 0.0f, 0.0f);
    glRotatef(52.0f, 0.0f, 0.0f, 1.0f);
    glColor3f(0.8f, 0.6f, 0.2f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, gold);
    glScalef(0.2f, 1.25f, 0.2f);
    drawCube(1.0f);
    glPopMatrix();
    
    glTranslatef(-0.44f, 0.0f, 0.0f);
    glRotatef(-52.0f, 0.0f, 0.0f, 1.0f);
    glColor3f(0.8f, 0.6f, 0.2f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, gold);
    glScalef(0.2f, 1.25f, 0.2f);
    drawCube(1.0f);
    glPopMatrix();
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glPushMatrix();
    glTranslatef(0.44f, 0.0f, 0.0f);
    glRotatef(52.0f, 0.0f, 0.0f, 1.0f);
    glColor3f(0.8f, 0.6f, 0.2f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, gold);
    glScalef(0.2f, 1.25f, 0.2f);
    drawCube(1.0f);
    glPopMatrix();
    
    glTranslatef(-0.44f, 0.0f, 0.0f);
    glRotatef(-52.0f, 0.0f, 0.0f, 1.0f);
    glColor3f(0.8f, 0.6f, 0.2f);
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE, gold);
    glScalef(0.2f, 1.25f, 0.2f);
    drawCube(1.0f);
    glPopMatrix();

    glPopMatrix(); 
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT |GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    if (currentViewMode == VIEW_ORTHOGONAL||currentViewMode ==VIEW_PERSPECTIVE) 
    {
        glTranslatef(cameraX, cameraY, -cameraZ);
        glRotatef(rotationX, 1.0f, 0.0f,0.0f);
        glRotatef(rotationY,0.0f, 1.0f, 0.0f);
        glScalef(zoomScale, zoomScale, zoomScale); 
    }
     else if (currentViewMode ==VIEW_FIRST_PERSON) 
     {
        updateFirstPersonLookAt();
        lookAt(fpCameraX, fpCameraY, fpCameraZ,fpLookAtX, fpLookAtY, fpLookAtZ, fpUpX, fpUpY, fpUpZ);
    }

    // Lighting setup
    glShadeModel(orbitalSmooth ? GL_SMOOTH : GL_FLAT);
    
    float zeroAmbient[] = {0.0f, 0.0f,0.0f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, zeroAmbient);
    
    float sceneCenterX= 0.0f;
    float sceneCenterY =0.0f;
    float sceneCenterZ= 0.0f;
    int useCustomDistance= 0;
    int customDistance =50;
    
    if (obj==0)
    {
        sceneCenterX= 0.0f;
        sceneCenterY=0.0f;
        sceneCenterZ =0.0f;
    }
    else if (obj==1)
    {
        useCustomDistance = 1;
        customDistance =15;
        drawAxes(15.0f);
        glPushMatrix();
        glTranslatef(0.0f,1.0f,0.0f);  
        drawSwimmingPool();
        glPopMatrix();
        
    }
    else if (obj==2)
    {
        useCustomDistance = 1;
        customDistance = 25;
        drawAxes(15.0f);
        drawStadiumField(8.0f, 6.0f);
        drawSoccerGoalPost(-4.0f,0.0f,1.8f, 1.2f);
        drawSoccerGoalPost(4.0f, 0.0f, 1.8f,1.2f);
        drawStadiumTier(0.0f, 0.0f,6.0f,4.5f, 12, 64);
        drawStadiumWalls(0.0f, 0.0f,16.0f,12.0f,4.0f,64);
        drawLightTower(-13.0f,-10.0f,8.0f);
        drawLightTower(13.0f,-10.0f,8.0f);
        drawLightTower(-13.0f, 10.0f,8.0f);
        drawLightTower(13.0f,10.0f, 8.0f);
    }
    else if (obj==3)
    {
        useCustomDistance =1;
        customDistance=15;
        drawAxes(15.0f);
        glPushMatrix();
        glTranslatef(0.0f,0.0f,-18.0f);
        drawOlympicCauldron(0.0f,0.0f, 18.0f);
        glPopMatrix();
    }
    else if (obj==4)
    {
        useCustomDistance=1;
        customDistance = 20;
        drawAxes(15.0f);
        glPushMatrix();
        glTranslatef(0.0f,0.1f,0.0f);  
        drawSkyscraper(0.0f, 0.0f,4.0f,3.0f, 15.0f,25);
        glPopMatrix();
    }
    else if (obj==5)
    {
        useCustomDistance = 1;
        customDistance =40;
        drawAxes(18.0f);
        glPushMatrix();
        glTranslatef(0.0f,0.1f,0.0f);
        drawMountain(0.0f, 0.0f,120, 20, 35);
        glPopMatrix();
    }
    else if (obj==10)
    {
        useCustomDistance = 1;
        customDistance = 15;
        drawAxes(15.0f);
        glPushMatrix();
        drawFountain(0.0f, 0.0f,0.0f, 1);  
        glPopMatrix();
    }
    else if (obj==11)
    {
        useCustomDistance = 1;
        customDistance = 10;
        drawAxes(15.0f);
        glPushMatrix();
        glTranslatef(0.0f,0.0f, 0.0f);
        glScalef(0.5f, 0.5f,0.5f);
        drawChair();
        glPopMatrix();
    }
    else if (obj==12)
    {
        useCustomDistance = 1;
        customDistance = 10;
        drawAxes(15.0f);
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, 0.0f);
        glScalef(0.8f, 0.8f, 0.8f);
        drawTable();
        glPopMatrix();
    }
    else if (obj==13)
    {
        useCustomDistance = 1;
        customDistance = 15;
        drawAxes(15.0f);
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, 0.0f);
        drawHelicopter();
        glPopMatrix();
    }
    else if (obj==6)
    {
        useCustomDistance = 1;
        customDistance =10;
        drawAxes(15.0f);
        glPushMatrix();
        glTranslatef(0.0f,1.0f,0.0f); 
        drawMickeyMouse();
        glPopMatrix();
        
    }
    else if (obj==7)
    {
        useCustomDistance =1;
        customDistance = 12;
        drawAxes(15.0f);
        drawRealisticTree3D();
    }
    else if (obj==8)
    {
        useCustomDistance = 1;
        customDistance = 10;
        drawAxes(15.0f);
        drawTicketBooth();
    }
    else if (obj==9)
    {
        useCustomDistance = 1;
        customDistance = 8;
        drawAxes(15.0f);
        glPushMatrix();
        glTranslatef(-5.75f, -2.125f, -2.0f);  
        drawCar();
        glPopMatrix();
    }
    else if (obj==14)
    {
        useCustomDistance = 1;
        customDistance = 8;
        drawAxes(15.0f);
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, 0.0f);
        drawDumbbell(0.0f, 0.0f, 0.0f);
        glPopMatrix();
    }
    else if (obj==15)
    {
        useCustomDistance = 1;
        customDistance = 15;
        drawAxes(15.0f);
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, 0.0f);
        drawBalloon(0.0f, 0.0f, 0.0f);
        glPopMatrix();
    }
    else
    {
        useCustomDistance=1;
        customDistance =8;
        drawAxes(15.0f);
        glPushMatrix();
        glTranslatef(0.0f, 2.0f, 0.0f); 
        drawOlympicRings();
        glPopMatrix();
    }
    
    
    // Large orbital light setup
    if (orbitalLight) {
    
        float OrbitalAmbient[] = {0.01f * orbitalAmbient,0.01f * orbitalAmbient,0.01f * orbitalAmbient, 1.0f};
        float OrbitalDiffuse[] = {0.01f*orbitalDiffuse, 0.01f*orbitalDiffuse, 0.01f*orbitalDiffuse, 1.0f};
        float OrbitalSpecular[]={0.01f*orbitalSpecular, 0.01f *orbitalSpecular,0.01f * orbitalSpecular, 1.0f};
        int effectiveDistance = useCustomDistance ? customDistance : orbitalDistance;
        currentEffectiveDistance = effectiveDistance;
        
        float orbitalLightX=sceneCenterX + effectiveDistance * cos(orbitalZh * PI / 180.0f);
        float orbitalLightY=sceneCenterY + orbitalYlight;
        float orbitalLightZ =sceneCenterZ + effectiveDistance * sin(orbitalZh * PI / 180.0f);
        float OrbitalPosition[] = {orbitalLightX, orbitalLightY, orbitalLightZ, 1.0f};
        
        // Light sphere will be drawn after fireworks to prevent grey overlay
        glEnable(GL_NORMALIZE);
        glEnable(GL_LIGHTING);
        glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
        glEnable(GL_COLOR_MATERIAL);
        glEnable(GL_LIGHT2);
        glLightfv(GL_LIGHT2,GL_AMBIENT,OrbitalAmbient);
        glLightfv(GL_LIGHT2,GL_DIFFUSE,OrbitalDiffuse);
        glLightfv(GL_LIGHT2,GL_SPECULAR,OrbitalSpecular);
        glLightfv(GL_LIGHT2,GL_POSITION,OrbitalPosition);
    } 
    else
    {
      
        glDisable(GL_LIGHT2);
    }

    if (!orbitalLight) 
    {
        glDisable(GL_LIGHTING);
    } 
    else {
        glEnable(GL_LIGHTING);
    }
    
    if (obj == 0)
    {
        drawMountain(0.0f,-35.0f,120, 20,35);  
        glPushMatrix();
        float heliX = helicopterOrbitRadius * cos(helicopterCircularAngle * PI / 180.0f);
        float heliZ = helicopterOrbitRadius * sin(helicopterCircularAngle * PI / 180.0f);
        float heliY = 8.0f;  
        glTranslatef(heliX, heliY, heliZ);  
        float facingAngle = 270.0f - helicopterCircularAngle;

        // Normalize to 0-360 range
        while (facingAngle < 0.0f) facingAngle += 360.0f;
        while (facingAngle >= 360.0f) facingAngle -= 360.0f;


        // Apply to helicopter
        float savedRotationY = helicopterRotationY;
        helicopterRotationY = facingAngle;
        drawHelicopter();
        helicopterRotationY = savedRotationY;
 
        glPopMatrix();
        //tennis courts 
        drawTennisCourtsWithFencing(30.0f, 0.0f);
        // basketball court 
        drawBasketballCourt(-30.0f, 0.0f);

        glPushMatrix();
        glTranslatef(-38.0f, 1.5f, -2.0f);  
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);  
        glScalef(0.5f, 0.5f, 0.5f);
        drawChair();
        glPopMatrix();
        
        glPushMatrix();
        glTranslatef(-35.0f, 0.5f, -2.0f);  
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);  
        glScalef(0.8f, 0.8f, 0.8f);
        drawTable();
        glPopMatrix();
        
        drawAthleticsStadium();
        
        if (orbitalLight && droneShowActive> 0) 
        {
            drawDroneShow(0.0f, 0.0f, 0.0f); 
        }
        
        drawOlympicCauldron(0.0f,0.0f, 18.0f);
        drawSkyscraper(-60.0f, -8.0f, 4.0f, 3.0f, 15.0f, 25);
        //drawSilverFloor(-60.0f, 0.0f, -40.0f, 20.0f, 20.0f);
        //drawPullUpBar(-60.0f, 0.0f, -40.0f);
        drawSkyscraper(-50.0f, -12.0f, 3.5f, 2.8f, 14.0f, 22); 
        drawSkyscraper(-45.0f, -16.0f, 3.0f, 2.5f, 12.5f, 20); 
        drawSkyscraper(-55.0f, -20.0f, 2.5f, 2.0f, 10.0f, 16);  
        drawSkyscraper(-42.0f, -8.0f, 2.0f, 1.8f, 9.0f, 14);  
        glPushMatrix();
        glTranslatef(20.0f, 1.5f,16.0f);  
        drawSwimmingPool();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(5.0f,1.7f,25.0f); 
        drawMickeyMouse();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(12.0f,1.7f, 25.0f);  
        drawMickeyMouseVariant();
        glPopMatrix();
        // Draw fountain near Mickey Mouse
        glPushMatrix();
        drawFountain(-8.0f, 0.0f, 25.0f, 2);  
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-20.0f, 0.0f, 16.0f);
        drawTicketBooth();
        glPopMatrix();
        
        // Draw car near skyscrapers
        glPushMatrix();
        glTranslatef(-52.0f, 0.0f, 13.0f);  
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f); 
        drawCar();
        glPopMatrix();
        
        // Draw dumbbell above the basketball court
        glPushMatrix();
        drawDumbbell(-30.0f, 1.5f, 18.0f); 
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-8.0f, 0.0f, -16.0f);
        drawPalmTree();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(8.0f,0.0f, -16.0f);
        glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
        glScalef(1.2f, 1.2f,1.2f);
        drawPalmTree();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-8.0f,0.0f, 16.0f);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        glScalef(0.8f,0.8f, 0.8f);
        drawPalmTree();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(8.0f, 0.0f,16.0f);
        glRotatef(180.0f,0.0f, 1.0f, 0.0f);
        glScalef(1.1f, 1.3f, 1.1f);
        drawPalmTree();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(0.0f,0.0f, -18.0f);
        glScalef(1.0f, 1.4f,1.0f);
        drawPalmTree();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-65.0f, 0.0f, 15.0f);  
        drawRealisticTree3D();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(45.0f, 0.0f, 0.0f);  
        drawRealisticTree3D();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(0.0f,12.0f, -10.0f);
        glScalef(0.8f, 0.8f,0.8f);
        drawOlympicRings();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-18.0f, 12.0f, -25.0f);
        glRotatef(18.0f, 0.0f, 1.0f, 0.0f);  
        glScalef(0.6f, 0.6f, 0.6f);  
        drawScoreboard(0.0f, 0.0f, 0.0f);  
        glPopMatrix();
    }
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, glutGet(GLUT_WINDOW_WIDTH), 0,glutGet(GLUT_WINDOW_HEIGHT),-1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 1.0f, 1.0f);
    
    glRasterPos2f(10,glutGet(GLUT_WINDOW_HEIGHT)- 20);
    
    const char* modeText;
    if (currentViewMode==VIEW_ORTHOGONAL) 
    {
        modeText ="View Mode: Orthogonal (Press 'm' to switch)";
    }
    else if (currentViewMode == VIEW_PERSPECTIVE)
     {
        modeText = "View Mode: Perspective (Press 'm' to switch)";
    } 
     else if(currentViewMode == VIEW_FIRST_PERSON)
      {
         modeText = "View Mode: First Person";
     }
    else
    {
        modeText ="View Mode: Unknown (Press 'm' to switch)";
    }
    
     for (const char* c= modeText;*c; c++) 
     {
         glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12,*c);
     } 
    
     glRasterPos2f(10, glutGet(GLUT_WINDOW_HEIGHT) - 40);
     const char* commonControls = "Press 'r': reset, 'l/L': cycle objects, 'h': help";
     for (const char* c = commonControls; *c; c++) 
     {
         glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
     }
     
     // Display zoom value
     glRasterPos2f(10, glutGet(GLUT_WINDOW_HEIGHT) - 60);
     char zoomText[100];
     sprintf(zoomText, "Zoom: %.2f (Use +/- keys or mouse wheel to zoom)", zoomScale);
     for (const char* c = zoomText; *c; c++) 
     {
         glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
     }
     
     // Display orbital lighting information
     if (orbitalLight) {
         glRasterPos2f(10, glutGet(GLUT_WINDOW_HEIGHT) - 80);
         char orbitalLightInfo[200];
         sprintf(orbitalLightInfo, "Orbital Light: ON  Ambient:%d%%  Diffuse:%d%%  Specular:%d%%  Shininess:%.0f",orbitalAmbient,orbitalDiffuse,orbitalSpecular,shiny);
         for (const char* c = orbitalLightInfo; *c; c++) {
             glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
         }
         
         glRasterPos2f(10, glutGet(GLUT_WINDOW_HEIGHT) - 100);
         sprintf(orbitalLightInfo, "Orbital Pos: (%.1f, %.1f, %.1f)  Distance:%d  Elevation:%.1f", orbitalDistance * cos(orbitalZh * PI / 180.0f), orbitalYlight, orbitalDistance * sin(orbitalZh * PI / 180.0f), orbitalDistance, orbitalYlight);
         for (const char* c = orbitalLightInfo; *c; c++) {
             glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
         }
     } else {
         glRasterPos2f(10, glutGet(GLUT_WINDOW_HEIGHT) - 80);
         const char* orbitalLightOff = "Orbital Light: OFF";
         for (const char* c = orbitalLightOff; *c; c++) {
             glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
         }
     }
     
     if (currentViewMode == VIEW_FIRST_PERSON) 
     {
         glRasterPos2f(10,glutGet(GLUT_WINDOW_HEIGHT)- 160);
         const char* controls1 ="Forward : press up arrow";
         for (const char* c = controls1; *c; c++)
          {
             glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12,*c);
         }

         
         glRasterPos2f(10,glutGet(GLUT_WINDOW_HEIGHT)- 180);
         const char* controls2 ="Backward : press down arrow";
         for (const char* c = controls2; *c; c++)
          {
             glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12,*c);
         }
         glRasterPos2f(10,glutGet(GLUT_WINDOW_HEIGHT)- 200);
         const char* controls5 ="Press 'q' : Turn left, Press 'e': Turn right";
         for (const char* c = controls5; *c; c++)
          {
             glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12,*c);
         }
         glRasterPos2f(10,glutGet(GLUT_WINDOW_HEIGHT)- 220);
         const char* controls6 ="Press 'z' : Turn up, Press 'x': Turn down";
         for (const char* c = controls6; *c; c++)
          {
             glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12,*c);
         }
         glRasterPos2f(10, glutGet(GLUT_WINDOW_HEIGHT) - 240);
         const char* controls4 = "For changing view direction, hold left mouse button and move mouse";
         for (const char* c = controls4; *c; c++) 
         {
             glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
         }
         glRasterPos2f(10, glutGet(GLUT_WINDOW_HEIGHT)- 260);
         const char* controls3 = "+ or -: speed, 1 or 2: sensitivity,'h':help";
         for (const char* c = controls3; *c; c++) 
         {
             glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
         }
         glRasterPos2f(10,glutGet(GLUT_WINDOW_HEIGHT) - 280);
        
        char cameraText[200];
        sprintf(cameraText, "Camera Pos:(%.1f, %.1f, %.1f)", fpCameraX,fpCameraY, fpCameraZ);
        for (const char* c = cameraText; *c; c++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12,*c);
        }
        
         glRasterPos2f(10, glutGet(GLUT_WINDOW_HEIGHT)- 300);
         
         sprintf(cameraText, "Look At:(%.1f, %.1f, %.1f)",fpLookAtX, fpLookAtY, fpLookAtZ);
         for (const char* c =cameraText; *c; c++) {
             glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
         }
         glRasterPos2f(10, glutGet(GLUT_WINDOW_HEIGHT) - 320);
         sprintf(cameraText, "Up Vector: (%.1f, %.1f, %.1f)", fpUpX,fpUpY, fpUpZ); 
         for (const char* c =cameraText; *c; c++) {
             glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
         }
         
         glRasterPos2f(10, glutGet(GLUT_WINDOW_HEIGHT) - 340);
        
        sprintf(cameraText, "Yaw: %.1f, Pitch: %.1f", fpYaw,fpPitch);
        for (const char* c =cameraText; *c; c++) 
        {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
        }
     }
    if (currentViewMode == VIEW_ORTHOGONAL||currentViewMode==VIEW_PERSPECTIVE) {
        glRasterPos2f(10, glutGet(GLUT_WINDOW_HEIGHT)-120);
        char rotationText[100];
        sprintf(rotationText, "Rotation X: %.1f,Rotation Y: %.1f",rotationX,rotationY);
        
        for (const char* c = rotationText; *c; c++) 
        {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
        }
    }
    
    //  Display removed
    glRasterPos2f(10, glutGet(GLUT_WINDOW_HEIGHT) - 20);
    glColor3f(1.0f, 1.0f, 0.0f);  
    // Text display removed
    for (const char* c = ""; *c; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }
    glColor3f(1.0f, 1.0f, 1.0f);   
     if (currentViewMode ==VIEW_FIRST_PERSON) 
     {
         
    }

    if (orbitalLight) {
        glEnable(GL_LIGHTING);
    }
    
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    // Draw fireworks
    drawFireworks();
    
    // Draw light sphere AFTER fireworks so it renders on top 
    if (orbitalLight) {
        int effectiveDistance = useCustomDistance ? customDistance : orbitalDistance;
        float orbitalLightX = sceneCenterX + effectiveDistance * cos(orbitalZh * PI / 180.0f);
        float orbitalLightY = sceneCenterY + orbitalYlight;
        float orbitalLightZ = sceneCenterZ + effectiveDistance * sin(orbitalZh * PI / 180.0f);
        
        glDisable(GL_LIGHTING);
        glDisable(GL_BLEND);
        glEnable(GL_DEPTH_TEST);
        // Explicitly reset color and material to ensure white light sphere
        glColor3f(1.0f, 1.0f, 1.0f);
        float whiteMaterial[] = {1.0f, 1.0f, 1.0f, 1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, whiteMaterial);
        drawLightSphere(orbitalLightX, orbitalLightY, orbitalLightZ, 1.0f);
        glEnable(GL_LIGHTING);
    }
    
    glutSwapBuffers();
}
void keyboard(unsigned char key,int x,int y) 
{
    (void)x; (void)y;
    switch (key) 
    {
        case 27: 
            exit(0);
            break;
        case 'r':
        case 'R':
            if (currentViewMode == VIEW_FIRST_PERSON)
             {
                
                fpCameraX =-4.0f;
                fpCameraY = 3.8f;
                fpCameraZ =36.9f;
                fpLookAtX= -3.9f;
                fpLookAtY = 3.9f;
                fpLookAtZ= 35.9f;
                fpUpX = 0.0f;
                fpUpY = 1.0f;
                fpUpZ =0.0f;
                fpYaw= -187.5f;
                fpPitch = 6.0f;
            }
            else 
            {
                cameraX =0.0f;
                cameraY = 0.0f;
                cameraZ = 50.0f;
                rotationX= 20.0f;
                rotationY =-1.0f;
            }
            break;
        case 'm':
        case 'M':
            currentViewMode = (currentViewMode +1)%3; 
            printf("Switched to view mode: %d\n", currentViewMode);
            int width = glutGet(GLUT_WINDOW_WIDTH);
            int height = glutGet(GLUT_WINDOW_HEIGHT);
            reshape(width, height);
            break;
        case 'v':
        case 'V':
            if (obj == 14) {
                dumbbellShaderMode = (dumbbellShaderMode + 1) % 7;
                printf("Dumbbell shader: %s\n", dumbbellShaderNames[dumbbellShaderMode]);
            } else if (obj == 15) {
                // Cycle through balloon shader patterns
                if (balloonShaderMode == 0) {
                    
                    balloonShaderMode = 1;
                    balloonPatternType = 0;
                    printf("Balloon shader: Wave Pattern n");
                } 
                else {
                  
                    balloonPatternType = (balloonPatternType + 1) % 4;
                    if (balloonPatternType == 0) {
                        printf("Balloon shader: Wave Pattern \n");
                    } else if (balloonPatternType == 1) {
                        printf("Balloon shader: Checkerboard Pattern \n");
                    } else if (balloonPatternType == 2) {
                        printf("Balloon shader: Radial Burst Pattern\n");
                    } else {
                        balloonShaderMode = 0;
                        balloonPatternType = 0;
                        printf("Balloon shader: Fixed Pipeline\n");
                    }
                }
            }
            break;
       
        case '+':
            if (currentViewMode==VIEW_FIRST_PERSON) 
            {
                fpMoveSpeed+= 0.1f;
                if (fpMoveSpeed >2.0f) fpMoveSpeed =2.0f;
                printf("Movement speed: %.1f\n",fpMoveSpeed);
            }
            else 
            {
                zoomScale*=1.1f;
                if (zoomScale > 5.0f) zoomScale=5.0f;
               
            }
            break;
        case '-':
            if (currentViewMode ==VIEW_FIRST_PERSON) 
            {
                fpMoveSpeed-= 0.1f;
                if (fpMoveSpeed < 0.1f) fpMoveSpeed = 0.1f;
                printf("Movement speed: %.1f\n", fpMoveSpeed);
            }
            else 
            {
                zoomScale/=1.1f;
                if (zoomScale < 0.1f) zoomScale = 0.1f;
            }
            break;
        case '1':
            if(currentViewMode == VIEW_FIRST_PERSON) {
                fpMouseSensitivity -= 0.05f;
                if (fpMouseSensitivity < 0.05f) fpMouseSensitivity = 0.05f;
                printf("Mouse sensitivity: %.2f\n",fpMouseSensitivity);
            }
            break;
        case '2':
            if (currentViewMode ==VIEW_FIRST_PERSON) {
                fpMouseSensitivity+= 0.05f;
                if (fpMouseSensitivity > 1.0f) fpMouseSensitivity = 1.0f;
                printf("Mouse sensitivity: %.2f\n",fpMouseSensitivity);
            }
            break;
        case 'e':
        case 'E': 
            if (currentViewMode== VIEW_FIRST_PERSON)
             {
                fpYaw -=fpRotationSpeed;
                updateFirstPersonLookAt();
            } 
                
            break;
        case 'q':
        case 'Q':
            if (currentViewMode== VIEW_FIRST_PERSON) 
            {
                fpYaw += fpRotationSpeed;
                updateFirstPersonLookAt();
            }
            break;
        case 'z':
        case 'Z':
            if (currentViewMode== VIEW_FIRST_PERSON) 
            {
                fpPitch+= fpRotationSpeed;
                if (fpPitch > 89.0f) fpPitch =89.0f;
                updateFirstPersonLookAt();

            }
            break;
        case 'x':
        case 'X':
            if (currentViewMode == VIEW_FIRST_PERSON) 
            {
                fpPitch -= fpRotationSpeed;
                if (fpPitch < -85.0f) fpPitch = -85.0f;
                updateFirstPersonLookAt();
            }
            break;
        case 'h':
        case 'H':

            printf("\nObject Selection:\n");
            printf("l/L: Cycle through objects/scenes\n");
            
            printf("\nShader Controls:\n");
            printf("v/V: Cycle through shader modes (forward/backward)\n");
            printf("   - 0: Fixed Pipeline (default OpenGL)\n");
            printf("   - 1: Water Shader - Animated water for swimming pool\n");
            printf("   - 2: Stadium Field - Enhanced grass field\n");
            printf("   - 3: Olympic Cauldron - Fire and glow effect\n");
            printf("   - 4: Building Shader - Modern skyscrapers with glass\n");
            printf("   - 5: Tree Shader - Enhanced bark and animated leaves\n");
            printf("   - 6: Basketball Court - Polished court surface\n");
            printf("   - 7: Mountain Shader - Terrain with snow on peaks\n");
            printf("   - 8-10: Enhanced General - High quality lighting for all objects\n");
            
            printf("\nFireworks:\n");
            printf("w/W: Toggle fireworks on/off (starts disabled)\n");
            printf("   - When enabled: Fireworks launch automatically every %.1f seconds\n", fireworkInterval);
            printf("   - f/F: Manually launch a single firework at random position\n");
            
            printf("\nDrone Show:\n");
            printf("d/D: Toggle drone show (requires orbital light to be ON)\n");
            printf("   - First press: Display 'LET'S GO BUFFS' above the stadium\n");
            printf("   - Second press: Display American Flag\n");
            printf("   - Third press: Display CU Boulder Bison\n");
            printf("   - Fourth press: Display Colorado Flag\n");
            printf("   - Fifth press: Display University Logo with Text\n");
            printf("   - Sixth press: Display Professor Contours\n");
            printf("   - Seventh press: Turn off drone show\n");
            
            printf("\nOrbital Light Controls:\n");
            printf("o/O: Toggle orbital light on/off\n");
            printf("p/P: Toggle automatic orbital light orbiting\n");
            printf("y/Y: Lower/rise orbital light elevation\n");
            printf("t/T: Rotate orbital light position\n");
            printf("i/I: Decrease/increase orbital ambient light\n");
            printf("j/J: Decrease/increase orbital diffuse light\n");
            printf("k/K: Decrease/increase orbital specular light\n");
            printf("b/B: Decrease/increase orbital shininess\n");
            printf("g: Toggle orbital light distance (10/50)- This works only in the full scene not in individual objects\n");
            printf("G: Toggle orbital smooth/flat shading: look at any curved objects(like Olympic rings)\n");
             printf("w/W: Reset orbital light to default position\n");
            printf("s/S: Toggle stadium wall animation pause/play\n");
            printf("c/C: Cycle ticket booth roof color (white -> red -> blue -> green)\n");
            printf("n: Increase skyscraper texture repetition\n");
            printf("N: Decrease skyscraper texture repetition\n");
            printf("b: Expand tree (increase height and leaf size)\n");
            printf("B: Shrink tree (decrease height and leaf size)\n");
            printf("ESC to exit\n");
            
            // Fireworks Controls
            printf("\nFireworks Controls:\n");
            printf("f/F: Launch single firework at random position\n");
            printf("w/W: Toggle fireworks on/off\n");
            printf("t/T: Launch firework show (5 fireworks)\n");

            printf("\nFirst-Person Controls\n");
            printf("Movement: Arrow keys (Up/Down:forward/back, Left/Right: strafe)\n");
            printf("Looking: Hold left mouse button and move mouse\n");
            printf("Keyboard Controls: Q/E (turn left/right), Z/X (look up/down) - This work in first person view\n");
            printf("Speed: + or - to adjust movement speed (The current Speed: %.1f)\n", fpMoveSpeed);
            printf("Sensitivity: 1 or 2 to adjust mouse sensitivity (The Current Mouse sensitivity: %.2f)\n",fpMouseSensitivity);
            printf("Mode: 'm' to switch view modes\n");
            printf("Reset: 'r' to reset camera position\n");
            printf("Zoom: Mouse wheel or +/- keys to zoom in/out (Current zoom: %.2f)\n", zoomScale);
            break;
            
        // Object selection
        case 'l':
            obj = (obj+1)%16;
            break;
        case 'L':
            obj = (obj+15)%16;
            break;

        // Orbital light controls
        case 'o':
        case 'O':
            orbitalLight = 1 - orbitalLight;
            break;
        case 'p':
        case 'P':
            orbitalMove = 1 - orbitalMove;
            break;
        case 'y':
            orbitalYlight -= 2.0f;
            if (orbitalYlight < -10.0f) orbitalYlight = -10.0f;

            break;
        case 'Y':
            orbitalYlight += 2.0f;
            if (orbitalYlight > 25.0f) orbitalYlight = 25.0f;
            break;
        //case 't':
            orbitalZh += 10;
            break;
        //case 'T':
            orbitalZh -= 10;
            break;
        case 'w':
        case 'W':
            resetOrbitalLight();
            break;
        case 'i':
            if (orbitalAmbient > 0) orbitalAmbient -= 5;
            break;
        case 'I':
            if (orbitalAmbient < 100) orbitalAmbient += 5;
            break;
        case 'j':
            if (orbitalDiffuse > 0) orbitalDiffuse -= 5;
            break;
        case 'J':
            if (orbitalDiffuse < 100) orbitalDiffuse += 5;
            break;
        case 'k':
            if (orbitalSpecular > 0) orbitalSpecular -= 5;
        
            break;
        case 'K':
            if (orbitalSpecular < 100) orbitalSpecular += 5;
            break;
        case 'b':
            if (orbitalShininess > -1) orbitalShininess -= 1;
            shiny = orbitalShininess < 0 ? 0 : pow(2.0f, orbitalShininess);
            break;
        case 'B':
            if (orbitalShininess < 7) orbitalShininess += 1;
            shiny = orbitalShininess < 0 ? 0 : pow(2.0f, orbitalShininess);
            break;
        case 'g':
            orbitalDistance = (orbitalDistance == 10) ? 50 : 10;
            break;
        case 'G':
            orbitalSmooth = 1 - orbitalSmooth;
            break;
        case 'd':
        case 'D':
            // Toggle drone show 
            if (orbitalLight) {
                droneShowActive = (droneShowActive + 1) % 7;  
                if (droneShowActive == 1) {
                    printf("Drone show: LET'S GO BUFFS!\n");
                } else if (droneShowActive == 2) 
                {
                    printf("Drone show: American Flag!\n");
                } else if (droneShowActive == 3) {
                    printf("Drone show: CU Boulder Bison!\n");
                } else if (droneShowActive == 4) {
                    printf("Drone show: Colorado Flag!\n");
                } else if (droneShowActive == 5) 
                {
                    printf("Drone show: University Logo with Text!\n");
                } else if (droneShowActive == 6) {
                    printf("Drone show: Professor!\n");
                } else {
                    printf("Drone show deactivated.\n");
                }
            } else {
                printf("Please turn on orbital light (press 'o' or 'O') first to activate drone show.\n");
            }
            break;
        case 's':
        case 'S':
            stadiumAnimationPaused = 1 - stadiumAnimationPaused;
        
            break;
        case 'c':
        case 'C':
            ticketBoothRoofColor = (ticketBoothRoofColor + 1) % 4;
            break;
        case 'n':
            skyscraperTextureRepeat += 0.5f;
            if (skyscraperTextureRepeat > 10.0f) skyscraperTextureRepeat = 10.0f;
            break;
        case 'N':
            skyscraperTextureRepeat -= 0.5f;
            if (skyscraperTextureRepeat < 0.5f) skyscraperTextureRepeat = 0.5f;
            break;
        // case '6':
        //     treeTrunkHeight += 0.5f;
        //     treeLeafScale += 0.1f;
        //     if (treeTrunkHeight > 10.0f) treeTrunkHeight = 10.0f;
        //     if (treeLeafScale > 3.0f) treeLeafScale = 3.0f;
        //     break;
        // case '7':
            treeTrunkHeight -= 0.5f;
            treeLeafScale -= 0.1f;
            if (treeTrunkHeight < 1.0f) treeTrunkHeight = 1.0f;
            if (treeLeafScale < 0.3f) treeLeafScale = 0.3f;
            break;
        // Firework controls - ON/OFF only
        case 'f':
        case 'F':
            {
                
                float x = -5.0f + (rand() % 100) / 10.0f;  
                float y = FIREWORK_LAUNCH_HEIGHT;
                float z = -20.0f - (rand() % 100) / 10.0f;  
                launchFirework(x, y, z);
        
            }
            break;
        // case 'w':
        // case 'W':
        
        //     fireworksEnabled = 1 - fireworksEnabled;
        //     if (fireworksEnabled) {
        //         printf("Fireworks ENABLED - Fireworks will launch automatically every %.1f seconds\n", fireworkInterval);
        //     } else {
        //         printf("Fireworks DISABLED - Press 'w'/'W' to enable, or 'f'/'F' to launch manually\n");
        //     }
        //     break;
    }
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) 
{
    (void)x; (void)y; 
    
    if (currentViewMode==VIEW_FIRST_PERSON)
     {
        float forwardX = fpLookAtX- fpCameraX;
        float forwardY = fpLookAtY - fpCameraY;
        float forwardZ=fpLookAtZ -fpCameraZ;
        float length = sqrt(forwardX*forwardX +forwardY *forwardY + forwardZ * forwardZ);
        forwardX/= length;
        forwardY /=length;
        forwardZ/=length;
        float rightX = forwardY*fpUpZ -forwardZ * fpUpY;
        float rightY = forwardZ* fpUpX -forwardX * fpUpZ;
        float rightZ = forwardX *fpUpY - forwardY* fpUpX;
        length = sqrt(rightX* rightX+rightY *rightY + rightZ * rightZ);
        rightX /=length;
        rightY/= length;
        rightZ /= length;
        
        switch (key) {
            case GLUT_KEY_UP:
                fpCameraX += forwardX * fpMoveSpeed;
                fpCameraY+= forwardY *fpMoveSpeed;
                fpCameraZ += forwardZ * fpMoveSpeed;
                fpLookAtX+= forwardX *fpMoveSpeed;
                fpLookAtY+= forwardY * fpMoveSpeed;
                fpLookAtZ +=forwardZ *fpMoveSpeed;
                break;
            case GLUT_KEY_DOWN:
                fpCameraX -= forwardX * fpMoveSpeed;
                fpCameraY-= forwardY * fpMoveSpeed;
                fpCameraZ -= forwardZ* fpMoveSpeed;
                fpLookAtX -=forwardX * fpMoveSpeed;
                fpLookAtY-= forwardY * fpMoveSpeed;
                fpLookAtZ -= forwardZ * fpMoveSpeed;
                break;
            case GLUT_KEY_LEFT:
                fpCameraX-=rightX * fpMoveSpeed;
                fpCameraY -= rightY *fpMoveSpeed;
                fpCameraZ -= rightZ* fpMoveSpeed;
                fpLookAtX-= rightX * fpMoveSpeed;
                fpLookAtY -= rightY *fpMoveSpeed;
                fpLookAtZ-= rightZ* fpMoveSpeed;
                break;
            case GLUT_KEY_RIGHT:
                fpCameraX+= rightX * fpMoveSpeed;
                fpCameraY += rightY * fpMoveSpeed;
                fpCameraZ+= rightZ *fpMoveSpeed;
                fpLookAtX += rightX * fpMoveSpeed;
                fpLookAtY+=rightY * fpMoveSpeed;
                fpLookAtZ += rightZ* fpMoveSpeed;
                break;
        }
    } 
    else
     {
        switch (key) {
            case GLUT_KEY_LEFT:
                rotationY -= 5.0f;
                break;
            case GLUT_KEY_RIGHT:
                rotationY += 5.0f;
                break;
            case GLUT_KEY_UP:
                rotationX -= 5.0f;
                break;
            case GLUT_KEY_DOWN:
                rotationX += 5.0f;
                break;
        }
    }
    glutPostRedisplay();
}

void mouseMotion(int x, int y) {
    if (currentViewMode == VIEW_FIRST_PERSON && mouseLookActive) 
    {
    
        int deltaX=x - lastMouseX;
        int deltaY = y - lastMouseY; 
        fpYaw += deltaX* fpMouseSensitivity;
        fpPitch -= deltaY *fpMouseSensitivity;
        if (fpPitch > 89.0f) fpPitch = 89.0f;
        if (fpPitch < -89.0f) fpPitch =-89.0f;
        lastMouseX =x;
        lastMouseY= y;
    } 
    else 
    {
        rotationY = (x- 400)* 0.5f;
        rotationX= (y-300) *0.5f;
    }
    
        glutPostRedisplay();
    }
void mouseButton(int button, int state, int x, int y)
 {
    if(currentViewMode == VIEW_FIRST_PERSON) 
    {
        if (button == GLUT_LEFT_BUTTON &&state == GLUT_DOWN)
         {
            mouseLookActive= 1;
            lastMouseX= x;
            lastMouseY =y;
            glutMotionFunc(mouseMotion);
        }
         else if(button == GLUT_LEFT_BUTTON && state == GLUT_UP) 
        {
            mouseLookActive = 0;
        }
    }
     else 
     {
        (void)x; 
        (void)y;
        if (button ==GLUT_LEFT_BUTTON && state==GLUT_DOWN) 
        {
            glutMotionFunc(mouseMotion);
        }
    }
    
    if (button == 3 && state==GLUT_DOWN) 
    { 
        zoomScale*=1.1f;
        if (zoomScale > 5.0f) zoomScale=5.0f; 
    }
    else if (button==4 && state==GLUT_DOWN) 
    { 
        zoomScale/=1.1f;
        if (zoomScale < 0.1f) zoomScale=0.1f; 
    }
}
void reshape(int width,int height) 
{
    if (height== 0) height= 1;
    glViewport(0,0,width,height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    float aspect= (float)width/ (float)height;
    
    if (currentViewMode == VIEW_ORTHOGONAL) 
    {
        float stadiumAspect =1.0f;
        if (aspect > stadiumAspect) 
        {
            float left = -20.0f* aspect;
            float right= 20.0f * aspect;
            glOrtho(left,right, -20.0f,20.0f, 0.1f,100.0f);
        } 
        else{
            float bottom = -20.0f / aspect;
            float top = 20.0f /aspect;
            glOrtho(-20.0f,20.0f,bottom, top,0.1f, 100.0f);
        }
    } 
    else if (currentViewMode == VIEW_PERSPECTIVE) 
    {
        perspective(45.0f, aspect,0.1f, 100.0f);
    } 
    else if (currentViewMode==VIEW_FIRST_PERSON) 
    {
        perspective(60.0f, aspect, 0.1f, 100.0f);
    }
    
    glMatrixMode(GL_MODELVIEW);
}
void init(void) {
    glClearColor(0.1f,0.1f, 0.2f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    
    // Seed random number generator
    srand((unsigned int)time(NULL));
    
    // Disable all OpenGL lights 
    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHT1);
    glDisable(GL_LIGHT2);
    glDisable(GL_LIGHT3);
    glDisable(GL_LIGHT4);
    glDisable(GL_LIGHT5);
    glDisable(GL_LIGHT6);
    glDisable(GL_LIGHT7);

    float ambient[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_FALSE);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_FALSE);
    
    // Initialize fireworks
    initFireworks();
    
    // Initialize fountains
    initFountain(fountainDrops1, fountainVertices1);
    initFountain(fountainDrops2, fountainVertices2);
}
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Ruban Chakaravarthi Vairava Sundaram"); 
#ifdef USEGLEW
    //  Initialize GLEW
    if (glewInit() != GLEW_OK) {
        fprintf(stderr, "Error initializing GLEW\n");
        exit(1);
    }
#endif
    texture[0] = LoadTexBMP("Stadium_wall.bmp");
    texture[1] = LoadTexBMP("Building_wall.bmp");
    texture[2] = LoadTexBMP("Stone_brick.bmp");
    texture[3] = LoadTexBMP("Water.bmp");
    texture[4] = LoadTexBMP("Roof.bmp");
    texture[5] = LoadTexBMP("Cauldron_Texture.bmp");
    texture[6] = LoadTexBMP("Tree_bark.bmp");
    texture[7] = LoadTexBMP("leaf.bmp");
    texture[8] = LoadTexBMP("light_pole.bmp");
    texture[9] = LoadTexBMP("Swimming_Brick.bmp");
    texture[10] = LoadTexBMP("Swimming_Top.bmp");
    texture[11] = LoadTexBMP("HandRail.bmp");
    texture[12] = LoadTexBMP("Cauldron_Texture_1.bmp");
    texture[13] = LoadTexBMP("football_field.bmp");
    texture[14] = LoadTexBMP("Stadium.bmp");
    texture[15] = LoadTexBMP("scoreboard.bmp");
    texture[16] = LoadTexBMP("black.bmp");
    texture[17] = LoadTexBMP("black.bmp");
    texture[18] = LoadTexBMP("basketball.bmp");  
    
    init();
    LoadDumbbellShaders();
    LoadBalloonShaders();
    LoadBalloonShaders();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouseButton);
    glutIdleFunc(idle); 
    glutMainLoop();
    cleanupFireworkSound();
    return 0;
}