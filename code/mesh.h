#ifndef MESH_H
#define MESH_H

#include "libs.h"
#include "geometry.h"
#include <vector>

/* struct voor blaadjes op de boom */
struct LeafNode
{
    Vector3 position;
    Vector3 normal;
    Vector3 color;
    float size;
};

/* mesh class voor herbruikbare shapes met vbos */
class Mesh
{
public:
    Mesh();

    void upload(const std::vector<Vector3>& positions, const std::vector<Vector3>& normals, const std::vector<Vector3>& colors);
    void draw(GLuint shaderProgram) const;

    void setPosition(const Vector3& pos) { position = pos; }
    void setColor(const Vector3& col) { color = col; }
    void setUnlit(bool unlit) { isUnlit = unlit; }

    // procedural shape builders
    static Mesh createBox(float widthX, float depthY, float heightZ, const Vector3& color);
    static Mesh createCylinder(float radius, float height, int segments, const Vector3& color);
    static Mesh createSphere(float radius, int stacks, int slices, const Vector3& color);

    // tree drawings
    static void appendTree(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        std::vector<Vector3>& colors,
        std::vector<LeafNode>& leafNodes,
        const Vector3& rootPos,
        float scale,
        unsigned int seed
    );


private:
    GLuint posVBO;
    GLuint normVBO;
    GLuint colorVBO;
    GLsizei vertexCount;
    Vector3 position;
    Vector3 color;
    bool isUnlit;

    static void appendBranch(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        std::vector<Vector3>& colors,
        std::vector<LeafNode>& leafNodes,
        const Vector3& startPos,
        const Vector3& dir,
        float length,
        float radius,
        int depth,
        int maxDepth,
        unsigned int& rngState
    );
};

#endif /* einde mesh header */