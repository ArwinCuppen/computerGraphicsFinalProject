#version 130

// Output color
out vec4 fragcolor;

// Variables from vertex to fragment shader
in vec3 _position;
in vec2 _uv;

// ============================================================================
// Wave Animation Parameters (passed as uniforms)
// ============================================================================
uniform float u_time;         // Time in seconds for wave animation
uniform vec2 u_scrollVector;  // UV scroll speed for continuous flow
uniform float u_waveSpeed;    // Speed of wave propagation
uniform float u_waveFrequency;   // Frequency of waves (higher = more waves)
uniform float u_waveAmplitude;    // Wave height
uniform vec3 u_waterColorBase;   // Base water color

// ============================================================================
// Simple Pseudo-Random Function for Noise Variation
// ============================================================================
float pseudoRandom(float n) {
    return fract(sin(n) * 1e4);
}

// ============================================================================
// 2D Simplex-like Noise for Water Surface Displacement
// ============================================================================
float noise(vec2 p) {
    vec2 i = floor(p);
    vec2 f = fract(p);

    // Fade function for smooth interpolation
    vec2 u = f * f * (3.0 - 2.0 * f);

    float res = mix(
        mix(pseudoRandom(i.x + i.y), pseudoRandom(i.x + 1.0 + i.y), u.x),
        mix(pseudoRandom(i.x + 1.0 + i.y + 1.0), pseudoRandom(i.x + 2.0 + i.y), u.x),
        u.y
    );

    return res;
}

// ============================================================================
// Wave Displacement Function (combines multiple sine waves)
// ============================================================================
vec3 applyWaveDisplacement(vec3 position, float timeSeconds) {
    vec2 uv = position.xz() / 40.0;  // Normalized UV coordinates (-2 to +2 mapped to -1 to +1 roughly)

    // Add scroll vector for continuous flow
    uv += u_scrollVector * timeSeconds;

    // First wave: longer, slower waves
    float displacement1 = sin(uv.x * u_waveFrequency + u_time * u_waveSpeed) *
                          sin(uv.y * u_waveFrequency + u_time * u_waveSpeed);

    // Second wave: medium frequency
    float displacement2 = sin((uv.x + 2.0) * u_waveFrequency * 1.5 + u_time * u_waveSpeed * 1.3) *
                          sin((uv.y + 2.0) * u_waveFrequency * 1.5 + u_time * u_waveSpeed * 1.3);

    // Third wave: shorter, faster waves
    float displacement3 = sin(uv.x * u_waveFrequency * 2.5 + u_time * u_waveSpeed * 1.8) *
                          sin(uv.y * u_waveFrequency * 2.5 + u_time * u_waveSpeed * 1.8);

    // Combine with fade for smooth blending
    float totalDisplacement = displacement1 + displacement2 * 0.5 + displacement3 * 0.25;

    // Apply amplitude scaling
    position.z() += totalDisplacement * u_waveAmplitude;

    return position;
}

// ============================================================================
// Calculate Specular Highlights on Wave Peaks
// ============================================================================
vec3 calculateSpecularHighlights(vec3 position) {
    vec3 normal = normalize(cross(
        dFdx(position),
        dFdy(position)
    ));

    // Sunlight direction (assumed to be from upper right)
    vec3 lightDir = normalize(vec3(0.8, 1.0, -0.6));

    // Reflect vector
    vec3 reflectDir = reflect(-lightDir, normal);

    // View direction (assuming camera is looking down slightly)
    vec3 viewDir = normalize(vec3(0.0, -0.5, -1.0));

    // N dot R (specular intensity)
    float specularIntensity = max(dot(reflectDir, viewDir), 0.0);

    return specularIntensity * vec3(0.8, 0.9, 1.0);
}

// ============================================================================
// Calculate Fresnel Effect for Water Transparency
// ============================================================================
float calculateFresnel(vec3 viewDir, vec3 normal) {
    float ndotv = dot(normalize(viewDir), normal);
    return pow(1.0 - ndotv, 3.0);
}

void main() {
    // Apply wave displacement to vertex position
    vec3 displacedPosition = applyWaveDisplacement(_position, u_time);

    // Base color calculation
    vec3 baseColor = u_waterColorBase;

    // Add specular highlights on peaks
    float specular = calculateSpecularHighlights(displacedPosition).x;

    // Mix in fresnel effect for transparent water look
    float fresnelIntensity = calculateFresnel(
        normalize(vec3(0.0, -0.5, -1.0)),  // View direction
        vec3(0.0, 1.0, 0.0)                 // Base normal
    );

    // Create gradient: darker in valleys, lighter on peaks
    float waveNormal = sin(_position.z() * 2.0);

    // Combine colors with transparency effects
    vec3 waterSurfaceColor = mix(
        baseColor * 0.3,              // Darker (water depth color)
        baseColor * 0.8,              // Lighter surface
        fresnelIntensity
    );

    // Add specular highlights
    vec3 finalColor = waterSurfaceColor + specular;

    // Apply wave displacement in alpha for semi-transparency
    float alpha = 1.0 - smoothstep(-0.1, 0.1, _position.z());

    fragcolor = vec4(finalColor, alpha);
}
