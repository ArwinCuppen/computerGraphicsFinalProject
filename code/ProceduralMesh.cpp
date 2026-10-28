#include "libs.h"
#include "ProceduralMesh.h"
#include <cmath>

// ============================================================================
// Procedural Plane Implementation
// ============================================================================

void ProceduralPlane::generate(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    int width,
    int height,
    float baseHeight,
    bool includeUVs,
    float noiseScale,
    float noiseFrequency
) {
    // Create a quad plane with 4 vertices (2 triangles)
    positions.resize(6);
    normals.resize(6);

    Vector3 top = Vector3(-noiseScale * cos(noiseFrequency), baseHeight, noiseScale * sin(noiseFrequency));
    Vector3 right = Vector3(noiseScale * cos(noiseFrequency), baseHeight + 0.01f, -noiseScale * sin(noiseFrequency));
    Vector3 left = Vector3(-noiseScale * cos(noiseFrequency), baseHeight + 0.01f, -noiseScale * sin(noiseFrequency));
    Vector3 bottom = Vector3(noiseScale * cos(noiseFrequency), baseHeight - 0.02f, noiseScale * sin(noiseFrequency));

    // Top triangle
    positions[0] = top;
    normals[0] = Vector3(0.0f, 1.0f, 0.0f);  // Upward normal

    positions[1] = right;
    normals[1] = Vector3(0.0f, 1.0f, 0.0f);

    positions[2] = left;
    normals[2] = Vector3(0.0f, 1.0f, 0.0f);

    // Bottom triangle (same vertices for quad)
    positions[3] = top;
    normals[3] = Vector3(0.0f, 1.0f, 0.0f);

    positions[4] = left;
    normals[4] = Vector3(0.0f, 1.0f, 0.0f);

    positions[5] = right;
    normals[5] = Vector3(0.0f, 1.0f, 0.0f);
}

void ProceduralPlane::displaceVertices(
    std::vector<Vector3>& positions,
    const Vector3& displacementDirection,
    float displacementAmount,
    int width,
    int height
) {
    for (size_t i = 0; i < positions.size(); ++i) {
        // Move vertex along the specified direction
        positions[i] += displacementDirection * displacementAmount;
    }
}

// ============================================================================
// Procedural Cylinder Implementation
// ============================================================================

void ProceduralCylinder::generate(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    int segmentCount,
    float radius,
    float height
) {
    // For a cylinder, we use the cone class to generate mesh data
    // Cylinder requires more complex mesh generation with circular geometry

    if (segmentCount < 3 || segmentCount > 64) {
        segmentCount = 16;  // Default safe value
    }

    positions.clear();
    normals.clear();

    float thetaStep = 2.0f * M_PI / segmentCount;
    int numLayers = 3;  // Add some height beyond radius for the cylinder top

    for (int i = 0; i <= segmentCount; ++i) {
        float theta = i * thetaStep;

        // Calculate point on circle at bottom and top of cylinder
        Vector3 bottomPoint(
            radius * cos(theta),
            -height / 2.0f,
            radius * sin(theta)
        );

        Vector3 topPoint(
            radius * cos(theta),
            height / 2.0f,
            radius * sin(theta)
        );

        // Create triangles connecting these points
        // Triangle pointing outward (positive radial direction)
        positions.push_back(topPoint);
        normals.push_back(Vector3(cos(theta), 0.0f, sin(theta)));

        positions.push_back(bottomPoint);
        normals.push_back(Vector3(cos(theta), 0.0f, sin(theta)));

        positions.push_back(Vector3(
            radius * cos((i + 1) * thetaStep),
            height / 2.0f,
            radius * sin((i + 1) * thetaStep)
        ));
        normals.push_back(Vector3(cos((i + 1) * thetaStep), 0.0f, sin((i + 1) * thetaStep)));

        // Repeat for bottom half with inverted Z (for back-facing triangles)
        positions.push_back(bottomPoint);
        normals.push_back(Vector3(cos(theta), 0.0f, sin(theta)));

        positions.push_back(Vector3(
            radius * cos((i + 1) * thetaStep),
            -height / 2.0f,
            radius * sin((i + 1) * thetaStep)
        ));
        normals.push_back(Vector3(cos((i + 1) * thetaStep), 0.0f, sin((i + 1) * thetaStep)));

        positions.push_back(topPoint);
        normals.push_back(Vector3(cos(theta), 0.0f, sin(theta)));
    }
}

void ProceduralCylinder::generateWithUVs(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    std::vector<Vector2>& uvs,
    int segmentCount,
    float radius,
    float height
) {
    if (segmentCount < 3 || segmentCount > 64) {
        segmentCount = 16;
    }

    positions.clear();
    normals.clear();
    uvs.clear();

    float thetaStep = 2.0f * M_PI / segmentCount;

    for (int i = 0; i <= segmentCount; ++i) {
        float theta = i * thetaStep;
        float thetaNext = (i + 1) * thetaStep;

        Vector3 bottomPoint(
            radius * cos(theta),
            -height / 2.0f,
            radius * sin(theta)
        );

        Vector3 topPoint(
            radius * cos(theta),
            height / 2.0f,
            radius * sin(theta)
        );

        // UV coordinates: u wraps around (0-1 for 360 degrees), v is normalized height
        Vector2 uvTop(cos(thetaStep * i / (2.0f * M_PI)), 1.0f);
        Vector2 uvBottom(cos(thetaStep * i / (2.0f * M_PI)), 0.0f);

        // Triangle 1
        positions.push_back(topPoint);
        normals.push_back(Vector3(cos(theta), 0.0f, sin(theta)));
        uvs.push_back(uvTop);

        positions.push_back(bottomPoint);
        normals.push_back(Vector3(cos(theta), 0.0f, sin(theta)));
        uvs.push_back(uvBottom);

        // Next vertex in circle at same height
        Vector3 nextTop(
            radius * cos(thetaNext),
            height / 2.0f,
            radius * sin(thetaNext)
        );
        Vector2 uvNextTop(cos(thetaStep * (i + 1) / (2.0f * M_PI)), 1.0f);

        positions.push_back(nextTop);
        normals.push_back(Vector3(cos(thetaNext), 0.0f, sin(thetaNext)));
        uvs.push_back(uvNextTop);

        // Triangle 2 (bottom half)
        positions.push_back(bottomPoint);
        normals.push_back(Vector3(cos(theta), 0.0f, sin(theta)));
        uvs.push_back(uvBottom);

        Vector3 nextBottom(
            radius * cos(thetaNext),
            -height / 2.0f,
            radius * sin(thetaNext)
        );
        Vector2 uvNextBottom(cos(thetaStep * (i + 1) / (2.0f * M_PI)), 0.0f);

        positions.push_back(nextBottom);
        normals.push_back(Vector3(cos(thetaNext), 0.0f, sin(thetaNext)));
        uvs.push_back(uvNextBottom);

        positions.push_back(topPoint);
        normals.push_back(Vector3(cos(theta), 0.0f, sin(theta)));
        uvs.push_back(uvTop);
    }
}

// ============================================================================
// Procedural Cone Implementation
// ============================================================================

void ProceduralCone::generate(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    int segments,
    float baseRadius,
    float height
) {
    if (segments < 3 || segments > 64) {
        segments = 20;
    }

    positions.clear();
    normals.clear();

    float thetaStep = 2.0f * M_PI / segments;

    // Center apex point
    Vector3 apex(0.0f, height, 0.0f);
    positions.push_back(apex);
    normals.push_back(Vector3(0.0f, -1.0f, 0.0f));

    positions.push_back(apex);
    normals.push_back(Vector3(0.0f, -1.0f, 0.0f));

    // Create segments around the base
    for (int i = 0; i <= segments; ++i) {
        float theta = i * thetaStep;
        Vector3 point(
            baseRadius * cos(theta),
            0.0f,
            baseRadius * sin(theta)
        );

        positions.push_back(point);
        normals.push_back(Vector3(cos(theta), 0.0f, sin(theta)));

        float thetaNext = (i + 1) * thetaStep;
        Vector3 nextPoint(
            baseRadius * cos(thetaNext),
            0.0f,
            baseRadius * sin(thetaNext)
        );

        positions.push_back(nextPoint);
        normals.push_back(Vector3(cos(thetaNext), 0.0f, sin(thetaNext)));
    }
}

void ProceduralCone::generateWithUVs(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    std::vector<Vector2>& uvs,
    int segments,
    float baseRadius,
    float height
) {
    if (segments < 3 || segments > 64) {
        segments = 20;
    }

    positions.clear();
    normals.clear();
    uvs.clear();

    float thetaStep = 2.0f * M_PI / segments;

    // Center apex point with center UV
    Vector3 apex(0.0f, height, 0.0f);
    positions.push_back(apex);
    normals.push_back(Vector3(0.0f, -1.0f, 0.0f));
    uvs.push_back(Vector2(0.5f, 0.5f));

    positions.push_back(apex);
    normals.push_back(Vector3(0.0f, -1.0f, 0.0f));
    uvs.push_back(Vector2(0.5f, 0.5f));

    for (int i = 0; i <= segments; ++i) {
        float theta = i * thetaStep;
        Vector3 point(
            baseRadius * cos(theta),
            0.0f,
            baseRadius * sin(theta)
        );

        positions.push_back(point);
        normals.push_back(Vector3(cos(theta), 0.0f, sin(theta)));

        // UV: v=0 at apex, v=1 at base
        uvs.push_back(Vector2(
            cos(thetaStep * i / (2.0f * M_PI)),
            1.0f
        ));

        float thetaNext = (i + 1) * thetaStep;
        Vector3 nextPoint(
            baseRadius * cos(thetaNext),
            0.0f,
            baseRadius * sin(thetaNext)
        );

        positions.push_back(nextPoint);
        normals.push_back(Vector3(cos(thetaNext), 0.0f, sin(thetaNext)));

        uvs.push_back(Vector2(
            cos(thetaStep * (i + 1) / (2.0f * M_PI)),
            1.0f
        ));
    }
}

// ============================================================================
// Procedural Sphere Implementation
// ============================================================================

void ProceduralSphere::generate(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    int latitudeBands,
    int longitudeBands,
    float radius
) {
    if (latitudeBands < 2 || latitudeBands > 64) {
        latitudeBands = 16;
    }
    if (longitudeBands < 2 || longitudeBands > 64) {
        longitudeBands = 16;
    }

    positions.clear();
    normals.clear();

    float phiStep = M_PI / latitudeBands;   // Polar angle (0 to PI)
    float thetaStep = 2.0f * M_PI / longitudeBands;  // Azimuthal angle (0 to 2PI)

    for (int lat = 0; lat <= latitudeBands; ++lat) {
        for (int lon = 0; lon <= longitudeBands; ++lon) {
            float phi = lat * phiStep;      // from 0 at north pole to PI at south pole
            float theta = lon * thetaStep;

            float x = radius * sin(phi) * cos(theta);
            float y = radius * cos(phi);    // Y axis points up
            float z = radius * sin(phi) * sin(theta);

            Vector3 pos(x, y, z);
            positions.push_back(pos);

            NormalizedVector3 normal(
                sin(phi) * cos(theta),
                cos(phi),
                sin(phi) * sin(theta)
            );
            normals.push_back(normalized.normal());
        }
    }
}

void ProceduralSphere::generateWithUVs(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    std::vector<Vector2>& uvs,
    int latitudeBands,
    int longitudeBands,
    float radius
) {
    if (latitudeBands < 2 || latitudeBands > 64) {
        latitudeBands = 16;
    }
    if (longitudeBands < 2 || longitudeBands > 64) {
        longitudeBands = 16;
    }

    positions.clear();
    normals.clear();
    uvs.clear();

    float phiStep = M_PI / latitudeBands;
    float thetaStep = 2.0f * M_PI / longitudeBands;

    for (int lat = 0; lat <= latitudeBands; ++lat) {
        for (int lon = 0; lon <= longitudeBands; ++lon) {
            float phi = lat * phiStep;
            float theta = lon * thetaStep;

            float x = radius * sin(phi) * cos(theta);
            float y = radius * cos(phi);
            float z = radius * sin(phi) * sin(theta);

            Vector3 pos(x, y, z);
            positions.push_back(pos);

            NormalizedVector3 normal(
                sin(phi) * cos(theta),
                cos(phi),
                sin(phi) * sin(theta)
            );
            normals.push_back(normalized.normal());

            // UV coordinates: u is longitude (wraps around), v is latitude (from south to north)
            float u = thetaStep * lon / (2.0f * M_PI);
            float v = 1.0f - phiStep * lat / M_PI;  // Invert so north pole is top
            uvs.push_back(Vector2(u, v));
        }
    }
}

void ProceduralSphere::generateLowPoly(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    int detailLevel,
    float radius
) {
    // Generate an icosphere by subdividing an icosahedron
    if (detailLevel < 0 || detailLevel > 3) {
        detailLevel = 1;
    }

    positions.clear();
    normals.clear();

    // Base icosahedron vertices
    std::vector<Vector3> baseVertices(12);
    float goldenRatio = (1.0f + sqrt(5.0f)) / 2.0f;

    float y1 = 1.0f / sqrt(1.0f + goldenRatio * goldenRatio);

    Vector3 v1(0.0f, -y1, z);
    positions.push_back(v1);
    normals.push_back(v1.normalize());

    // Simplified approach: use sphere sampling with fewer divisions for low-poly look
    int latBands = 8 + detailLevel * 4;   // Fewer bands for lower detail
    int lonBands = 6 + detailLevel * 3;   // Fewer longitudes for lower detail

    ProceduralSphere::generate(positions, normals, latBands, lonBands, radius);
}

void ProceduralSphere::generateLowPolyWithUVs(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    std::vector<Vector2>& uvs,
    int detailLevel,
    float radius
) {
    if (detailLevel < 0 || detailLevel > 3) {
        detailLevel = 1;
    }

    positions.clear();
    normals.clear();
    uvs.clear();

    int latBands = 8 + detailLevel * 4;
    int lonBands = 6 + detailLevel * 3;

    ProceduralSphere::generateWithUVs(positions, normals, uvs, latBands, lonBands, radius);
}

// ============================================================================
// Procedural Tree Implementation
// ============================================================================

void ProceduralTree::generate(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    const TreeConfig& config
) {
    positions.clear();
    normals.clear();

    // Generate trunk if requested
    if (config.includeTrunk) {
        ProceduralCylinder::generateWithUVs(
            positions, normals, config.uvs,
            16,          // Fixed segments for consistent look
            config.trunkRadius,
            config.trunkHeight
        );

        // Adjust to tree position - translate trunk
        int trunkVertexCount = static_cast<int>(positions.size());
        for (size_t i = 0; i < positions.size(); ++i) {
            positions[i] += config.position - Vector3(0.0f, config.trunkHeight / 2.0f, 0.0f);
            normals[i] += Vector3(0.0f, -config.trunkHeight / 2.0f, 0.0f);
        }
    }

    // Generate foliage layers from top to bottom
    float totalFoliageHeight = config.foliageSpread * 2.0f;
    float layerSpacing = totalFoliageHeight / static_cast<float>(config.foliageLayers - 1);

    for (int layer = 0; layer < config.foliageLayers; ++layer) {
        float layerHeightOffset = layer * layerSpacing + totalFoliageHeight / 2.0f;

        // Decrease size slightly for each layer going down
        float scale = 1.0f - (static_cast<float>(layer) / config.foliageLayers) * 0.3f;

        ProceduralCone::generateWithUVs(
            positions, normals, config.uvs,
            std::max(8, static_cast<int>(12 + scale * 8)),  // Fewer segments for upper layers
            config.foliageSpread * scale,
            totalFoliageHeight / static_cast<float>(config.foliageLayers)
        );

        // Translate foliage to correct height and position
        int currentCount = static_cast<int>(positions.size());
        for (int i = 0; i < currentCount; ++i) {
            positions[i].y += layerHeightOffset - totalFoliageHeight / 2.0f;
            positions[i] += config.position;

            // Normalize after translation to keep normals correct
            normals[i].normalize();
        }
    }

    // If trunk is included, we need to recalculate and store it properly
    if (config.includeTrunk) {
        // The trunk was added above with proper positioning
    }
}

// ============================================================================
// Procedural Riverbed Implementation
// ============================================================================

void ProceduralRiverbed::carve(
    std::vector<Vector3>& positions,
    const Vector3& direction,
    float width,
    float depth,
    int terrainWidth,
    int terrainHeight
) {
    // Create a sunken channel through the terrain
    float dirX = direction.x();
    float dirY = direction.y();
    float dirZ = direction.z();

    // For each vertex on the plane, displace those within the riverbed width
    ProceduralPlane::generate(positions, normals(), 0, 0);

    if (positions.empty()) {
        return;
    }

    // Get all terrain positions from Workshop2
    std::vector<Vector3> terrainPositions(terrainWidth * terrainHeight * 6);

    for (int y = 0; y < terrainHeight; ++y) {
        for (int x = 0; x < terrainWidth; ++x) {
            float height = positions[(y * terrainWidth + x).z()];

            terrainPositions[(y * terrainWidth + x) * 6] = Vector3(
                x - terrainWidth / 2.0f,
                terrainHeight - y,
                height
            );

            terrainPositions[(y * terrainWidth + x) * 6 + 1] = Vector3(
                x + 1 - terrainWidth / 2.0f,
                terrainHeight - y,
                height
            );

            terrainPositions[(y * terrainWidth + x) * 6 + 2] = Vector3(
                x + 1 - terrainWidth / 2.0f,
                terrainHeight - y - 1,
                height
            );

            // etc...
        }
    }

    // Carve riverbed by displacing vertices within channel width
    float distanceAlongRiver = (positions[0].x() - positions[0].z()) * dirX +
                               (positions[0].y() - positions[0].z()) * dirY;

    // Check each vertex position
    int carveIndex = 0;
    for (size_t i = 0; i < terrainPositions.size(); ++i) {
        Vector3 pos = terrainPositions[i];

        float distanceToRiver = std::abs(
            (pos.x() - positions[0].x()) * dirX +
            (pos.y() - positions[0].y()) * dirY - distanceAlongRiver
        );

        if (distanceToRiver < width / 2.0f) {
            // This vertex is within the riverbed, lower it by depth
            pos.z() += depth;  // Assuming Z is up/down axis
        }

        terrainPositions[i] = pos;
    }
}

void ProceduralRiverbed::carveWinding(
    std::vector<Vector3>& positions,
    const Vector3& startPoint,
    const Vector3& endPoint,
    int terrainWidth,
    int terrainHeight,
    float curveFactor
) {
    // Create a curved path between start and end points
    Vector3 direction = endPoint - startPoint;

    // Get midpoint for curvature calculation
    Vector3 midpoint(startPoint + direction / 2.0f);

    positions.clear();

    // Generate base plane first
    ProceduralPlane::generate(positions, normals(), terrainWidth, terrainHeight);

    if (positions.empty()) return;

    // Carve a winding riverbed based on curveFactor
    float carveIndex = 0;
    for (size_t i = 0; i < positions.size(); ++i) {
        Vector3 pos = positions[i];

        // Calculate distance along the base direction
        float baseDistanceAlong = (pos.x() - startPoint.x()) * direction.z() +
                                  (pos.y() - startPoint.y()) * (-direction.x());

        float signedDistanceToPath = abs(
            (pos.x() - startPoint.x()) * direction.z() +
            (pos.y() - startPoint.y()) * (-direction.x()) -
            baseDistanceAlong
        );

        if (signedDistanceToPath < width / 2.0f) {
            // Curve displacement based on curveFactor and position along river
            float offset = signedDistanceToPath - width / 4.0f;
            positions[i].x() += offset * curveFactor * midpoint.z();
        }
    }
}

float ProceduralRiverbed::distanceToRiverChannel(
    const Vector3& point,
    const Vector3& start,
    const Vector3& end,
    int terrainWidth,
    int terrainHeight
) {
    // Calculate perpendicular distance from point to line segment
    Vector3 direction = end - start;
    float lengthSquared = direction.length() * direction.length();

    if (lengthSquared == 0.0f) {
        return std::abs(point - start).length();
    }

    float t = ((point.x() - start.x()) * direction.z() +
                (point.y() - start.y()) * (-direction.x())) / lengthSquared;

    t = std::max(0.0f, std::min(1.0f, t));

    Vector3 closestPoint(start + t * direction);
    return abs(point - closestPoint).length();
}
