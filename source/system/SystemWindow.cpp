#include "SystemWindow.h"

// -------------------- Constructors/Destructor --------------------

SystemWindow::SystemWindow() : m_window_object(nullptr) { M_InitializeWindow(); }
SystemWindow::~SystemWindow() { glfwTerminate(); }

// -------------------- General Methods --------------------

void SystemWindow::M_InitializeWindow()
{
    // Initializing GLFW and GLEW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        exit(-1);
    }

    m_window_object = glfwCreateWindow(g_window_width_px, g_window_height_px, g_window_title, nullptr, nullptr);
    if (!m_window_object) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        exit(-1);
    }

    glfwMakeContextCurrent(m_window_object);

    // Check GLEW initialization
    GLenum glew_status = glewInit();
    if (glew_status != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW: " << glewGetErrorString(glew_status) << std::endl;
        exit(-1);
    }

    glfwSwapInterval(1);

    // Initializing User Input
    initializeSystemVariables();
    glfwSetWindowSizeCallback(m_window_object, windowSizeCallback);
    glfwSetKeyCallback(m_window_object, keyCallback);
    glfwSetCursorPosCallback(m_window_object, cursorPosCallback);
    glfwSetMouseButtonCallback(m_window_object, mouseButtonCallback);
}
bool SystemWindow::isOpen() const { return !glfwWindowShouldClose(m_window_object); }
void SystemWindow::update() const
{
    glfwSwapBuffers(m_window_object);
    glfwPollEvents();
    updateRegularSystemVariables();
}