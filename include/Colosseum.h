#pragma once

#include <vector>

class Shader;

class Colosseum
{
public:
    Colosseum();
    ~Colosseum();

    void init();
    
    void drawWalls();
    void drawStands();
    void drawArenaFloor();
	void drawArenaWall();
	void drawArches();

private:
    // стена
    unsigned int wallVAO, wallVBO, wallEBO;
    std::vector<float> wallVertices;            // x, y, z
    std::vector<unsigned int> wallIndices;

    // под
    unsigned int floorVAO, floorVBO, floorEBO;
    std::vector<float> floorVertices;           // x, y, z
    std::vector<unsigned int> floorIndices;

    // трибуни
    unsigned int standsVAO, standsVBO, standsEBO;
    std::vector<float> standsVertices;          // x, y, z
    std::vector<unsigned int> standsIndices;
    
    unsigned int arenaWallVAO, arenaWallVBO, arenaWallEBO;
    std::vector<float> arenaWallVertices;
    std::vector<unsigned int> arenaWallIndices;
    
    unsigned int archVAO, archVBO, archEBO;
    std::vector<float> archVertices;
    std::vector<unsigned int> archIndices;

    void generateOuterWall(int segments,
                           float a, float b,
                           float height);

    void generateArenaFloor(int segments,
                            float a, float b,
                            float yLevel);

    void generateStands(int segments,
                        float innerA, float innerB,
                        float outerA, float outerB,
                        int levels,
                        float baseY,
                        float stepHeight);
                        
    void generateArenaWall(int segments,
                           float a, float b,
                           float height,
                           float baseY);
                           
    void generateArchColumns(int segments,
                             float innerA, float innerB,
                             float outerA, float outerB,
                             float yBottom,
                             float yTop);
};
