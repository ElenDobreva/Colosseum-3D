#include "Colosseum.h"
#include "Shader.h"

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265359f
#endif

Colosseum::Colosseum()
    : wallVAO(0), wallVBO(0), wallEBO(0),
      floorVAO(0), floorVBO(0), floorEBO(0),
      standsVAO(0), standsVBO(0), standsEBO(0),
      arenaWallVAO(0), arenaWallVBO(0), arenaWallEBO(0),
      archVAO(0), archVBO(0), archEBO(0)
{
}

Colosseum::~Colosseum()
{
    if (wallEBO)   glDeleteBuffers(1, &wallEBO);
    if (wallVBO)   glDeleteBuffers(1, &wallVBO);
    if (wallVAO)   glDeleteVertexArrays(1, &wallVAO);

    if (floorEBO)  glDeleteBuffers(1, &floorEBO);
    if (floorVBO)  glDeleteBuffers(1, &floorVBO);
    if (floorVAO)  glDeleteVertexArrays(1, &floorVAO);

    if (standsEBO) glDeleteBuffers(1, &standsEBO);
    if (standsVBO) glDeleteBuffers(1, &standsVBO);
    if (standsVAO) glDeleteVertexArrays(1, &standsVAO);

    if (arenaWallEBO) glDeleteBuffers(1, &arenaWallEBO);
    if (arenaWallVBO) glDeleteBuffers(1, &arenaWallVBO);
    if (arenaWallVAO) glDeleteVertexArrays(1, &arenaWallVAO);

    if (archEBO) glDeleteBuffers(1, &archEBO);
    if (archVBO) glDeleteBuffers(1, &archVBO);
    if (archVAO) glDeleteVertexArrays(1, &archVAO);
}

void Colosseum::init()
{
    // --- Външна стена ---
    int   wallSegments = 72;
    float wallA        = 15.0f;
    float wallB        = 10.0f;
    float wallHeight   = 8.0f;

    // --- Под на арената ---
    int   floorSegments = 72;
    float floorA        = 10.0f;
    float floorB        = 6.0f;
    float floorY        = 0.01f;

    // --- Трибуни – 7 нива ---
    int   standSegments = 72;
    float innerA        = floorA + 0.5f;
    float innerB        = floorB + 0.5f;
    float outerA        = wallA - 2.0f;
    float outerB        = wallB - 2.0f;
    int   levels        = 7;
    float baseY         = 0.8f;
    float stepHeight    = 0.6f;

	// --- Вътрешна страна ---
    int   arenaSegments = 72;
    float arenaA        = floorA - 0.6f;
    float arenaB        = floorB - 0.6f;
    float arenaHeight   = 2.0f;
    float arenaBaseY    = 0.3f;

	// --- Арки ---
    int   archSegments = 36;
	float archInnerA = wallA - 0.2f;
	float archInnerB = wallB - 0.2f;
	//float archOuter = wallA + 0.6f;
	//float archOuter = wallB + 0.6f;
    float archBottomY  = 2.3f;
    float archTopY     = 5.0f;
	float yBottom = 3.0f;
	float yTop = 6.5f;
	
	generateOuterWall(wallSegments, wallA, wallB, wallHeight);
	generateArenaFloor(floorSegments, floorA, floorB, floorY);
	generateStands(standSegments, innerA, innerB, outerA, outerB, levels, baseY, stepHeight);
	generateArenaWall(arenaSegments, arenaA, arenaB, arenaHeight, arenaBaseY);
	generateArchColumns(archSegments, wallA, wallB, wallA, wallB, archBottomY, archTopY);

    // ---------- СТЕНА ----------
    glGenVertexArrays(1, &wallVAO);
    glGenBuffers(1, &wallVBO);
    glGenBuffers(1, &wallEBO);

    glBindVertexArray(wallVAO);

    glBindBuffer(GL_ARRAY_BUFFER, wallVBO);
    glBufferData(GL_ARRAY_BUFFER,
                 wallVertices.size() * sizeof(float),
                 wallVertices.data(),
                 GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, wallEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 wallIndices.size() * sizeof(unsigned int),
                 wallIndices.data(),
                 GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    // ---------- ПОД НА АРЕНАТА ----------
    glGenVertexArrays(1, &floorVAO);
    glGenBuffers(1, &floorVBO);
    glGenBuffers(1, &floorEBO);

    glBindVertexArray(floorVAO);

    glBindBuffer(GL_ARRAY_BUFFER, floorVBO);
    glBufferData(GL_ARRAY_BUFFER,
                 floorVertices.size() * sizeof(float),
                 floorVertices.data(),
                 GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, floorEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 floorIndices.size() * sizeof(unsigned int),
                 floorIndices.data(),
                 GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    // ---------- ТРИБУНИ ----------
    glGenVertexArrays(1, &standsVAO);
    glGenBuffers(1, &standsVBO);
    glGenBuffers(1, &standsEBO);

    glBindVertexArray(standsVAO);

    glBindBuffer(GL_ARRAY_BUFFER, standsVBO);
    glBufferData(GL_ARRAY_BUFFER,
                 standsVertices.size() * sizeof(float),
                 standsVertices.data(),
                 GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, standsEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 standsIndices.size() * sizeof(unsigned int),
                 standsIndices.data(),
                 GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    //-----------Вътрешна стена--------//
    glGenVertexArrays(1, &arenaWallVAO);
    glGenBuffers(1, &arenaWallVBO);
    glGenBuffers(1, &arenaWallEBO);

    glBindVertexArray(arenaWallVAO);

    glBindBuffer(GL_ARRAY_BUFFER, arenaWallVBO);
    glBufferData(GL_ARRAY_BUFFER,
                 arenaWallVertices.size() * sizeof(float),
                 arenaWallVertices.data(),
                 GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, arenaWallEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 arenaWallIndices.size() * sizeof(unsigned int),
                 arenaWallIndices.data(),
                 GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    //-----------Арки--------//
    glGenVertexArrays(1, &archVAO);
    glGenBuffers(1, &archVBO);
    glGenBuffers(1, &archEBO);

    glBindVertexArray(archVAO);

    glBindBuffer(GL_ARRAY_BUFFER, archVBO);
    glBufferData(GL_ARRAY_BUFFER,
                 archVertices.size() * sizeof(float),
                 archVertices.data(),
                 GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, archEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 archIndices.size() * sizeof(unsigned int),
                 archIndices.data(),
                 GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}

// =================== ГЕОМЕТРИЯ ===================

void Colosseum::generateOuterWall(int segments,
                                  float a, float b,
                                  float height)
{
    wallVertices.clear();
    wallIndices.clear();

    // Височина на входовете (горен ръб) – може да я пипнеш
    float doorHeight = height * 0.55f;

    // Диапазони от сегменти, в които да има входове
    struct Range { int s, e; };
    std::vector<Range> doors;

    // 3 входа, сравнително равномерно по обиколката
    doors.push_back({ (int)(segments * 0.35f), (int)(segments * 0.40f) });
    doors.push_back({ (int)(segments * 0.55f), (int)(segments * 0.60f) });
    doors.push_back({ (int)(segments * 0.80f), (int)(segments * 0.85f) });
	

    auto isDoorSegment = [&](int i)
    {
        for (const auto& r : doors)
            if (i >= r.s && i < r.e)
                return true;
        return false;
    };

    // „Отрязаната“ част за да виждаме вътрешността (слайса)
    int cutStart = (int)(segments * 0.12f);
    int cutEnd   = (int)(segments * 0.32f);

    // ---- ВЪРХОВЕ: за всеки сегмент -> долен, среден, горен връх ----
    for (int i = 0; i <= segments; ++i)
    {
        float t     = (float)i / segments;
        float angle = t * 2.0f * (float)M_PI;

        float x = a * cosf(angle);
        float z = b * sinf(angle);

        // долен
        wallVertices.push_back(x);
        wallVertices.push_back(0.0f);
        wallVertices.push_back(z);

        // среден – горна линия на входа
        wallVertices.push_back(x);
        wallVertices.push_back(doorHeight);
        wallVertices.push_back(z);

        // горен
        wallVertices.push_back(x);
        wallVertices.push_back(height);
        wallVertices.push_back(z);
    }

    // ---- ИНДЕКСИ ----
    for (int i = 0; i < segments; ++i)
    {
        bool isCut = (i >= cutStart && i < cutEnd);
        bool isDoor = isDoorSegment(i);

        int bottom_i = 3 * i;
        int mid_i    = 3 * i + 1;
        int top_i    = 3 * i + 2;

        int bottom_next = 3 * (i + 1);
        int mid_next    = 3 * (i + 1) + 1;
        int top_next    = 3 * (i + 1) + 2;

        // --- горна част на стената (между mid и top) ---
        // рисуваме я навсякъде, освен в „отрязания“ сектор
        if (!isCut)
        {
            wallIndices.push_back(mid_i);
            wallIndices.push_back(top_i);
            wallIndices.push_back(mid_next);

            wallIndices.push_back(top_i);
            wallIndices.push_back(top_next);
            wallIndices.push_back(mid_next);
        }

        // --- долна част на стената (между bottom и mid) ---
        // пропускаме само:
        //   - където има вход (isDoor == true)
        //   - и в „отрязания“ сектор
        if (!isCut && !isDoor)
        {
            wallIndices.push_back(bottom_i);
            wallIndices.push_back(mid_i);
            wallIndices.push_back(bottom_next);

            wallIndices.push_back(mid_i);
            wallIndices.push_back(mid_next);
            wallIndices.push_back(bottom_next);
        }
    }
}


/*void Colosseum::generateOuterWall(int segments,
                                  float a, float b,
                                  float height)
{
    wallVertices.clear();
    wallIndices.clear();

    // върхове – остават си по целия кръг
    for (int i = 0; i <= segments; ++i)
    {
        float t     = (float)i / segments;
        float angle = t * 2.0f * (float)M_PI;

        float x = a * cosf(angle);
        float z = b * sinf(angle);

        wallVertices.push_back(x);
        wallVertices.push_back(0.0f);
        wallVertices.push_back(z);

        wallVertices.push_back(x);
        wallVertices.push_back(height);
        wallVertices.push_back(z);
    }

    // изрязваме част от стената – „отворена“ страна като при истинския Колизеум
    int openStart = (int)(segments * 0.18f); 
    int openEnd   = (int)(segments * 0.35f);  

    for (int i = 0; i < segments; ++i)
    {
        // ако i е в интервала [openStart, openEnd), пропускаме сегмента → дупка в стената
        if (i >= openStart && i <= openEnd)
            continue;

        unsigned int bottom_i    = 2 * i;
        unsigned int top_i       = 2 * i + 1;
        unsigned int bottom_next = 2 * (i + 1);
        unsigned int top_next    = 2 * (i + 1) + 1;

        wallIndices.push_back(bottom_i);
        wallIndices.push_back(top_i);
        wallIndices.push_back(bottom_next);

        wallIndices.push_back(top_i);
        wallIndices.push_back(top_next);
        wallIndices.push_back(bottom_next);
    }
}*/

void Colosseum::generateArenaFloor(int segments,
                                   float a, float b,
                                   float yLevel)
{
    floorVertices.clear();
    floorIndices.clear();

    floorVertices.push_back(0.0f);
    floorVertices.push_back(yLevel);
    floorVertices.push_back(0.0f);

    for (int i = 0; i <= segments; ++i)
    {
        float t     = (float)i / segments;
        float angle = t * 2.0f * (float)M_PI;

        float x = a * cosf(angle);
        float z = b * sinf(angle);

        floorVertices.push_back(x);
        floorVertices.push_back(yLevel);
        floorVertices.push_back(z);
    }

    for (int i = 1; i <= segments; ++i)
    {
        unsigned int center = 0;
        unsigned int curr   = i;
        unsigned int next   = (i == segments) ? 1 : i + 1;

        floorIndices.push_back(center);
        floorIndices.push_back(curr);
        floorIndices.push_back(next);
    }
}

void Colosseum::generateStands(int segments,
                               float innerA, float innerB,
                               float outerA, float outerB,
                               int levels,
                               float baseY,
                               float stepHeight)
{
    standsVertices.clear();
    standsIndices.clear();

    for (int level = 0; level < levels; ++level)
    {
        float t = (levels == 1) ? 0.0f : (float)level / (float)(levels - 1);

        float innerA_level = innerA + t * (outerA - innerA);
        float innerB_level = innerB + t * (outerB - innerB);

        float outerA_level = innerA_level + 0.7f;
        float outerB_level = innerB_level + 0.7f;

        float y = baseY + stepHeight * (float)level;

        int baseIndex = (int)(standsVertices.size() / 3);

        for (int i = 0; i <= segments; ++i)
        {
            float u     = (float)i / segments;
            float angle = u * 2.0f * (float)M_PI;

            float x = innerA_level * cosf(angle);
            float z = innerB_level * sinf(angle);

            standsVertices.push_back(x);
            standsVertices.push_back(y);
            standsVertices.push_back(z);
        }

        for (int i = 0; i <= segments; ++i)
        {
            float u     = (float)i / segments;
            float angle = u * 2.0f * (float)M_PI;

            float x = outerA_level * cosf(angle);
            float z = outerB_level * sinf(angle);

            standsVertices.push_back(x);
            standsVertices.push_back(y);
            standsVertices.push_back(z);
        }

        for (int i = 0; i < segments; ++i)
        {
            unsigned int inner_i    = baseIndex + i;
            unsigned int inner_next = baseIndex + i + 1;
            unsigned int outer_i    = baseIndex + (segments + 1) + i;
            unsigned int outer_next = baseIndex + (segments + 1) + i + 1;

            standsIndices.push_back(inner_i);
            standsIndices.push_back(outer_i);
            standsIndices.push_back(inner_next);

            standsIndices.push_back(inner_next);
            standsIndices.push_back(outer_i);
            standsIndices.push_back(outer_next);
        }
    }
}

void Colosseum::generateArenaWall(int segments,
                                  float a, float b,
                                  float height,
                                  float baseY)
{
    arenaWallVertices.clear();
    arenaWallIndices.clear();

    for (int i = 0; i <= segments; ++i)
    {
        float t     = (float)i / segments;
        float angle = t * 2.0f * (float)M_PI;

        float x = a * cosf(angle);
        float z = b * sinf(angle);

        arenaWallVertices.push_back(x);
        arenaWallVertices.push_back(baseY);
        arenaWallVertices.push_back(z);
        arenaWallVertices.push_back(x);
        arenaWallVertices.push_back(baseY + height);
        arenaWallVertices.push_back(z);
    }

    for (int i = 0; i < segments; ++i)
    {
        unsigned int bottom_i    = 2 * i;
        unsigned int top_i       = 2 * i + 1;
        unsigned int bottom_next = 2 * (i + 1);
        unsigned int top_next    = 2 * (i + 1) + 1;

        arenaWallIndices.push_back(bottom_i);
        arenaWallIndices.push_back(top_i);
        arenaWallIndices.push_back(bottom_next);

        arenaWallIndices.push_back(top_i);
        arenaWallIndices.push_back(top_next);
        arenaWallIndices.push_back(bottom_next);
    }
}

void Colosseum::generateArchColumns(int segments,
                                    float innerA, float innerB,
                                    float outerA, float outerB,
                                    float yBottom,
                                    float yTop)
{
    archVertices.clear();
    archIndices.clear();

    // ширина по тангента (наляво/надясно)
    const float columnWidth  = 0.35f;
    // дебелина по радиуса (навътре/навън)
    const float columnDepth  = 0.28f;

    for (int i = 0; i < segments; ++i)
    {
        float t     = (float)i / (float)segments;
        float angle = t * 2.0f * (float)M_PI;

        float cosA = cosf(angle);
        float sinA = sinf(angle);

        // център на колоната върху вътрешната елипса
        float xMid = innerA * cosA;
        float zMid = innerB * sinA;

        // радиален вектор (от центъра навън)
        float len = sqrtf(xMid * xMid + zMid * zMid);
        float rx  = xMid / len;
        float rz  = zMid / len;

        // тангенциален вектор (по периферията)
        float tx = -rz;
        float tz =  rx;

        float halfW = columnWidth * 0.5f;
        float halfD = columnDepth * 0.5f;

        // четирите ъгъла в основата (y = yBottom)
        float x1 = xMid + (-halfW) * tx + (-halfD) * rx;
        float z1 = zMid + (-halfW) * tz + (-halfD) * rz;

        float x2 = xMid + ( halfW) * tx + (-halfD) * rx;
        float z2 = zMid + ( halfW) * tz + (-halfD) * rz;

        float x3 = xMid + ( halfW) * tx + ( halfD) * rx;
        float z3 = zMid + ( halfW) * tz + ( halfD) * rz;

        float x4 = xMid + (-halfW) * tx + ( halfD) * rx;
        float z4 = zMid + (-halfW) * tz + ( halfD) * rz;

        // базов индекс за тази колона
        unsigned int base = (unsigned int)(archVertices.size() / 3);

        // долен пръстен (yBottom)
        archVertices.push_back(x1); archVertices.push_back(yBottom); archVertices.push_back(z1); // 0
        archVertices.push_back(x2); archVertices.push_back(yBottom); archVertices.push_back(z2); // 1
        archVertices.push_back(x3); archVertices.push_back(yBottom); archVertices.push_back(z3); // 2
        archVertices.push_back(x4); archVertices.push_back(yBottom); archVertices.push_back(z4); // 3

        // горен пръстен (yTop)
        archVertices.push_back(x1); archVertices.push_back(yTop); archVertices.push_back(z1);   // 4
        archVertices.push_back(x2); archVertices.push_back(yTop); archVertices.push_back(z2);   // 5
        archVertices.push_back(x3); archVertices.push_back(yTop); archVertices.push_back(z3);   // 6
        archVertices.push_back(x4); archVertices.push_back(yTop); archVertices.push_back(z4);   // 7

        // ---------- страни на правоъгълната колона (4 стени) ----------

        // Стена 1: p1–p2
        archIndices.push_back(base + 0);
        archIndices.push_back(base + 1);
        archIndices.push_back(base + 5);

        archIndices.push_back(base + 0);
        archIndices.push_back(base + 5);
        archIndices.push_back(base + 4);

        // Стена 2: p2–p3
        archIndices.push_back(base + 1);
        archIndices.push_back(base + 2);
        archIndices.push_back(base + 6);

        archIndices.push_back(base + 1);
        archIndices.push_back(base + 6);
        archIndices.push_back(base + 5);

        // Стена 3: p3–p4
        archIndices.push_back(base + 2);
        archIndices.push_back(base + 3);
        archIndices.push_back(base + 7);

        archIndices.push_back(base + 2);
        archIndices.push_back(base + 7);
        archIndices.push_back(base + 6);

        // Стена 4: p4–p1
        archIndices.push_back(base + 3);
        archIndices.push_back(base + 0);
        archIndices.push_back(base + 4);

        archIndices.push_back(base + 3);
        archIndices.push_back(base + 4);
        archIndices.push_back(base + 7);
    }
}

void Colosseum::drawWalls()
{
    glBindVertexArray(wallVAO);
    glDrawElements(GL_TRIANGLES,
                   (GLsizei)wallIndices.size(),
                   GL_UNSIGNED_INT,
                   0);
    glBindVertexArray(0);
}

void Colosseum::drawArenaFloor()
{
    glBindVertexArray(floorVAO);
    glDrawElements(GL_TRIANGLES,
                   (GLsizei)floorIndices.size(),
                   GL_UNSIGNED_INT,
                   0);
    glBindVertexArray(0);
}

void Colosseum::drawStands()
{
    glBindVertexArray(standsVAO);
    glDrawElements(GL_TRIANGLES,
                   (GLsizei)standsIndices.size(),
                   GL_UNSIGNED_INT,
                   0);
    glBindVertexArray(0);
}

void Colosseum::drawArenaWall()
{
    glBindVertexArray(arenaWallVAO);
    glDrawElements(GL_TRIANGLES,
                   (GLsizei)arenaWallIndices.size(),
                   GL_UNSIGNED_INT,
                   0);
    glBindVertexArray(0);
}

void Colosseum::drawArches()
{
    glBindVertexArray(archVAO);
    glDrawElements(GL_TRIANGLES,
                   (GLsizei)archIndices.size(),
                   GL_UNSIGNED_INT,
                   0);
    glBindVertexArray(0);
}