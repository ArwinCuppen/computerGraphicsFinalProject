#ifndef PROCEDURALMESH_H
#define PROCEDURALMESH_H

#include "geometry.h"
#include <vector>

// ============================================================================
// Procedural Plane - Flat terrain with vertex manipulation capability
// ============================================================================
class ProceduralPlane {
public:
    static void generate(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        int width,
        int height,
        float baseHeight = 0.0f,
        bool includeUVs = false,
        float noiseScale = 100.0f,
        float noiseFrequency = 0.02f
    );

    // Displace terrain vertices along X/Y for creating features like riverbeds
    static void displaceVertices(
        std::vector<Vector3>& positions,
        const Vector3& displacementDirection,
        float displacementAmount,
        int width,
        int height
    );
};

// ============================================================================
// Procedural Cylinder - For tree trunks
// ============================================================================
class ProceduralCylinder {
public:
    // Generate a cylinder mesh with specified segments and height
    static void generate(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        int segmentCount = 16,
        float radius = 1.0f,
        float height = 4.0f
    );

    // Generate cylinder with texture UV coordinates
    static void generateWithUVs(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        std::vector<Vector2>& uvs,
        int segmentCount = 16,
        float radius = 1.0f,
        float height = 4.0f
    );
};

// ============================================================================
// Procedural Cone - For foliage/pyramids
// ============================================================================
class ProceduralCone {
public:
    static void generate(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        int segments = 20,
        float baseRadius = 3.0f,
        float height = 4.0f
    );

    // Generate cone with UV coordinates
    static void generateWithUVs(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        std::vector<Vector2>& uvs,
        int segments = 20,
        float baseRadius = 3.0f,
        float height = 4.0f
    );
};

// ============================================================================
// Procedural Sphere/Icosphere - For foliage layers/round bushes
// ============================================================================
class ProceduralSphere {
public:
    static void generate(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        int latitudeBands = 16,
        int longitudeBands = 16,
        float radius = 2.0f
    );

    // Generate sphere with UV coordinates
    static void generateWithUVs(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        std::vector<Vector2>& uvs,
        int latitudeBands = 16,
        int longitudeBands = 16,
        float radius = 2.0f
    );

    // Generate low-poly sphere (icosphere) for foliage
    static void generateLowPoly(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        int detailLevel = 1,  // Each subdivision adds detail
        float radius = 2.0f
    );

    // Generate sphere with UV coordinates and low-poly option
    static void generateLowPolyWithUVs(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        std::vector<Vector2>& uvs,
        int detailLevel = 1,
        float radius = 2.0f
    );
};

// ============================================================================
// Procedural Tree Generator - Combines cylinder (trunk) + cone/sphere (foliage)
// ============================================================================
class ProceduralTree {
public:
    // Generate a complete tree with trunk and foliage layers
    static void generate(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        float x,                 // Tree X position (world coordinates)
        float y,                 // Tree Y position (world height)
        float z,                 // Tree Z position (world coordinates)
        float trunkRadius = 0.3f,      // Trunk radius (0.2f - 0.5f typical)
        float trunkHeight = 4.0f,      // Trunk height before foliage starts (3.0f - 6.0f)
        int foliageLayers = 3,         // Number of foliage layers (1-3)
        float foliageSpread = 2.5f     // How much the foliage spreads out from center
    );

private:
    struct TreeConfig {
        float trunkRadius;      // Trunk radius (0.2f - 0.5f typical)
        float trunkHeight;      // Trunk height before foliage starts (3.0f - 6.0f)
        int foliageLayers;      // Number of foliage layers (1-3)
        float foliageSpread;    // How much the foliage spreads out from center
        bool includeTrunk;      // Whether to include trunk mesh
        Vector3 position;       // Tree world position
        bool hasUVs = false;    // Generate UV coordinates
        std::vector<Vector2> uvs;  // UV coordinates if needed
    };
};

// ============================================================================
// Procedural Riverbed - Sunken terrain channel with vertex displacement
// ============================================================================
class ProceduralRiverbed {
public:
    // Generate a riverbed carved into the terrain
    static void carve(
        std::vector<Vector3>& positions,
        const Vector3& direction,       // River direction (normalized)
        float width,                   // River width
        float depth,                   // Maximum depth
        int terrainWidth = 512,        // Terrain grid width (default)
        int terrainHeight = 512        // Terrain grid height (default)
    );

    // Generate a winding river path through the terrain
    static void carveWinding(
        std::vector<Vector3>& positions,
        const Vector3& startPoint,     // River start position
        const Vector3& endPoint,       // River end position
        float curveFactor = 0.5f      // How curved the river should be (0-1)
    );

private:
    static float distanceToRiverChannel(
        const Vector3& point,
        const Vector3& start,
        const Vector3& end,
        int terrainWidth = 512,
        int terrainHeight = 512
    );
};

#endif // PROCEDURALMESH_H
