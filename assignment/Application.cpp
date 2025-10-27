#include "Application.h"

unsigned Application::Run() const 
{
    while(!glfwWindowShouldClose(m_window)) 
    {
        glfwPollEvents();
        glClear(GL_COLOR_BUFFER_BIT);

        // Rendering code would go here
        if (glfwGetKey(m_window, GLFW_KEY_Q) == GLFW_PRESS)
            glfwSetWindowShouldClose(m_window, true);

        glfwSwapBuffers(m_window);
    }

    return EXIT_SUCCESS;
}