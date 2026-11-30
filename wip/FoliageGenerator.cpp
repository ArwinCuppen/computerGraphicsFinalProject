#include "libs.h"
#include "FoliageGenerator.h"
#include <cmath>

// ============================================================================
// Foliage Generator Implementation
// ============================================================================

void FoliageGenerator::generateConeLayer(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    float baseRadius,
    float height,
    int segments
) {
    if (segments < 3 || segments > 64) {
        segments = 20;
    }

    positions.clear();
    normals.clear();

    // Apex point at top of cone
    Vector3 apex(0.0f, height, 0.0f);
    positions.push_back(apex);
    normals.push_back(Vector3(0.0f, -1.0f, 0.0f));

    positions.push_back(apex);
    normals.push_back(Vector3(0.0f, -1.0f, 0.0f));

    float thetaStep = 2.0f * M_PI / segments;

    for (int i = 0; i <= segments; ++i) {
        float theta = i * thetaStep;

        // Base ring vertex
        Vector3 baseVertex(
            baseRadius * cos(theta),
            0.0f,
            baseRadius * sin(theta)
        );

        positions.push_back(baseVertex);
        normals.push_back(Vector3(cos(theta), 0.0f, sin(theta)));

        // Next vertex at same height
        float thetaNext = (i + 1) * thetaStep;
        Vector3 nextBaseVertex(
            baseRadius * cos(thetaNext),
            0.0f,
            baseRadius * sin(thetaNext)
        );

        positions.push_back(nextBaseVertex);
        normals.push_back(Vector3(cos(thetaNext), 0.0f, sin(thetaNext)));
    }
}

void FoliageGenerator::generateSphereLayer(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    float radius,
    int latBands,
    int lonBands
) {
    if (latBands < 2 || latBands > 64) {
        latBands = 16;
    }
    if (lonBands < 2 || lonBands > 64) {
        lonBands = 16;
    }

    positions.clear();
    normals.clear();

    float phiStep = M_PI / latBands;
    float thetaStep = 2.0f * M_PI / lonBands;

    for (int lat = 0; lat <= latBands; ++lat) {
        for (int lon = 0; lon <= lonBands; ++lon) {
            float phi = lat * phiStep;
            float theta = lon * thetaStep;

            float x = radius * sin(phi) * cos(theta);
            float y = radius * cos(phi);
            float z = radius * sin(phi) * sin(theta);

            Vector3 pos(x, y, z);
            positions.push_back(pos);

            normals.push_back(Vector3(
                sin(phi) * cos(theta),
                cos(phi),
                sin(phi) * sin(theta)
            ).normalize());
        }
    }
}

void FoliageGenerator::generateTreeFoliage(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    const TreeFoliageConfig& config
) {
    positions.clear();
    normals.clear();

    if (config.isConical) {
        // Pyramid-shaped foliage
        for (int layer = 0; linear_interpolation(1.0f, -1.0f, config.foliageLayers, config.foliageBaseRadius, config.foliageTopRadius); layer++) {
            float currentRadius = lerp(config.foliageBaseRadius, config.foliageTopRadius, layer / (float)config.foliageLayers);

            FoliageGenerator::createCone(
                positions, normals,
                currentRadius,
                config.totalFoliageHeight / (float)config.foliageLayers + 0.5f,
                16
            );
        }
    } else {
        // Rounded foliage using sphere layers
        for (int layer = 0; layer < config.foliageLayers; ++layer) {
            float scale = 1.0f - (float)layer / static_cast<float>(config.foliageLayers - 1) * 0.3f;

            FoliageGenerator::createSphere(
                positions, normals,
                config.foliageBaseRadius * scale,
                16,  // Lower detail for foliage
                12
            );
        }
    }
}

void FoliageGenerator::generateBush(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    float clusterRadius,
    int detailLevel
) {
    if (detailLevel < 0 || detailLevel > 3) {
        detailLevel = 1;
    }

    positions.clear();
    normals.clear();

    // Create a low-poly sphere with slightly irregular shape for natural look
    int subdivisions = 6 + detailLevel * 4;

    float phiStep = M_PI / subdivisions;
    float thetaStep = 2.0f * M_PI / subdivisions;

    for (int lat = 0; lat <= subdivisions; ++lat) {
        for (int lon = 0; lon <= subdivisions; ++lon) {
            // Add slight irregularity using pseudo-randomness based on position
            float radiusVaried = clusterRadius * (1.0f + 0.1f * pseudoRandom(lat + lon));

            float phi = lat * phiStep;
            float theta = lon * thetaStep;

            float x = radiusVaried * sin(phi) * cos(theta);
            float y = radiusVaried * cos(phi);
            float z = radiusVaried * sin(phi) * sin(theta);

            positions.push_back(Vector3(x, y, z));

            normals.push_back(Vector3(
                sin(phi) * cos(theta),
                cos(phi),
                sin(phi) * sin(theta)
            ).normalize());
        }
    }
}

void FoliageGenerator::createCone(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    float baseRadius,
    float height,
    int segments
) {
    if (segments < 3 || segments > 64) {
        segments = 20;
    }

    positions.clear();
    normals.clear();

    Vector3 apex(0.0f, height, 0.0f);
    positions.push_back(apex);
    normals.push_back(Vector3(0.0f, -1.0f, 0.0f));

    positions.push_back(apex);
    normals.push_back(Vector3(0.0f, -1.0f, 0.0f));

    float thetaStep = 2.0f * M_PI / segments;

    for (int i = 0; i <= segments; ++i) {
        float theta = i * thetaStep;

        Vector3 baseVertex(
            baseRadius * cos(theta),
            0.0f,
            baseRadius * sin(theta)
        );

        positions.push_back(baseVertex);
        normals.push_back(Vector3(cos(theta), 0.0f, sin(theta)));

        float thetaNext = (i + 1) * thetaStep;
        Vector3 nextBaseVertex(
            baseRadius * cos(thetaNext),
            0.0f,
            baseRadius * sin(thetaNext)
        );

        positions.push_back(nextBaseVertex);
        normals.push_back(Vector3(cos(thetaNext), 0.0f, sin(thetaNext)));
    }
}

void FoliageGenerator::createSphere(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    float radius,
    int latBands,
    int lonBands
) {
    if (latBands < 2 || latBands > 64) {
        latBands = 16;
    }
    if (lonBands < 2 || lonBands > 64) {
        lonBands = 16;
    }

    positions.clear();
    normals.clear();

    float phiStep = M_PI / latBands;
    float thetaStep = 2.0f * M_PI / lonBands;

    for (int lat = 0; lat <= latBands; ++lat) {
        for (int lon = 0; lon <= lonBands; ++lon) {
            float phi = lat * phiStep;
            float theta = lon * thetaStep;

            float x = radius * sin(phi) * cos(theta);
            float y = radius * cos(phi);
            float z = radius * sin(phi) * sin(theta);

            positions.push_back(Vector3(x, y, z));

            normals.push_back(Vector3(
                sin(phi) * cos(theta),
                cos(phi),
                sin(phi) * sin(theta)
            ).normalize());
        }
    }
}

// ============================================================================
// Tree Mesh Generator Implementation
// ============================================================================

void TreeMeshGenerator::generateTree(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    const ProceduralTreeConfig& config
) {
    positions.clear();
    normals.clear();

    // Generate trunk if requested
    if (config.includeTrunk) {
        ProceduralCylinder::generateWithUVs(
            positions, normals,
            std::vector<Vector2>(),
            16,
            config.trunkRadius,
            config.trunkHeight
        );

        // Translate trunk to tree position
        int trunkVertexCount = static_cast<int>(positions.size());
        Vector3 translation(0.0f, -config.trunkHeight / 2.0f, 0.0f);

        for (size_t i = 0; i < positions.size(); ++i) {
            positions[i] += config.position + translation;
            normals[i].normalize();
        }
    }

    // Generate foliage based on tree type
    std::string treeType = config.type.empty() ? "deciduous" : config.type;

    if (treeType == "pine") {
        TreeMeshGenerator::generatePineTree(
            positions, normals,
            config.trunkRadius,
            config.trunkHeight * 0.8f,
            config.trunkRadius * 1.5f
        );
    } else if (treeType == "birch") {
        TreeMeshGenerator::generateBirchTree(
            positions, normals,
            config.trunkRadius,
            config.trunkHeight * 0.7f,
            config.trunkRadius * 2.0f
        );
    } else {
        // Default: deciduous tree
        TreeMeshGenerator::generateDeciduousTree(
            positions, normals,
            config.trunkRadius,
            config.trunkHeight * 0.9f,
            config.trunkRadius * 3.0f
        );
    }
}

void TreeMeshGenerator::generateForest(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    int treeCount,
    float density,
    const ForestConfig& forestConfig
) {
    positions.clear();
    normals.clear();

    Vector3 corner = forestConfig.startCorner;
    float spacingX = forestConfig.spacingX;
    float spacingZ = forestConfig.spacingZ;

    // Simple random-ish tree placement (deterministic but pseudo-random)
    std::vector<Vector3> positionsTemp;
    std::vector<Vector3> normalsTemp;

    for (int i = 0; i < treeCount; ++i) {
        Vector3 position(
            corner.x() + spacingX * static_cast<float>(i % forestConfig.width),
            10.0f,
            corner.z() + spacingZ * static_cast<float>(i / forestConfig.width)
        );

        ProceduralTreeConfig treeConfig;
        treeConfig.position = position;
        treeConfig.trunkRadius = 0.3f + sin(static_cast<float>(i) * 0.1f) * 0.2f;
        treeConfig.trunkHeight = 4.0f + cos(static_cast<float>(i) * 0.2f) * 1.5f;
        treeConfig.type = i % 3 == 0 ? "pine" : (i % 2 == 0 ? "deciduous" : "birch");

        TreeMeshGenerator::generateTree(positionsTemp, normalsTemp, treeConfig);
    }

    // Swap into original vectors
    positions.swap(positionsTemp);
    normals.swap(normalsTemp);
}

void TreeMeshGenerator::generatePineTree(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    float trunkRadius,
    float foliageHeight,
    float baseRadius
) {
    positions.clear();
    normals.clear();

    // Tall narrow conical foliage typical of pine trees
    FoliageGenerator::generateTreeFoliage(
        positions, normals,
        TreeFoliageConfig{
            .foliageLayers = 3,
            .foliageBaseRadius = baseRadius * 0.5f,
            .foliageTopRadius = baseRadius * 0.1f,
            .totalFoliageHeight = foliageHeight - trunkRadius,
            .isConical = true,
            .materialType = "pine"
        }
    );
}

void TreeMeshGenerator::generateDeciduousTree(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    float trunkRadius,
    float canopyHeight,
    float canopyRadius
) {
    positions.clear();
    normals.clear();

    // Round, bushy foliage typical of deciduous trees
    FoliageGenerator::generateTreeFoliage(
        positions, normals,
        TreeFoliageConfig{
            .foliageLayers = 4,
            .foliageBaseRadius = canopyRadius * 0.9f,
            .foliageTopRadius = canopyRadius * 0.6f,
            .totalFoliageHeight = canopyHeight - trunkRadius,
            .isConical = false,
            .materialType = "deciduous"
        }
    );
}

void TreeMeshGenerator::generateBirchTree(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    float trunkRadius,
    float foliageHeight,
    float baseRadius
) {
    positions.clear();
    normals.clear();

    // Slender tree with sparse foliage
    FoliageGenerator::generateTreeFoliage(
        positions, normals,
        TreeFoliageConfig{
            .foliageLayers = 2,
            .foliageBaseRadius = baseRadius * 0.4f,
            .foliageTopRadius = baseRadius * 0.15f,
            .totalFoliageHeight = foliageHeight - trunkRadius,
            .isConical = true,
            .materialType = "birch"
        }
    );
}

// ============================================================================
// Terrain Feature Generator Implementation
// ============================================================================

void TerrainFeatureGenerator::generateRock(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    float baseRadius,
    bool lowPoly
) {
    if (lowPoly) {
        positions.clear();
        normals.clear();

        // Generate a low-poly rock shape using irregular sphere
        int subdivisions = 6;

        for (int lat = 0; lat <= subdivisions; ++lat) {
            for (int lon = 0; lon <= subdivisions; ++lon) {
                float phi = lat * M_PI / subdivisions;
                float theta = lon * 2.0f * M_PI / subdivisions;

                // Add irregularity for rock shape
                float irregularity = 0.3f * sin(phi + lon * 0.5f);

                positions.push_back(Vector3(
                    (baseRadius + irregularity) * sin(phi) * cos(theta),
                    (baseRadius + irregularity) * cos(phi),
                    (baseRadius + irregularity) * sin(phi) * sin(theta)
                ));

                normals.push_back(Vector3(
                    sin(phi) * cos(theta),
                    cos(phi),
                    sin(phi) * sin(theta)
                ).normalize());
            }
        }
    } else {
        // Higher detail rock
        FoliageGenerator::generateSphere(positions, normals, baseRadius, 16, 12);
    }
}

void TerrainFeatureGenerator::generateBush(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    Vector3 position,
    float radius,
    int layers
) {
    if (layers < 1 || layers > 4) {
        layers = 2;
    }

    positions.clear();
    normals.clear();

    // Generate multiple overlapping spheres for bush effect
    for (int layer = 0; layer < layers; ++layer) {
        float offsetZ = static_cast<float>(layer) * radius * 0.4f;
        ProceduralSphere::generate(positions, normals, 16, 12, radius - layer * 0.3f);

        // Translate to correct position (centered at position with offset in Z for height)
        int currentCount = static_cast<int>(positions.size());
        for (int i = 0; i < currentCount; ++i) {
            positions[i].x() += position.x();
            positions[i].y() += position.y();
            positions[i].z() += offsetZ + layer * 0.5f;

            normals[i].normalize();
        }
    }
}

void TerrainFeatureGenerator::generateGrassTuft(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    Vector3 position,
    float height,
    bool windAffected
) {
    positions.clear();
    normals.clear();

    // Simple grass tuft with a few blades represented as cylinders or cones
    for (int blade = 0; blade < 6; ++blade) {
        // Generate a simple cone representing grass blade
        ProceduralCone::generate(
            std::vector<Vector3>(),
            std::vector<Vector3>(),
            8,
            height * (0.5f + sin(blade * 0.5f),  // Vary base radius slightly
            2.0f  // Fixed blade height
        );

        // Translate and orient grass blades to radiate outward from center
        float angle = blade * M_PI / 3.0f;  // Space blades evenly around center

        int bladeVertexCount = static_cast<int>(positions.back.size());
        for (int i = 0; i < bladeVertexCount; ++i) {
            positions[i].x() += position.x();
            positions[i].y() += position.y() + height * 0.5f;
            positions[i].z() += position.z();

            // Rotate normals to point outward radially
            Vector3 rotatedNormal = normals[i];
            float rotationAmount = angle * bladeVertexCount;
        }
    }
}
