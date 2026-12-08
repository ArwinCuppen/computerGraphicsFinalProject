#ifndef MESH_H
#define MESH_H

#include "libs.h"
#include "geometry.h"
#include <vector>

class Mesh
{
public:
    Mesh();

    void upload(const std::vector<Vector3>& positions, const std::vector<Vector3>& normals, const std::vector<Vector3>& colors);
    void draw(GLuint shaderProgram) const;

    void setPosition(const Vector3& pos) { position = pos; }
    void setColor(const Vector3& col) { color = col; }
    void setUnlit(bool unlit) { isUnlit = unlit; }

    //procedural shape builders
    static Mesh createBox(float widthX, float depthY, float heightZ, const Vector3& color);
    static Mesh createCylinder(float radius, float height, int segments, const Vector3& color);
    static Mesh createSphere(float radius, int stacks, int slices, const Vector3& color);

   // tree drawinbgs
    static void appendTree(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        std::vector<Vector3>& colors,
        const Vector3& rootPos,
        float scale,
        float seed
    );


private:
    GLuint posVBO;
    GLuint normVBO;
    GLuint colorVBO;
    GLsizei vertexCount;
    Vector3 position;
    Vector3 color;
    bool isUnlit;
};

#endif // MESH_H