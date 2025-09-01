#include "movement.hpp"

void moveCamera(Movement& move, const glm::vec3& offset) {
    glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 cameraFrontNoUp = glm::vec3(move.cameraFront[0], 0.0f, move.cameraFront[2]); // Allows motion only in the plain 
    move.cameraPosition += offset[0]*glm::cross(cameraFrontNoUp, worldUp) + offset[1]*worldUp + offset[2]*cameraFrontNoUp;
}

void updateCameraVectors(Movement* move) {
    glm::vec3 front;
    front.x = cos(glm::radians(move->yaw)) * cos(glm::radians(move->pitch));
    front.y = sin(glm::radians(move->pitch));
    front.z = sin(glm::radians(move->yaw)) * cos(glm::radians(move->pitch));
    move->cameraFront = glm::normalize(front);
}

void processInput(Init& init, Movement& move) {
    if (!move.mouseLock) {
        return;
    }

    const float cameraSpeed = 2.5f * move.deltaTime; // Adjust speed based on delta time

    if (glfwGetKey(init.window, GLFW_KEY_W) == GLFW_PRESS) {
        moveCamera(move, glm::vec3(0.0f, 0.0f, cameraSpeed)); // Move forward
    }
    if (glfwGetKey(init.window, GLFW_KEY_S) == GLFW_PRESS) {
        moveCamera(move, glm::vec3(0.0f, 0.0f, -cameraSpeed)); // Move backward
    }
    if (glfwGetKey(init.window, GLFW_KEY_A) == GLFW_PRESS) {
        moveCamera(move, glm::vec3(-cameraSpeed, 0.0f, 0.0f)); // Move left
    }
    if (glfwGetKey(init.window, GLFW_KEY_D) == GLFW_PRESS) {
        moveCamera(move, glm::vec3(cameraSpeed, 0.0f, 0.0f)); // Move right
    }
    if (glfwGetKey(init.window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        moveCamera(move, glm::vec3(0.0f, -cameraSpeed, 0.0f)); // Move down
    }
    if (glfwGetKey(init.window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        moveCamera(move, glm::vec3(0.0f, cameraSpeed, 0.0f)); // Move up
    }
}

static void toggleMouseLock(GLFWwindow* window) {
    auto move = reinterpret_cast<Movement*>(glfwGetWindowUserPointer(window));
    move->mouseLock = !move->mouseLock;

    if (move->mouseLock) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    } else {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
}

static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE) {
        toggleMouseLock(window);
    }
}

static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    auto move = reinterpret_cast<Movement*>(glfwGetWindowUserPointer(window));

    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        toggleMouseLock(window);
    }
}

void processMouseMovement(float dx, float dy, Movement* move) {
    const float sensitivity = 0.1f;
    dx *= sensitivity;
    dy *= sensitivity;

    move->yaw += dx;
    move->pitch += dy;

    // Constrain the pitch to prevent flipping
    if (move->pitch > 89.0f) move->pitch = 89.0f;
    if (move->pitch < -89.0f) move->pitch = -89.0f;

    updateCameraVectors(move);
}

static void mouseCallback(GLFWwindow* window, double xpos, double ypos) {
    auto move = reinterpret_cast<Movement*>(glfwGetWindowUserPointer(window));
    if (!move->mouseLock) {
        return;
    }

    if (move->firstMouse) {
        move->lastX = xpos;
        move->lastY = ypos;
        move->firstMouse = false;
    }

    float dx = xpos - move->lastX;
    float dy = move->lastY - ypos; // Reversed since y-coordinates go from bottom to top

    move->lastX = xpos;
    move->lastY = ypos;

    processMouseMovement(dx, dy, move);
}

void initMovement(Init& init, Movement& move) {
    move.currentFrame = 0;
    move.lastFrame = glfwGetTime();
    glfwSetWindowUserPointer(init.window, &move);

    glfwSetCursorPosCallback(init.window, mouseCallback);
    glfwSetMouseButtonCallback(init.window, mouseButtonCallback);

    toggleMouseLock(init.window);
    glfwSetKeyCallback(init.window, keyCallback);
}