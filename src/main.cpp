#include "objects.hpp"
#include "matrix.hpp"
#include "shaderClass.hpp"
#include "glad/glad.h"
#include <GLFW/glfw3.h>


#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <iostream>
#include <fstream>
#include <array>
#include <string>


int WIDTH = 800;
int HEIGHT = 600;
float NEAR = 0.01f;
float FAR = 100.0f;
float FOV = 90.0f;


std::array<float, 16> projection;

vector3 cameraPos = {0.0f, 0.0f,  0.0f};


float testScaling = 1.0f;
float testTras = 0.0f;
float testRot = 0.0f;
bool on = false;

float deltaTime = 0.0f;
float lastFrame = 0.0f; 

// cuando se resizesea la pantalla se llama a esta funcion para acomodar todo al nuevo tamaño
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    WIDTH = width;
    HEIGHT = height;
    // los primeros dos parametros setean la posicion de la 
    // esquina inferior izquerda de la pantalla,
    // el viewport tiene el mismo tamaño que la pantalla, pero puede tener cualquier otro
    glViewport(0, 0, width, height);

    projection = ProjPerspective(FOV, NEAR, FAR, width, height);
} 

// pa que tu crees que funciona esta a?
void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
        glfwSetWindowShouldClose(window, true);
    }
    
    float cameraSpeed = 2.5f * deltaTime; 
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
        // cameraPos += cameraSpeed * cameraFront;
        // testScaling += 10 * deltaTime;
        cameraPos.z += deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
        // cameraPos -= cameraSpeed * cameraFront;
        // testScaling -= 10 * deltaTime;
        cameraPos.z -= deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
        // cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
        // testTras -= deltaTime;
        cameraPos.x -= deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
        // cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
        // testTras += deltaTime;
        cameraPos.x += deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS){
        testRot += deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS){
        testRot -= deltaTime;   
    }
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS){
        on = true;
    }
    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS){
        on = false;
    }
    
}


void GenTexture(unsigned int* tex, std::string nombreTex, unsigned short imageFormat){
    // vamos textura por textura haceindo esto:
    glGenTextures(1, tex); 
    glBindTexture(GL_TEXTURE_2D, *tex);

    // set the texture wrapping/filtering options (on the currently bound texture object)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);


    stbi_set_flip_vertically_on_load(true);
    int width, height, nrChannels;
    unsigned char *data = stbi_load(nombreTex.c_str(), &width, &height, &nrChannels, 0);

    if(data){
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, imageFormat, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else{
        std::cout << "Fail to load texture" << "\n";
    }
    stbi_image_free(data);
}


void GenAllTextures(unsigned int* texs){
    
    GenTexture(&texs[0], "./assets/wall.jpg", GL_RGB);
    GenTexture(&texs[1], "./assets/awesomeface.png", GL_RGBA);
}


int main()
{
    // -----------THE WINDOW CRATION
    // inicializacion, no-hard-constraids de version min y max soportada
    // y el profile core
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif


    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    // le decimos a GLFW que el contexto de la window es el main contexto del hilo actual
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // seteamos glad para qe agarre los punteros segun la targeta grafica
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // -------- CREATIN AND LINKIN SHADERS
    Shader mainShader("shaders/VertexShader.vert", "shaders/FragmentShader.frag");
    
    float cube_vertices[] = {
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,
        0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,

        -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,

        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,

        0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,

        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f,

        -0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f
    };

    

    int x = 0;
    int y = 0;
    float radio = 0.2;
    int numeroSides = 36;
    GLfloat pi2 = 2 * PI;
    int numeroVertices = numeroSides + 2;
    float circle_vertices[numeroVertices * 8];
    unsigned int circle_id[numeroSides * 3];

    circle_vertices[0] = x;
    circle_vertices[1] = y;
    circle_vertices[2] = 0;
    circle_vertices[3] = 1.0f;
    circle_vertices[4] = 1.0f;
    circle_vertices[5] = 1.0f;
    circle_vertices[6] = 0.0f;
    circle_vertices[7] = 0.0f;


    
    for (int i = 1; i < numeroVertices; i++)
    {
        circle_vertices[(i * 8) + 0] = (x + (cos((i * pi2) / numeroSides) * radio));
        circle_vertices[(i * 8) + 1] = (y + (sin((i * pi2) / numeroSides) * radio));
        circle_vertices[(i * 8) + 2] = 0;
        circle_vertices[(i * 8) + 3] = 1.0f; //(i + 0) % 3 == 0? 1.0f : 0.0f;
        circle_vertices[(i * 8) + 4] = 1.0f;
        circle_vertices[(i * 8) + 5] = 1.0f;
        circle_vertices[(i * 8) + 6] = 0.0f;
        circle_vertices[(i * 8) + 7] = 0.0f;

    }
    
    for (int i = 0; i < numeroSides; i++)
    {
        circle_id[(i * 3) + 0] = 0;
        circle_id[(i * 3) + 1] = i + 1;
        circle_id[(i * 3) + 2] = i + 2;
    }
    

    float vertices[] = {
        // vertex coord           colors         texture
        0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 1.0f,  1.0f, 1.0f,   // top right
        0.5f, -0.5f, 0.0f,   1.0f, 1.0f, 1.0f,  1.0f, 0.0f, // bottom right
        -0.5f, -0.5f, 0.0f,  1.0f, 1.0f, 1.0f,  0.0f, 0.0f, // bottom left
        -0.5f,  0.5f, 0.0f,  1.0f, 1.0f, 1.0f,  0.0f, 1.0f   // top left 
    };

    unsigned int indices[] = {  // note that we start from 0!
        0, 1, 3,   // first triangle
        1, 2, 3    // second triangle
    }; 

    int off_circle[] = {0, 3, 6};
    int groupVertex_circle[] = {3, 3, 2};
    int off_quad[] = {0, 3, 6};
    int groupVertex_quad[] = {3, 3, 2};
    int groupVertex_cube[] = {3, 3, 2};
    

    object circulo = object();
    circulo.setBuffers(circle_vertices, sizeof(circle_vertices), groupVertex_circle, 8, off_circle, 3, circle_id, sizeof(circle_id));

    object cuadrado = object();
    cuadrado.setBuffers(vertices,sizeof(vertices),groupVertex_quad, 8, off_quad, 3, indices, sizeof(indices));

    object cubo = object();
    cubo.setBuffers(cube_vertices, sizeof(cube_vertices), groupVertex_cube, 8, off_quad, 3);

   

    circulo.name = "circulo";
    cuadrado.name = "cuadrado";
    cubo.name = "cubo";


    Node scene = Node(nullptr);
    Node circuloNode = Node(&circulo, &scene);
    Node cuboNode = Node(&cubo, &scene);
    Node cuadradoNode = Node(&cuadrado, &circuloNode);


    // ---------- generar y setear texturas ---------- 
    // unsigned int texture1, texture2;
    unsigned int texs[] = {0, 0};
    GenAllTextures(texs);

    
    unsigned int texss[] = {texs[0], texs[1]};
    cuadrado.textures = texss;
    cuadrado.texLen = 2;

    cuadrado.SetPosition(0, 0.5f, 0);





    // -----------------------------------------
    // I
    std::array<float, 16> orthografhic = ProjOrthografhic();

    vector3 V = {0.0f, 1.0f, 0.0f}; // up
    vector3 N = {0.0f, 0.0f, 1.0f}; // targuet
    std::array<float, 16> view = makeView(&N, &V);

    float currentFrame;
    glEnable(GL_DEPTH_TEST);
    
    std::cout << printTree(&scene, "", 0);


    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    // THE RENDER LOOP
    while(!glfwWindowShouldClose(window))
    {
        processInput(window);
        // todo en gl es un estado de una maquina de estados, tonces
        // glClearColor setea un estado, y glClear lo usa
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // state-setting funtion
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // state-using duntion
        
        mainShader.use();
        glUniform1i(glGetUniformLocation(mainShader.ID, "texture1"), 0); // set it manually
        mainShader.setInt("texture2", 1); // or with shader class
        
        currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame; 


        view[14] = cameraPos.z;
        view[12] = cameraPos.x;

        
        glUniformMatrix4fv(glGetUniformLocation(mainShader.ID, "view"), 1, GL_FALSE, view.data());
        // if(on){
            glUniformMatrix4fv(glGetUniformLocation(mainShader.ID, "projection"), 1, GL_FALSE, orthografhic.data());
        // }
        // else{
        //     glUniformMatrix4fv(glGetUniformLocation(mainShader.ID, "projection"), 1, GL_FALSE, orthografhic.data());
        // }
        
        
        
        circulo.SetPosition(testTras, 0, 0);
        circulo.SetLocalRotate(testRot, 0, 0, 1);
        circulo.SetLocalScale(testScaling, 1, 1);


        // este es el arbol de escena en accion, propagando los localTransform
        // hacia cada global transform 
        // cada objeto debe tener su global listo para cuando llegue la hora de multiplicarlo por el view 
        PropagateModel(&scene);

        
        circulo.DrawObject(mainShader.ID, numeroSides * 3, false);
        cuadrado.DrawObject(mainShader.ID, 6, true);


        cubo.SetLocalRotate(Degr2Rad(testRot), 0.5f, 0.5f, 0.5f);
        glUniformMatrix4fv(glGetUniformLocation(mainShader.ID, "model"), 1, GL_FALSE, cubo.globalTransform.data()); 
        glUniform1i(glGetUniformLocation(mainShader.ID, "hasTexture"), true); 

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texs[0]);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texs[1]);

        glBindVertexArray(cubo.vao);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        



        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // CLEAN UP
    cuadrado.~object();
    circulo.~object();
    cubo.~object();
    
  
    glfwTerminate();
    return 0;
}