#version 450

layout(set = 0, binding = 0) uniform sampler3D volumeTexture;

layout(location = 0) in vec2 fragCoord;
layout(location = 0) out vec4 outColor;

void main() {
    // Static camera setup
    vec3 cameraPos = vec3(0.5, 0.5, 0.1);    // Position outside the volume
    vec3 cameraFront = vec3(0.0, 0.0, 1.0);    // Looking along positive Z
    vec3 cameraUp = vec3(0.0, 1.0, 0.0);       // Up vector
    
    // Convert fragment coordinates to NDC space (-1 to 1)
    vec2 ndc = (fragCoord * 2.0) - 1.0;
    
    // Calculate ray direction with fixed FOV
    vec3 right = normalize(cross(cameraFront, cameraUp));
    float tanFov = tan(radians(45.0) * 0.5);
    vec3 rayDir = normalize(
        cameraFront +
        right * ndc.x * tanFov * 1.0 +  // aspect ratio simplified to 1.0
        cameraUp * ndc.y * tanFov
    );

    // Ray marching parameters
    const int MAX_STEPS = 100;
    const float STEP_SIZE = 0.05;
    vec3 pos = cameraPos;
    vec4 color = vec4(0.0);
    color.a = 1.0;

    // Ray march through volume
    for(int i = 0; i < MAX_STEPS; i++) {
        // if(color.a >= 0.95) break;
        
        // Sample the 3D texture
        vec4 sampledColor = texture(volumeTexture, pos); // Scale down for visibility
        
        // Accumulate color (front-to-back blending)
        color.rgb += sampledColor.rgb;
        
        pos += rayDir * STEP_SIZE;
        
        // // Break if we're outside the volume
        // if(pos.x < 0.0 || pos.x > 1.0 || 
        //    pos.y < 0.0 || pos.y > 1.0 || 
        //    pos.z < 0.0 || pos.z > 1.0) break;
    }

    outColor = color;
}