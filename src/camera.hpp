#pragma once
#include <glm/glm.hpp>

struct CameraPushConstant {
    glm::vec3 cameraPos;
    float padding1;  // Needed for alignment
    glm::vec3 cameraFront;
    float padding2;
    glm::vec3 cameraUp;
    float padding3;
};