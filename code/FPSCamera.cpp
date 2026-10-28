#include "libs.h"
#include "FPSCamera.h"

// ============================================================================
// FPS Camera Implementation
// ============================================================================

FPSCamera::FPSCamera(
    int windowWidth,
    int windowHeight,
    float initialFOV,
    float groundLevelY
) {
    m_groundLevelY = groundLevelY;
    m_horizontalAngle = -M_PI_4;  // Start looking down at the ground (like the existing code)
    m_verticalAngle = 0.0f;       // Look level initially
    m_verticalClampRadians = M_PI_8 / 2;  // +/- 45 degrees vertical clamp
    m_mouseSensitivity = 3.0f;    // Initial sensitivity
    m_moveSpeedMS = 15.0f;        // Movement speed in meters per second

    // Initialize position and view target near the heightmap center
    m_position = Vector3(-100.0f, groundLevelY, -100.0f);
    m_viewTarget = Vector3(0.0f, 50.0f, 0.0f);

    // Reset walking state flags
    m_walkingLeft = false;
    m_walkingRight = false;
    m_walkingForward = false;
    m_walkingBackward = false;
}

bool FPSCamera::initialize() {
    updateViewMatrixInternal();
    return true;
}

void FPSCamera::handleInput(
    const bool* keyDown,
    double deltaTimeSeconds
) {
    // Reset walking states for this frame (only process when released)
    m_walkingLeft = false;
    m_walkingRight = false;
    m_walkingForward = false;
    m_walkingBackward = false;

    // Process key presses once per frame (when transitioning from released to pressed)
    if (keyDown[SDLK_h] && !m_walkingLeft) {
        m_walkingLeft = true;  // Walk left/counter-clockwise around world center
    }
    if (keyDown[SDLK_l] && !m_walkingRight) {
        m_walkingRight = true; // Walk right/clockwise around world center
    }
    if (keyDown[SDLK_k] && !m_walkingForward) {
        m_walkingForward = true;  // Move forward (towards camera's facing direction)
    }
    if (keyDown[SDLK_j] && !m_walkingBackward) {
        m_walkingBackward = true; // Move backward
    }

    // --- Movement along horizontal axes (left/right of world, not screen) ---
    Vector3 forwardVector(
        cos(m_horizontalAngle),  // X component: left is negative x
        sin(m_horizontalAngle),  // Y component: right is positive x
        0.0f                     // No vertical component for strafing
    );

    float moveDistance = m_moveSpeedMS * static_cast<float>(deltaTimeSeconds);

    if (m_walkingLeft) {
        m_position.x() -= forwardVector.x() * moveDistance;
        m_position.y() -= forwardVector.y() * moveDistance;  // Lock to ground
    }
    if (m_walkingRight) {
        m_position.x() += forwardVector.x() * moveDistance;
        m_position.y() += forwardVector.y() * moveDistance;
    }

    // --- Movement along vertical axes (forward/backward relative to facing direction) ---
    Vector3 upVector(
        cos(m_horizontalAngle) * cos(m_verticalAngle),
        cos(m_verticalAngle) * sin(m_horizontalAngle),
        sin(m_verticalAngle)      // Forward is negative Z in OpenGL convention
    );

    if (m_walkingForward) {
        m_position.x() -= upVector.x() * moveDistance;
        m_position.y() -= upVector.y() * moveDistance + 0.0f;  // Lock to ground!
        m_position.z() += upVector.z() * moveDistance;          // Move towards camera view
    }
    if (m_walkingBackward) {
        m_position.x() += upVector.x() * moveDistance;
        m_position.y() += upVector.y() * moveDistance + 0.0f;
        m_position.z() -= upVector.z() * moveDistance;
    }

    // --- Ground Level Collision (Y-axis locking) ---
    // The camera/character is locked to groundLevelY regardless of movement direction
    m_position.y() = m_groundLevelY;

    // --- Update view target to face the current position ---
    m_viewTarget = Vector3(
        m_position.x() + cos(m_horizontalAngle),
        m_position.y() + sin(m_horizontalAngle),
        m_position.z() + 10.0f      // Look slightly ahead at Z=+10
    );

    updateViewMatrixInternal();
}

void FPSCamera::updateViewMatrixInternal() {
    // Build the view matrix using the lookAt function from geometry.h
    m_modelviewMatrix = Matrix4::lookAtMatrix(
        m_position,                    // Camera position (eye)
        m_viewTarget,                  // Center of view (lookat)
        Vector3(0.0f, 1.0f, 1.0f)     // Up vector for reference frame
    );
}

void FPSCamera::render() {
    // This function is called during the render phase
    // In OpenGL context, this would bind VAOs, set uniforms, etc.
    // Currently we just ensure matrices are up-to-date (done in update loop)
}

void FPSCamera::setPosition(float x, float y, float z) {
    m_position.x() = x;
    m_position.y() = y;
    m_position.z() = z;

    // Recalculate view matrix with new position
    Vector3 forward(
        cos(m_horizontalAngle),
        sin(m_horizontalAngle),
        0.0f
    );

    m_viewTarget = Vector3(
        m_position.x() + forward.x(),
        m_position.y() + forward.y(),
        m_position.z() + 10.0f
    );

    updateViewMatrixInternal();
}

void FPSCamera::setVerticalClamp(float radians) {
    m_verticalClampRadians = std::abs(radians);
}

void FPSCamera::setMoveSpeed(float metersPerSecond) {
    m_moveSpeedMS = metersPerSecond;
}

void FPSCamera::setMouseSensitivity(float value) {
    m_mouseSensitivity = value;
}

void FPSCamera::setGroundLevel(float y) {
    m_groundLevelY = y;
    m_position.y() = y;  // Snap current position to new ground level
}

// ============================================================================
// FPS Mouse Look Implementation
// ============================================================================

bool FPSMouseLook::init(
    float maxVerticalAngleRadians,
    int windowWidth,
    int windowHeight
) {
    if (maxVerticalAngleRadians < 0.0f) {
        maxVerticalAngleRadians = M_PI_8 / 2;  // Default to +/- 45 degrees
    }

    m_verticalMaxRadians = std::abs(maxVerticalAngleRadians);
    m_sensitivityDegreesPerPixel = 3.0f;  // Typical FPS sensitivity
    m_yawAngle = -M_PI_4;                 // Initial yaw: looking down at world
    m_pitchAngle = 0.0f;                  // Initial pitch: level

    if (windowWidth > 0 && windowHeight > 0) {
        m_initialized = true;  // Cursor tracking enabled for windowed mode
    }

    return m_initialized;
}

void FPSMouseLook::handleMouseMovement(double dxInPixels, double dyInPixels) {
    // Convert mouse movement to angle changes using sensitivity
    float yawDeltaDegrees = m_sensitivityDegreesPerPixel * static_cast<float>(dxInPixels);
    float pitchDeltaDegrees = -m_sensitivityDegreesPerPixel * static_cast<float>(dyInPixels);  // Negative because Y is inverted in window systems

    // Apply yaw (horizontal rotation - left/right)
    m_yawAngle += yawDeltaDegrees / 180.0f * M_PI;
    m_yawAngle = std::clamp(m_yawAngle, -M_PI, M_PI);  // Constrain yaw to full circle

    // Apply pitch (vertical rotation - up/down), but clamp it
    float newPitch = m_pitchAngle + pitchDeltaDegrees / 180.0f * M_PI;
    m_pitchAngle = std::clamp(newPitch, -m_verticalMaxRadians, m_verticalMaxRadians);
}

float FPSMouseLook::applySensitivity(float dxInPixels) {
    float angleChange = m_sensitivityDegreesPerPixel * static_cast<float>(dxInPixels);
    return angleChange;
}

float FPSMouseLook::getHorizontalAngleRadians() {
    return m_yawAngle;
}

float FPSMouseLook::getVerticalAngleRadians() {
    return m_pitchAngle;
}

void FPSMouseLook::setSensitivity(float degreesPerPixel) {
    m_sensitivityDegreesPerPixel = std::max(0.1f, degreesPerPixel);
}
