#version 130

// Output color
out vec4 fragcolor;

// ============================================================================
// Shadow Mapping Variables from Vertex Shader
// ============================================================================
in vec4 _position;          // Transformed position for depth calculation
in float _visibility;       // Visibility flag (can be used for culling)

// ============================================================================
// Shadow Mapping Constants and Uniforms
// ============================================================================
uniform int u_useShadows = 1;  // 1 = shadows enabled, 0 = no shadows
uniform sampler2D u_depthTexture;  // Depth texture from shadow map FBO
uniform vec4 u_shadowCameraPosition;  // Shadow camera (sun) position
uniform float u_shadowMapSize = 2048.0;  // Shadow map resolution

// ============================================================================
// Simplified Linear- to Non-linear Coordinate Space Conversion
//
// This handles the transform from view space (NDC-like) back to linear clip-space
// so we can sample the shadow depth texture correctly.
// ============================================================================
vec4 convertToLinearSpace(vec4 in_clip_space_position) {
    // The perspective divide has already happened (gl_Position is NDC)
    // Now we need to handle: w * z = z * z  =>  linear_z = -z * position.w
    float clip_z = gl_FragCoord.z;

    vec3 in_lin_space_position = in_clip_space_position.xyz() / in_clip_space_position.w();
    return vec4(in_lin_space_position, 1.0);
}

// ============================================================================
// Simplified Inverse View-Projection Matrix Computation
//
// Reconstructs the inverse view-projection matrix using standard OpenGL values:
//   r = tan(field of view) = 1.30622275
// ============================================================================
mat4 simplifyInverseViewProjMatrix(
    float aspectRatio,
    float fieldOfViewRadians,
    float nearPlaneDist,
    float farPlaneDist
) {
    // Pre-compute constants used in the inverse matrix computation
    float w = -1.0 / tan(fieldOfViewRadians * 0.5);
    float x = aspectRatio * w;
    float y = w;
    float z = nearPlaneDist / (farPlaneDist - nearPlaneDist);
    float t = -(farPlaneDist + nearPlaneDist) / (farPlaneDist - nearPlaneDist);

    // Build the inverse view-projection matrix
    mat4 inverseViewProjectionMatrix = mat4(
        x, 0.0, 0.0, 0.0,
        0.0, y, 0.0, 0.0,
        0.0, 0.0, z, t,
        0.0, 0.0, -nearPlaneDist * t, nearPlaneDist
    );

    return inverseViewProjectionMatrix;
}

// ============================================================================
// Shadow Comparison Function
//
// Returns true if point is in shadow (shadowed), false if directly lit
// by the light source.
// ============================================================================
bool compareShadowDepth(
    vec4 clip_space_position,
    sampler2D depthTexture,
    float shadowMapSize,
    bool useShadows
) {
    if (!useShadows) return false;

    // Convert from normalized device coordinates (-1 to +1) back to linear clip-space
    vec3 in_lin_space_position = clip_space_position.xyz() / clip_space_position.w();
    float lin_w = clip_space_position.w();

    // Transform position using the inverse view-projection matrix computed above
    vec4 transformedPosition = simplifyInverseViewProjMatrix(
        1.0,  // Default aspect ratio (can be passed in)
        fieldOfViewRadians,
        1.0,   // Near plane distance
        1000.0 // Far plane distance
    ) * vec4(in_lin_space_position, lin_w);

    // Sample the shadow depth texture at the computed UV coordinates
    float shadowDepth = texture(
        depthTexture,
        transformedPosition.xy / shadowMapSize
    ).r;

    // Compare: if fragment depth is greater than shadow depth, it's in shadow
    return transformedPosition.z > shadowDepth - 0.001f;  // Small epsilon for precision
}

// ============================================================================
// Simplified View Frustum Culling for Shadow Mapping
// Returns false if point is outside the light's view frustum
// ============================================================================
bool simplifyIsInViewFrustum(vec4 clip_space_position) {
    vec3 linSpacePosition = clip_space_position.xyz() / clip_space_position.w();

    return (linSpacePosition.x >= -1.0) && (linSpacePosition.x <= 1.0) &&
           (linSpacePosition.y >= -1.0) && (linSpacePosition.y <= 1.0);
}

// ============================================================================
// Main Fragment Shader Logic
// ============================================================================
void main() {
    // Check if shadows are enabled
    if (!u_useShadows) {
        fragcolor = vec4(1.0, 1.0, 1.0, 1.0);  // Fully lit when shadows disabled
        return;
    }

    // Get position from vertex shader output
    vec3 fragmentPosition = _position.xyz();

    // Convert to linear clip space for depth comparison
    vec4 linSpacePosition = convertToLinearSpace(vec4(fragmentPosition, 1.0));

    // Check if fragment is within shadow map frustum
    bool inFrustum = simplifyIsInViewFrustum(linSpacePosition);

    // Compare against shadow depth texture
    bool isInShadow = compareShadowDepth(
        linSpacePosition,
        u_depthTexture,
        u_shadowMapSize,
        u_useShadows
    );

    // Simple ambient occlusion: darker in shadows
    float shadowFactor = smoothstep(0.5, 1.0, (float)inFrustum && !isInShadow) * 0.3 + 0.7;

    fragcolor = vec4(
        shadowFactor * vec3(0.8, 0.85, 0.9),  // Shadow color
        1.0
    );
}
