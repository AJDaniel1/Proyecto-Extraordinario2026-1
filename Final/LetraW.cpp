/*---------------------------------------------------------*/
/* ----------------   Proyecto Extraordinario 2026-1 -----*/
/*-----------------    2026-1   ---------------------------*/
/*-------- Alumno: [Ahuactzin Lopez Jorge Daniel] ---------*/
/*------------- No. Cuenta [314230623] ---------*/

#include <Windows.h>
#include <glad/glad.h>
#include <glfw3.h>
#include <stdlib.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <time.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>

#include <shader_m.h>
#include <camera.h>
#include <modelAnim.h>
#include <model.h>
#include <Skybox.h>
#include <iostream>
#include <mmsystem.h>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void my_input(GLFWwindow* window, int key, int scancode, int action, int mods);
void animate(void);

// Configuración
unsigned int SCR_WIDTH = 800;
unsigned int SCR_HEIGHT = 600;
GLFWmonitor* monitors;

GLuint VBO[3], VAO[3], EBO[3];

//Camara
Camera camera(glm::vec3(0.0f, 10.0f, 30.0f));
float MovementSpeed = 0.1f;
GLfloat lastX = SCR_WIDTH / 2.0f,
lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

//Timing
const int FPS = 60;
const int LOOP_TIME = 1000 / FPS;
double	deltaTime = 0.0f,
lastFrame = 0.0f;

void getResolution(void);
void myData(void);
void LoadTextures(void);
unsigned int generateTextures(char*, bool, bool);

//Para el teclado
float	movX = 0.0f,
movY = 0.0f,
movZ = -5.0f,
rotX = 0.0f;

// Variables para la animación de caída libre
bool animacionCaida = false;
float alturaInicial = 20.0f;  // Altura desde la cual cae la letra W
float tiempoCaida = 0.0f;
float velocidadY = 0.0f;
const float gravedad = 9.81f;
bool rebotando = false;
float alturaRebote = 0.0f;
float coeficienteRestitucion = 0.7f; // Coeficiente de restitución para el rebote
int numRebotes = 0;
const int maxRebotes = 3; // Máximo número de rebotes permitidos

// Posición inicial de la letra W (centrada en X y Z)
float letraW_X = 0.0f;
float letraW_Z = 0.0f;
float letraW_Y = alturaInicial; // Comienza en la altura inicial

//variables para Texturas
unsigned int	t_smile,
t_toalla,
t_unam,
t_white,
t_ladrillos,
t_texturaPersonalizada,  // Textura con iniciales
t_textura2,             // Textura para segundo elemento
t_textura3,             // Textura para tercer elemento
t_textura4;             // Textura para cuarto elemento

//Iluminación
glm::vec3 lightPosition(0.0f, 4.0f, -10.0f);
glm::vec3 lightDirection(0.0f, -1.0f, -1.0f);

// Luz
glm::vec3 lightColor = glm::vec3(0.7f);
glm::vec3 diffuseColor = lightColor * glm::vec3(0.5f);
glm::vec3 ambientColor = diffuseColor * glm::vec3(0.75f);

void getResolution() {
    const GLFWvidmode* mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
    SCR_WIDTH = mode->width;
    SCR_HEIGHT = (mode->height) - 80;
}

unsigned int generateTextures(const char* filename, bool alfa, bool isPrimitive)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;

    if (isPrimitive)
        stbi_set_flip_vertically_on_load(true);
    else
        stbi_set_flip_vertically_on_load(false);

    unsigned char* data = stbi_load(filename, &width, &height, &nrChannels, 0);
    if (data)
    {
        if (alfa)
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        else
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        return textureID;
    }
    else
    {
        std::cout << "Failed to load texture: " << filename << std::endl;
        // Si no se encuentra la textura, crear una textura de color sólido
        unsigned char solidColor[] = { 255, 0, 255, 255 }; // Magenta para indicar error
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, solidColor);
        return textureID;
    }

    stbi_image_free(data);
}

void LoadTextures()
{
    // 1. Textura con iniciales 
    t_texturaPersonalizada = generateTextures("Texturas/iniciales.jpg", 0, true);

    // 2-4. Texturas para los otros elementos
    t_textura2 = generateTextures("Texturas/white.jpg", 0, true);
    t_textura3 = generateTextures("Texturas/white.jpg", 0, true);
    t_textura4 = generateTextures("Texturas/white.jpg", 0, true);

    // Texturas existentes
    t_ladrillos = generateTextures("Texturas/bricks.jpg", 0, true);
    t_white = generateTextures("Texturas/white.jpg", 0, false);
}

void myData() {
    // Vertices para el cubo (usado para construir la letra W)
    GLfloat verticesCubo[] = {
        //Position				//texture coords
        -0.5f, -0.5f, 0.5f,		0.0f, 0.0f,	//V0 - Frontal
        0.5f, -0.5f, 0.5f,		1.0f, 0.0f,	//V1
        0.5f, 0.5f, 0.5f,		1.0f, 1.0f,	//V5
        -0.5f, -0.5f, 0.5f,		0.0f, 0.0f,	//V0
        -0.5f, 0.5f, 0.5f,		0.0f, 1.0f,	//V4
        0.5f, 0.5f, 0.5f,		1.0f, 1.0f,	//V5

        0.5f, -0.5f, -0.5f,		0.0f, 0.0f,	//V2 - Trasera
        -0.5f, -0.5f, -0.5f,	1.0f, 0.0f,	//V3
        -0.5f, 0.5f, -0.5f,		1.0f, 1.0f,	//V7
        0.5f, -0.5f, -0.5f,		0.0f, 0.0f,	//V2
        0.5f, 0.5f, -0.5f,		0.0f, 1.0f,	//V6
        -0.5f, 0.5f, -0.5f,		1.0f, 1.0f,	//V7

        -0.5f, 0.5f, 0.5f,		0.0f, 1.0f,	//V4 - Izq
        -0.5f, 0.5f, -0.5f,		0.0f, 1.0f,	//V7
        -0.5f, -0.5f, -0.5f,	0.0f, 1.0f,	//V3
        -0.5f, -0.5f, -0.5f,	0.0f, 1.0f,	//V3
        -0.5f, 0.5f, 0.5f,		0.0f, 1.0f,	//V4
        -0.5f, -0.5f, 0.5f,		0.0f, 1.0f,	//V0

        0.5f, 0.5f, 0.5f,		1.0f, 0.0f,	//V5 - Der
        0.5f, -0.5f, 0.5f,		1.0f, 0.0f,	//V1
        0.5f, -0.5f, -0.5f,		1.0f, 0.0f,	//V2
        0.5f, 0.5f, 0.5f,		1.0f, 0.0f,	//V5
        0.5f, 0.5f, -0.5f,		1.0f, 0.0f,	//V6
        0.5f, -0.5f, -0.5f,		1.0f, 0.0f,	//V2

        -0.5f, 0.5f, 0.5f,		0.0f, 1.0f,	//V4 - Sup
        0.5f, 0.5f, 0.5f,		0.0f, 1.0f,	//V5
        0.5f, 0.5f, -0.5f,		0.0f, 1.0f,	//V6
        -0.5f, 0.5f, 0.5f,		0.0f, 1.0f,	//V4
        -0.5f, 0.5f, -0.5f,		0.0f, 1.0f,	//V7
        0.5f, 0.5f, -0.5f,		0.0f, 1.0f,	//V6

        -0.5f, -0.5f, 0.5f,		1.0f, 1.0f,	//V0 - Inf
        -0.5f, -0.5f, -0.5f,	1.0f, 1.0f,	//V3
        0.5f, -0.5f, -0.5f,		1.0f, 1.0f,	//V2
        -0.5f, -0.5f, 0.5f,		1.0f, 1.0f,	//V0
        0.5f, -0.5f, -0.5f,		1.0f, 1.0f,	//V2
        0.5f, -0.5f, 0.5f,		1.0f, 1.0f,	//V1
    };

    // Vertices para el piso
    float verticesPiso[] = {
        // posiciones          // Coordenadas de texturas
         50.5f,  50.5f, 0.0f,   10.0f, 10.0f, // top right
         50.5f, -50.5f, 0.0f,   10.0f, 0.0f,  // bottom right
        -50.5f, -50.5f, 0.0f,   0.0f, 0.0f,   // bottom left
        -50.5f,  50.5f, 0.0f,   0.0f, 10.0f   // top left 
    };
    unsigned int indicesPiso[] = {
        0, 1, 3, // first triangle
        1, 2, 3  // second triangle
    };

    glGenVertexArrays(3, VAO);
    glGenBuffers(3, VBO);
    glGenBuffers(3, EBO);

    // Configurar VAO para cubos (letra W)
    glBindVertexArray(VAO[0]);
    glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesCubo), verticesCubo, GL_STATIC_DRAW);

    // Atributo posicion
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Atributo coordenada de textura
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Configurar VAO para piso
    glBindVertexArray(VAO[1]);
    glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesPiso), verticesPiso, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO[1]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indicesPiso), indicesPiso, GL_STATIC_DRAW);

    // Atributo posicion
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Atributo coordenada de textura
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

// Función para calcular la animación de caída libre con rebote
void animarCaidaLibre() {
    if (!animacionCaida) return;

    // Incrementar el tiempo (usando deltaTime para velocidad real)
    tiempoCaida += 0.016f; // Aproximadamente 60 FPS

    // Fórmula de caída libre: y = y0 + v0*t - 0.5*g*t^2
    // Implementar con integración numérica para rebotes

    if (!rebotando) {
        // Caída inicial
        velocidadY -= gravedad * 0.016f;
        letraW_Y += velocidadY * 0.016f;

        // Verificar colisión con el suelo (Y = 0)
        if (letraW_Y <= 0.0f && numRebotes < maxRebotes) {
            letraW_Y = 0.0f;
            rebotando = true;
            alturaRebote = -velocidadY * coeficienteRestitucion;
            velocidadY = alturaRebote;
            numRebotes++;
            std::cout << "Rebote #" << numRebotes << " - Altura: " << alturaRebote << std::endl;
        }
        else if (letraW_Y <= 0.0f && numRebotes >= maxRebotes) {
            // Terminar animación después del máximo de rebotes
            letraW_Y = 0.0f;
            animacionCaida = false;
            tiempoCaida = 0.0f;
            numRebotes = 0;
            std::cout << "Animación de caída completada." << std::endl;
        }
    }
    else {
        // Fase de rebote
        velocidadY -= gravedad * 0.016f;
        letraW_Y += velocidadY * 0.016f;

        // Cuando la velocidad se vuelve negativa, comenzamos a caer de nuevo
        if (velocidadY < 0.0f) {
            rebotando = false;
        }
    }
}

void animate(void) {
    // Animar la caída de la letra W si está activada
    animarCaidaLibre();
}

void dibujarLetraW(Shader& shader, glm::mat4& view, glm::mat4& projection) {
    shader.use();
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);

    // Dibujar la letra W formada por 4 elementos
    // Elemento 1 (izquierdo) - Con textura personalizada
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(letraW_X - 4.0f, letraW_Y, letraW_Z));
    model = glm::scale(model, glm::vec3(1.0f, 6.0f, 1.0f));
    shader.setMat4("model", model);
    shader.setVec3("aColor", 1.0f, 1.0f, 1.0f);
    glBindTexture(GL_TEXTURE_2D, t_texturaPersonalizada);
    glBindVertexArray(VAO[0]);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    // Elemento 2 - Con textura diferente
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(letraW_X - 1.0f, letraW_Y - 0.1f, letraW_Z));
    model = glm::rotate(model, glm::radians(-45.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, glm::vec3(1.0f, 7.5f, 1.0f));
    shader.setMat4("model", model);
    glBindTexture(GL_TEXTURE_2D, t_textura2);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    // Elemento 3 - Con textura diferente
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(letraW_X + 1.5f, letraW_Y - 0.1f, letraW_Z));
    //model = glm::rotate(model, glm::radians(45.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, glm::vec3(1.0f, 6.0f, 1.0f));
    shader.setMat4("model", model);
    glBindTexture(GL_TEXTURE_2D, t_textura3);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    // Elemento 4 (derecho) - Con textura diferente
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(letraW_X + 4.5f, letraW_Y, letraW_Z));
    model = glm::rotate(model, glm::radians(-45.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, glm::vec3(1.0f, 8.0f, 1.0f));
    shader.setMat4("model", model);
    glBindTexture(GL_TEXTURE_2D, t_textura4);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void dibujarPiso(Shader& shader, glm::mat4& view, glm::mat4& projection) {
    shader.use();
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, -4.0f, 0.0f));
    model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::scale(model, glm::vec3(5.0f, 5.0f, 1.0f));
    shader.setMat4("model", model);
    shader.setVec3("aColor", 0.8f, 0.8f, 0.8f);

    glBindTexture(GL_TEXTURE_2D, t_ladrillos);
    glBindVertexArray(VAO[1]);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

int main() {
    // Inicializar GLFW
    glfwInit();

    // Crear ventana
    monitors = glfwGetPrimaryMonitor();
    getResolution();

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Proyecto Extraordinario 2026-1 - Letra W con Caida Libre", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwSetWindowPos(window, 0, 30);
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetKeyCallback(window, my_input);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    // Inicializar GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Configurar estado de OpenGL
    LoadTextures();
    myData();
    glEnable(GL_DEPTH_TEST);

    // Compilar shaders
    Shader myShader("shaders/shader_texture_color.vs", "shaders/shader_texture_color.fs");
    Shader staticShader("Shaders/shader_Lights.vs", "Shaders/shader_Lights_mod.fs");
    Shader skyboxShader("Shaders/skybox.vs", "Shaders/skybox.fs");

    // Configurar skybox
    vector<std::string> faces{
        "resources/skybox/right.jpg",
        "resources/skybox/left.jpg",
        "resources/skybox/top.jpg",
        "resources/skybox/bottom.jpg",
        "resources/skybox/front.jpg",
        "resources/skybox/back.jpg"
    };

    Skybox skybox = Skybox(faces);
    skyboxShader.use();
    skyboxShader.setInt("skybox", 0);

    // Cargar modelos (opcional, si quieres agregar más elementos)
    Model piso("resources/objects/piso/piso.obj");

    // Bucle principal
    while (!glfwWindowShouldClose(window)) {
        // Tiempo
        lastFrame = SDL_GetTicks();

        // Input y animación
        animate();

        // Render
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Matrices de vista y proyección
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 10000.0f);
        glm::mat4 view = camera.GetViewMatrix();

        // Dibujar piso
        dibujarPiso(myShader, view, projection);

        // Dibujar letra W
        dibujarLetraW(myShader, view, projection);

        // Dibujar skybox
        skyboxShader.use();
        skybox.Draw(skyboxShader, view, projection, camera);

        // Control de framerate
        deltaTime = SDL_GetTicks() - lastFrame;
        if (deltaTime < LOOP_TIME) {
            SDL_Delay((int)(LOOP_TIME - deltaTime));
        }

        // Intercambiar buffers
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Limpieza
    glDeleteVertexArrays(3, VAO);
    glDeleteBuffers(3, VBO);
    glDeleteBuffers(3, EBO);
    glfwTerminate();

    return 0;
}

void my_input(GLFWwindow* window, int key, int scancode, int action, int mode) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, (float)deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, (float)deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, (float)deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, (float)deltaTime);

    // Activar/desactivar animación de caída con barra espaciadora
    if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
        if (!animacionCaida) {
            // Iniciar animación
            animacionCaida = true;
            tiempoCaida = 0.0f;
            velocidadY = 0.0f;
            letraW_Y = alturaInicial;
            rebotando = false;
            numRebotes = 0;
            std::cout << "Iniciando animación de caída libre..." << std::endl;
            std::cout << "Altura inicial: " << alturaInicial << std::endl;
        }
        else {
            // Reiniciar posición sin detener
            letraW_Y = alturaInicial;
            tiempoCaida = 0.0f;
            velocidadY = 0.0f;
            rebotando = false;
            numRebotes = 0;
            std::cout << "Reiniciando animación..." << std::endl;
        }
    }

    // Reiniciar completamente la animación con R
    if (key == GLFW_KEY_R && action == GLFW_PRESS) {
        animacionCaida = false;
        letraW_Y = alturaInicial;
        tiempoCaida = 0.0f;
        velocidadY = 0.0f;
        rebotando = false;
        numRebotes = 0;
        std::cout << "Animación reiniciada completamente." << std::endl;
    }
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    double xoffset = xpos - lastX;
    double yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    camera.ProcessMouseScroll(yoffset);
}