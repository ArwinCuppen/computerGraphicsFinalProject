#ifndef FOLIAGEGENERATOR_H
#define FOLIAGEGENERATOR_H

#include "geometry.h"
#include <vector>
#include <cmath>

// ============================================================================
// Foliage Generator - Creates layered foliage meshes for trees/bushes
// Uses a combination of cone layers (pyramidal) and sphere layers (round)
// ============================================================================

class FoliageGenerator {
public:
    // Generate a single foliage layer as a cone with optional UVs
    static void generateConeLayer(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        float baseRadius,
        float height,
        int segments = 16
    );

    // Generate a single foliage layer as a sphere with optional UVs
    static void generateSphereLayer(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        float radius,
        int latBands = 8,
        int lonBands = 8
    );

    // Generate a complete tree foliage with multiple layers
    static void generateTreeFoliage(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        const TreeFoliageConfig& config
    );

    // Generate a bush/round foliage cluster using multiple overlapping spheres
    static void generateBush(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        float clusterRadius,
        int detailLevel = 1
    );

private:
    struct TreeFoliageConfig {
        // Foliage structure
        int foliageLayers;      // Number of layers (pyramid height)
        float foliageBaseRadius;   // Radius at bottom layer
        float foliageTopRadius;     // Radius at top layer (smaller = tapering)
        float totalFoliageHeight;    // Height from first to last layer

        // Appearance options
        bool isConical;         // True for pyramid shape, false for round
        std::string materialType;  // "pine", "deciduous", "bush"

        // Optional UV generation
        bool includeUVs = false;
    };

    // Helper: Generate cone mesh with specified dimensions
    static void createCone(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        float baseRadius,
        float height,
        int segments
    );

    // Helper: Generate sphere mesh
    static void createSphere(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        float radius,
        int latBands,
        int lonBands
    );
};

// ============================================================================
// Tree Mesh Generator - Complete trees including trunks and foliage
// Supports various tree types: pine, oak, birch, etc.
// ============================================================================

class TreeMeshGenerator {
public:
    // Generate a complete procedural tree mesh
    static void generateTree(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        const ProceduralTreeConfig& config
    );

    // Generate multiple trees in a forest arrangement
    static void generateForest(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        int treeCount,
        float density = 5.0f,  // Trees per hectare (approximate)
        const ForestConfig& forestConfig = ProceduralTreeConfig()
    );

private:
    struct ProceduralTreeConfig {
        Vector3 position;       // Tree center position
        float trunkRadius;      // Trunk thickness (0.2-0.5m typical)
        float trunkHeight;      // Height before foliage starts
        std::string type;       // "pine", "deciduous", "birch"
        bool includeTrunk = true;
    };

    struct ForestConfig {
        Vector3 startCorner;    // Forest corner position
        int width;              // Number of trees in X direction
        int height;             // Number of trees in Z direction
        float spacingX = 5.0f;  // Distance between trees in X (meters)
        float spacingZ = 4.0f;  // Distance between trees in Z (meters)
    };

    // Generate a pine tree with layered cones
    static void generatePineTree(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        float trunkRadius,
        float foliageHeight,
        float baseRadius
    );

    // Generate a deciduous tree with rounded canopy
    static void generateDeciduousTree(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        float trunkRadius,
        float canopyHeight,
        float canopyRadius
    );

    // Generate a birch-like slender tree
    static void generateBirchTree(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        float trunkRadius,
        float foliageHeight,
        float baseRadius
    );
};

// ============================================================================
// Terrain Feature Generator - Creates smaller terrain decorations
// ============================================================================

class TerrainFeatureGenerator {
public:
    // Generate a simple rock/stone mesh
    static void generateRock(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        float baseRadius = 1.0f,
        bool lowPoly = true
    );

    // Generate a small bush/cluster of foliage on terrain
    static void generateBush(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        Vector3 position,
        float radius = 1.5f,
        int layers = 2
    );

    // Generate a grass tuft with simple height variation
    static void generateGrassTuft(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        Vector3 position,
        float height,
        bool windAffected = false
    );

private:
    // Helper: Create a sphere with vertices displaced for rock shape
    static void createRoughSphere(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        float radius,
        int subdivisions
    );
};

#endif // FOLIAGEGENERATOR_H
