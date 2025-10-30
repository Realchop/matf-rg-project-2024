# Tis the season

69/2022 - Lazar Jovanović

## Controls

WASD -> Move camera around  
Mouse pointer -> Move view around  
G -> Show GUI   
J/K -> increase/decrease directional lighting   
SPACE -> Pumpkin show

## Features

### Fundamental:

[x] Model with lighting    
[x] Two types of lighting with customizable colors and movement through GUI or ACTIONS    
[x] {ACTION_X} --- AFTER_M_SECONDS---Triggers---> {EVENT_A} ---> AFTER_N_SECONDS---Triggers---> {EVENT_B}    

### Group A:

[ ] Frame-buffers with post-processing   
[x] Instancing  
[ ] Off-screen Anti-Aliasing  
[ ] Parallax Mapping

### Group B:
[x] Bloom with the use of HDR  
[ ] Deferred Shading  
[ ] Point Shadows  
[ ] SSAO

### Engine improvement:

[ ] Parallel resource loading:  
Not worth it for this scene. Initially, I planned on doing a Tokyo night 
inspired scene which included ~30 models but alas, too much pain in blender.
Doing it here made no sense and I'm also _very_ tired so not bothering with
it. The biggest issue is you have to effectively split loading everything 
into two parts:
- RAM
- OpenGL context  

This is because opengl context doesn't like to share things easily and some 
not at all, so the performance you gain is decent but still capped by opengl.  
[x] Automatic resource downloading  
[x] Material system  
[x] Blending  

## Models:

Automatically downloaded for your convenience.

## Textures

None!

## About the skybox...
So yeah I couldn't find a plain night skybox that I liked so just  
kindly never turn around and everything will look fine...
