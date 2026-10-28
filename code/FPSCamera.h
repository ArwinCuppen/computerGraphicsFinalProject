#ifndef FPSCAMERA_H
#define FPSCAMERA_H

#include "geometry.h"
#include <vector>

// ============================================================================
// FPS Camera System
//
// Implements first-person camera with:
// - WASD movement locked to ground level (Y-axis collision)
// - Mouse look with pitch/yaw clamping
// - Configurable sensitivity and movement speed
// ============================================================================

class FPSCamera {
public:
    // Constructor initializes camera state
    FPSCamera(
        int windowWidth = 800,
        int windowHeight = 600,
        float initialFOV = M_PI_4,
        float groundLevelY = 0.0f
    );

    // Initialize internal state and matrices
    bool initialize();

    // Handle camera input (called each frame)
    void handleInput(
        const bool* keyDown,
        double deltaTimeSeconds
    );

    // Update view matrix based on current position/rotation
    Matrix4 updateViewMatrix() const;

    // Render function placeholder for OpenGL integration
    void render();

    // Get current camera position for use in shaders or lighting
    Vector3 getPosition() const { return m_position; }

    // Set a specific camera position (manual override)
    void setPosition(float x, float y, float z);

    // Get current view target point
    Vector3 getViewTarget() const { return m_viewTarget; }

    // ========================================================================
    // Configuration Options (accessible for runtime adjustment)
    // ========================================================================

    // Set vertical look/clamp angle (in radians)
    void setVerticalClamp(float radians);  // e.g., M_PI_8 / 2 for +/- 45 degrees

    // Set camera movement speed
    void setMoveSpeed(float metersPerSecond);

    // Set camera mouse sensitivity
    void setMouseSensitivity(float);

    // Set ground level (Y-axis collision reference)
    void setGroundLevel(float y);

    // Get current configuration values
    float getVerticalClampRadians() const { return m_verticalClampRadians; }
    float getMoveSpeedMS() const { return m_moveSpeedMS; }
    float getMouseSensitivity() const { return m_mouseSensitivity; }
    float getGroundLevelY() const { return m_groundLevelY; }

private:
    // ========================================================================
    // Internal State
    // ========================================================================

    Vector3 m_position;     // Camera world position (x, y = ground level, z)
    Matrix4 m_modelviewMatrix;  // Current view matrix for OpenGL

    Vector3 m_viewTarget;   // Point camera looks at initially
    float m_horizontalAngle;      // Yaw angle (left/right)
    float m_verticalAngle;        // Pitch angle (up/down, clamped)

    float m_verticalClampRadians;      // Max vertical rotation (radians)
    float m_mouseSensitivity;   // Degrees per pixel moved (for mouse look)

    // ========================================================================
    // Movement Configuration
    // ========================================================================

    float m_moveSpeedMS;        // Meters per second at full speed
    bool m_walkingLeft;         // h key pressed?
    bool m_walkingRight;        // l key pressed?
    bool m_walkingForward;      // k key pressed?
    bool m_walkingBackward;     // j key pressed?

    float m_groundLevelY;       // Y level where camera/character stands
    bool m_isOnGround = true;   // Collision detection state

    // ========================================================================
    // Internal Matrix Computation
    // ========================================================================

    void updateViewMatrixInternal();
};

// ============================================================================
// Mouse Look Handling Helper Class
//
// Manages mouse cursor constraints for FPS-style first-person look:
// - Clamped to horizontal and vertical limits
// - Supports both mouse capture (cursor locked) and windowed modes
// ============================================================================

class FPSMouseLook {
public:
    // Initialize with clamp angles in radians
    static bool init(
        float maxVerticalAngleRadians,  // e.g., M_PI_8 / 2 = +/- 45 degrees
        int windowWidth = 0,            // Required for center tracking
        int windowHeight = 0
    );

    // Process raw mouse movement events (called each frame after mouse move)
    static void handleMouseMovement(double dx, double dy);

    // Apply sensitivity to horizontal rotation and update internal yaw
    static float applySensitivity(float dxInPixels);

    // Get current camera yaw angle for use in rendering calculations
    static float getHorizontalAngleRadians();

    // Get current vertical angle (pitch) from mouse movement
    static float getVerticalAngleRadians();

    // Set sensitivity ratio (degrees per degree of mouse input)
    static void setSensitivity(float degreesPerPixel);

private:
    float m_yawAngle;            // Yaw angle (horizontal, left/right rotation)
    float m_pitchAngle;          // Pitch angle (vertical, up/down rotation)
    float m_verticalMaxRadians;  // Clamp value (positive value = max angle from horizontal)
    float m_sensitivityDegreesPerPixel;

    bool m_initialized = false;
};

#endif // FPSCAMERA_H
