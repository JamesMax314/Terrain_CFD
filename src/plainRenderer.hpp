#pragma once

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "vkHelper.hpp"
#include "shaderHelper.hpp"
#include "movement.hpp"

struct UniformBufferObject {
    alignas(16) glm::mat4 model;
    alignas(16) glm::mat4 view;
    alignas(16) glm::mat4 proj;
};

void createUniformBuffers(Init& init, RenderData& data);

int allocate_command_buffers(Init& init, RenderData& data);
int record_command_buffer_for_frame(Init& init, RenderData& data, std::vector<texture>& textures);
int create_graphics_pipeline(Init& init, RenderData& data, std::vector<texture>& textures);

void updateUniformBuffer(Init& init, RenderData& data, Movement& move);
int draw_frame(Init& init, RenderData& data, std::vector<texture>& textures);

