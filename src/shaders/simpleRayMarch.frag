#version 450

layout(location = 0) in vec2 fragTexCoord;  // Incoming texture coordinates
layout(location = 0) out vec4 fragColor;    // Output color

layout(set = 0, binding = 0) uniform sampler3D uTextureSampler;

layout(push_constant) uniform PushConstants {
    mat4 view;
    // mat4 projection;
    // vec3 camPos;
    // vec3 camDir;
    float fovRad;
} pushConstants;

float getCamDepth(float fovRad) {
    return 1.0/tan(fovRad/2.0);
}

void main() {
    mat4 invertView = inverse(pushConstants.view);

    vec4 cameraPosition = invertView*vec4(0.0, 0.0, 0.0, 1.0);
    vec4 rayOrigin = cameraPosition;

    vec4 fragPos = vec4(fragTexCoord.x, fragTexCoord.y, 0.0, 1.0);
    fragPos.z = -getCamDepth(pushConstants.fovRad);
    vec3 rayDirection = normalize((invertView*fragPos - cameraPosition).xyz);

    // vec4 colour = ray_march(rayOrigin.xyz, rayDirection.xyz);
    vec4 colour = vec4(0.0, 0.0, 0.0, 1.0);
    fragColor = colour;
}