# Olympic Town - Final Project

**Ruban Chakaravarthi Vairava Sundaram**  
**CSCI4229/5229 Fall 2025**

## Compilation
```bash
make
```

## Execution
```bash
./final.exe
```

### Drone Show Controls
- **d/D**: Cycle through drone show displays (0-6)
  - 0: Off
  - 1: "LET'S GO BUFFS" text
  - 2: American Flag
  - 3: CU Boulder Bison
  - 4: Colorado Flag
  - 5: University Logo with Text
  - 6: Professor 

  ### Fireworks
  - **f/F**: Launch single firework
  
### Shader Controls

#### Dumbbell Shaders (Object 14)
- **l/L**: Cycle between Object, Go to Dumbbell object (keep pressing l or L until  you reach the dumbbell)
- **v/V**: When viewing the dumbbell, cycle through shader modes:
  - 0: Fixed Pipeline 
  - 1: Wireframe
  - 2: Cel Shading
  - 3: Gooch Shading
  - 4: Gouraud Shading
  - 5: Hatching
  - 6: Checkerboard

#### Hot Air Balloon Shaders (Object 15)
- **l/L**: Cycle between Object, Go to Hot Air balloon object (keep pressing l or L until  you reach the Hot Air Balloon)
- **v/V**: When viewing the hot air balloon, cycle through animated shader patterns:
  - **Upward Stripes Pattern**: Black and gold horizontal stripes that smoothly move upward
  - **Checkerboard Pattern**: Animated black and gold checkerboard tiles
  - **Radial Burst Pattern**: Rotating black and gold radial rays creating a starburst effect
  - **Fixed Pipeline**: Returns to normal black and gold striped balloon 

**Note**: 
- The balloon also features animated vertex deformation (Animated vertex deformation is applied to the balloon to create a more realistic flying effect.)

## Features

### Sports Facilities
1. Athletics Stadium
2. Basketball Court
3. Tennis Courts
4. Swimming Pool 
5. Olympic Cauldron
6. Olympic Rings

### Buildings & Structures
7. Skyscrapers
8. Ticket Booth
9. Scoreboard
10. Light Towers

### Natural Elements
11. Mountains
12. Palm Trees
13. Realistic 3D Trees

### Vehicles & Objects
14. Dumbbell 
15. Hot Air Balloon 
16. Helicopter
17. Car
18. Fountain
19. Chair
20. Table
21. Mickey Mouse

### Special Effects
22. **Drone Show** - Display multiple objects
23. **Fireworks System** - fireworks with particle effects

## CONTROLS

### Object Selection
- **l** (lowercase L): Cycle forward through objects/scenes (0-9)
- **L** (uppercase L): Cycle backward through objects/scenes

### Camera Controls (Orthogonal/Perspective Mode)
- **Arrow Keys**: Rotate the view
- **Mouse Drag**: Rotate view by dragging with left mouse button
- **+/- Keys**: Zoom in/out
- **Mouse Wheel**: Scroll to zoom in/out


### Orbital Light Controls
- **o/O**: Toggle orbital light on/off
- **p/P**: Toggle automatic orbital light orbiting
- **y/Y**: Lower/raise orbital light elevation (2.0 unit increments, -10.0 to 25.0 range)
- **t/T**: Rotate orbital light position (10 degree increments)
- **i/I**: Decrease/increase orbital ambient light (5% increments, 0-100% range)
- **j/J**: Decrease/increase orbital diffuse light (5% increments, 0-100% range)
- **k/K**: Decrease/increase orbital specular light (5% increments, 0-100% range)
- **b/B**: Decrease/increase material shininess
- **g**: Toggle orbital light distance (10 units for close/50 units for far) - Full scene only
- **G**: Toggle smooth/flat shading
- **w/W**: Reset orbital light to default position

### View Mode Controls
- **m/M**: Cycle through view modes (Orthogonal → Perspective → First Person)
- **r/R**: Reset camera/view to default position
- **h/H**: Display help information in console

### First Person Camera Controls
- **Arrow Keys**: Move forward/backward, strafe left/right
- **q/e**: Turn left/right
- **z/x**: Look up/down
- **Mouse Drag**: Look around (hold left mouse button and move mouse)
- **+/- Keys**: Increase/decrease movement speed
- **1/2 Keys**: Decrease/increase mouse sensitivity

### Texture Controls
- **6**: Increase palm tree bark and leaf size
- **7**: Decrease palm tree bark and leaf size
- **n**: Increase skyscraper texture repetition
- **N**: Decrease skyscraper texture repetition
- **s/S**: Toggle stadium wall animation on/off
- **c/C**: Cycle ticket booth roof color (white, red, blue, green)

### General Controls
- **ESC**: Exit program