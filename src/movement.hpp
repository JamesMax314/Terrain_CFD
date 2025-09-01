#pragma once

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>


#include "vkHelper.hpp"

struct Movement {
    float yaw;
    float pitch;
    float lastX;
    float lastY;
    bool firstMouse;
    bool mouseLock;

    glm::vec3 cameraPosition;
    glm::vec3 cameraFront;
    glm::vec3 cameraUp;
    float deltaTime;
    float lastFrame;

    uint32_t currentImage;
    uint32_t currentFrame;
    VkExtent2D swapChainExtent;
};

void initMovement(Init& init, Movement& movement);
void processInput(Init& init, Movement& movement);