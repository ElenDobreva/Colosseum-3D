#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.h"
#include "Camera.h"
#include "Colosseum.h"

unsigned int groundVAO = 0;
unsigned int groundVBO = 0;
unsigned int groundEBO = 0;

unsigned int starsVAO = 0;
unsigned int starsVBO = 0;
const int STAR_COUNT = 450;

// --- размер на прозореца ---
const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 720;

// --- камера ---
Camera camera(glm::vec3(0.0f, 15.0f, 45.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool  firstMouse = true;
bool isNight = true;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

// --- въртене на модела ---
float modelAngleY = 0.0f;
float modelAngleX = 0.0f;
bool  rotateY = false;
bool  rotateX = false;

bool wireframe = false;
bool isTopDownView = false;

// --- модел ---
Colosseum colosseum;

// callback-и
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);

int main()
{
    // --- GLFW ---
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Colosseum 3D", nullptr, nullptr);
    if (!window)
    {
        std::cout << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // заключваме курсора
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    camera.Position = glm::vec3(0.0f, 20.0f, -65.0f);
    camera.Yaw = 90.0f;
    camera.Pitch = -15.0f;
    camera.updateCameraVectors();

    // --- GLAD ---
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD\n";
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    // --- Shader ---
    Shader shader("shaders/basic.vert", "shaders/basic.frag");

    // --- зареждаме Колизеума (геометрията и VAO/VBO-тата) ---
    colosseum.init();

    // --- площад (ground) ---
    float groundSize = 80.0f;

    float groundVertices[] = {
        -groundSize, 0.0f, -groundSize,
         groundSize, 0.0f, -groundSize,
         groundSize, 0.0f,  groundSize,
        -groundSize, 0.0f,  groundSize
    };

    unsigned int groundIndices[] = {
        0, 1, 2,
        0, 2, 3
    };

    glGenVertexArrays(1, &groundVAO);
    glGenBuffers(1, &groundVBO);
    glGenBuffers(1, &groundEBO);

    glBindVertexArray(groundVAO);

    glBindBuffer(GL_ARRAY_BUFFER, groundVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(groundVertices), groundVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, groundEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(groundIndices), groundIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
        3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    // --- звездии ---
    std::vector<float> starVertices;
    starVertices.reserve(STAR_COUNT * 3);
    float starRadius = 120.0f;

    for (int i = 0; i < STAR_COUNT; ++i)
    {
        float u = (float)rand() / RAND_MAX;
        float v = (float)rand() / RAND_MAX;

        float theta = 2.0f * 3.14159265f * u;
        float phi = acosf(1.0f - v);

        float x = starRadius * sinf(phi) * cosf(theta);
        float y = starRadius * cosf(phi);
        float z = starRadius * sinf(phi) * sinf(theta);
        /*float theta = ((float)rand() / RAND_MAX) * 2.0f * 3.14159265f;

        float y = 60.0f + 20.0f * ((float)rand() / RAND_MAX);

        float x = starRadius * cosf(theta);
        float z = starRadius * sinf(theta);*/

        starVertices.push_back(x);
        starVertices.push_back(y);
        starVertices.push_back(z);
    }
    glGenVertexArrays(1, &starsVAO);
    glGenBuffers(1, &starsVBO);

    glBindVertexArray(starsVAO);

    glBindBuffer(GL_ARRAY_BUFFER, starsVBO);
    glBufferData(GL_ARRAY_BUFFER, starVertices.size()*sizeof(float), starVertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    // --- MAIN LOOP ---
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        if (rotateY)
            modelAngleY += glm::radians(15.0f) * deltaTime;

        if (rotateX)
            modelAngleX += glm::radians(15.0f) * deltaTime;

        processInput(window);

        // --- clear ---
        /*glClearColor(0.05f, 0.07f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);*/
        glm::vec3 lightColor;
        if (isNight)
        {
            // тъмно небе
            //glClearColor(0.02f, 0.03f, 0.07f, 1.0f);
            glClearColor(0.03f, 0.05f, 0.09f, 1.0f);
            lightColor = glm::vec3(0.7f, 0.75f, 0.9f);
        }
        else
        {
            // дневно небе
            //glClearColor(0.55f, 0.78f, 0.95f, 1.0f);
            glClearColor(0.60f, 0.78f, 0.94f, 1.0f);
            lightColor = glm::vec3(1.3f, 1.25f, 1.15f);
        }
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        float colorScale = isNight ? 0.6f : 1.15f;

        shader.use();
       //shader.setBool("useLighting", true);

        // --- матрици view/projection ---
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 projection = glm::perspective(
            glm::radians(camera.Zoom),
            (float)SCR_WIDTH / (float)SCR_HEIGHT,
            0.1f, 200.0f
        );

        shader.setMat4("view", view);
        shader.setMat4("projection", projection);

        // --- осветление ---
        glm::vec3 lightPos(-10.0f, 30.0f, -40.0f);
        shader.setVec3("lightPos", lightPos);
        shader.setVec3("lightColor", lightColor);
        shader.setVec3("viewPos", camera.Position);
        shader.setBool("useLighting", true);
        if (isNight)
        {
            shader.setFloat("lightingStrength", 0.1f);
        }
        else
        {
            shader.setFloat("lightingStrength", 5.5f);
        }
        /*if (isNight)
        {
            // по-слаба, „лунна“ светлина
            shader.setVec3("lightColor", glm::vec3(0.7f, 0.7f, 0.8f));
        }
        else
        {
            // силна дневна светлина
            shader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
        }

        //shader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
        shader.setVec3("viewPos", camera.Position);
        if (isNight)
        {
            shader.setBool("useLighting", false);   // без осветление, чист цвят
            shader.setMat4("model", glm::mat4(1.0f));
            shader.setVec3("color", glm::vec3(1.0f));  // бели звездички

            glPointSize(2.0f);
            glBindVertexArray(starsVAO);
            glDrawArrays(GL_POINTS, 0, STAR_COUNT);
            glBindVertexArray(0);

            shader.setBool("useLighting", true);    // обратно за останалото
        }
        else
        {
            shader.setBool("useLighting", true);
        }*/
        if (isNight)
        {
            shader.setBool("useLighting", false);
            shader.setMat4("model", glm::mat4(1.0f));
            shader.setVec3("color", glm::vec3(1.0f));

            glPointSize(2.0f);
            glBindVertexArray(starsVAO);
            glDrawArrays(GL_POINTS, 0, STAR_COUNT);
            glBindVertexArray(0);

            shader.setBool("useLighting", true);
        }

        // ---------- ПЛОЩАД ----------
        glm::mat4 groundModel = glm::mat4(1.0f);
        shader.setMat4("model", groundModel);
        glm::vec3 groundBase(0.45f, 0.43f, 0.40f);
        shader.setVec3("color", groundBase * colorScale);
        //shader.setVec3("color", glm::vec3(0.45f, 0.43f, 0.40f)); // сивкав „камък“

        glBindVertexArray(groundVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);

        // ---------- КОЛИЗЕУМ – долен етаж ----------
        glm::mat4 baseModel = glm::mat4(1.0f);
        baseModel = glm::rotate(baseModel, modelAngleX, glm::vec3(1.0f, 0.0f, 0.0f));
        baseModel = glm::rotate(baseModel, modelAngleY, glm::vec3(0.0f, 1.0f, 0.0f));

        glm::mat4 modelLower = glm::translate(baseModel, glm::vec3(0.0f, 0.0f, 0.0f));
        shader.setMat4("model", modelLower);

        glm::vec3 wallsBase1(0.88f, 0.80f, 0.63f);
        shader.setVec3("color", wallsBase1* colorScale);
        //shader.setVec3("color", glm::vec3(0.88f, 0.80f, 0.63f)); // стени
        colosseum.drawWalls();

        glm::vec3 standsBase1(0.92f, 0.86f, 0.70f);
        shader.setVec3("color", standsBase1 * colorScale);
        //shader.setVec3("color", glm::vec3(0.92f, 0.86f, 0.70f)); // трибуни
        colosseum.drawStands();

        glm::vec3 floorBase(0.96f, 0.90f, 0.70f);
        shader.setVec3("color", floorBase * colorScale);
        //shader.setVec3("color", glm::vec3(0.96f, 0.90f, 0.65f)); // под на арената (пясък)
        colosseum.drawArenaFloor();

        glm::vec3 innerWallBase(0.86f, 0.82f, 0.68f);
        shader.setVec3("color", innerWallBase * colorScale);
        //shader.setVec3("color", glm::vec3(0.86f, 0.82f, 0.68f));
        colosseum.drawArenaWall();

        glm::vec3 archesBase(0.92f, 0.86f, 0.73f);
        shader.setVec3("color", archesBase * colorScale);
        //shader.setVec3("color", glm::vec3(0.92f, 0.86f, 0.73f));
        colosseum.drawArches();

        // ---------- КОЛИЗЕУМ – горен етаж ----------
        float upperYOffset = 5.5f;
        glm::mat4 modelUpper = glm::translate(baseModel, glm::vec3(0.0f, upperYOffset, 0.0f));
        modelUpper = glm::scale(modelUpper, glm::vec3(0.9f, 0.6f, 0.9f));
        shader.setMat4("model", modelUpper);

        glm::vec3 wallsBase2(0.85f, 0.78f, 0.60f);
        shader.setVec3("color", wallsBase2* colorScale);
        //shader.setVec3("color", glm::vec3(0.85f, 0.78f, 0.60f)); // стени 2ри етаж
        colosseum.drawWalls();

        glm::vec3 standsBase2(0.90f, 0.84f, 0.69f);
        shader.setVec3("color", standsBase2 * colorScale);
       // shader.setVec3("color", glm::vec3(0.90f, 0.84f, 0.69f)); // трибуни 2ри етаж
        colosseum.drawStands();

        glm::vec3 archesBase2(0.89f, 0.84f, 0.70f);
        shader.setVec3("color", archesBase2 * colorScale);
        //shader.setVec3("color", glm::vec3(0.89f, 0.84f, 0.70f));
        colosseum.drawArches();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    if (groundEBO) glDeleteBuffers(1, &groundEBO);
    if (groundVBO) glDeleteBuffers(1, &groundVBO);
    if (groundVAO) glDeleteVertexArrays(1, &groundVAO);

    glfwTerminate();
    return 0;
}

// --- input ---
void processInput(GLFWwindow* window)
{
    static bool rWasPressed = false;
    static bool fWasPressed = false;
    static bool qWasPressed = false;
    static bool cWasPressed = false;
    static bool tWasPressed = false;
    static bool nWasPressed = false;

    // --- бутон R ---
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS && !rWasPressed)
    {
        rotateY = !rotateY;
        rWasPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_RELEASE)
    {
        rWasPressed = false;
    }

    // --- бутон F ---
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS && !fWasPressed)
    {
        rotateX = !rotateX;
        fWasPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_RELEASE)
    {
        fWasPressed = false;
    }

    // --- бутон Q ---
    if(glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS && !qWasPressed)
    {
        rotateX = false;
        rotateY = false;

        modelAngleX = 0.0f;
        modelAngleY = 0.0f;

        qWasPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_RELEASE)
    {
        qWasPressed = false;
    }

    // --- бутон C ---
    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS && !cWasPressed)
    {
        wireframe = !wireframe;

        if (wireframe)
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        else
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        cWasPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_RELEASE)
    {
        cWasPressed = false;
    }

    // --- бутон T ---
    if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS && !tWasPressed)
    {
        tWasPressed = true;

        glm::vec3 center(0.0f, 0.0f, 0.0f);
        float distance = 60.0f;

        if (!isTopDownView)
        {
            rotateX = false;
            rotateY = false;
            modelAngleX = 0.0f;
            modelAngleY = 0.0f;

            camera.SetTopDownView(center, distance);
            isTopDownView = true;
        }
        else
        {
            camera.ResetToDefaultView();
            isTopDownView = false;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_T) == GLFW_RELEASE)
    {
        tWasPressed = false;
    }

    // --- бутон N ---
    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS && !nWasPressed)
    {
        isNight = !isNight;
        nWasPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_RELEASE)
    {
        nWasPressed = false;
    }

    // --- бутон ESC ---
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // --- бутон W ---
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);

    // --- бутон S ---
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);

    // --- бутон A ---
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);

    // --- бутон D ---
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
}

// --- resize callback ---
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

// --- mouse movement ---
void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = (float)xpos;
        lastY = (float)ypos;
        firstMouse = false;
    }

    float xoffset = (float)xpos - lastX;
    float yoffset = lastY - (float)ypos;

    lastX = (float)xpos;
    lastY = (float)ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

// --- mouse scroll (zoom) ---
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll((float)yoffset);
}
