/*I want to create a Mesh file where i can reuse shapes
it hjolds VBOs, the vertex count and world position with RGB.*/

#include "mesh.h"

//make class like before
Mesh::Mesh()
    : posVBO(0),
      normVBO(0),
      vertexCount(0),
      position(0.0f, 0.0f, 0.0f),
      color(1.0f, 1.0f, 1.0f),
      isUnlit(false)
{}

// upload VBO to openGL buffer 
void Mesh::upload(const std::vector<Vector3>& positions, const std::vector<Vector3>& normals)
{
    vertexCount = static_cast<GLsizei>(positions.size());

    glGenBuffers(1, &posVBO);
    glBindBuffer(GL_ARRAY_BUFFER, posVBO);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * 3 * sizeof(float), &positions[0], GL_STATIC_DRAW);

    glGenBuffers(1, &normVBO);
    glBindBuffer(GL_ARRAY_BUFFER, normVBO);
    glBufferData(GL_ARRAY_BUFFER, normals.size() * 3 * sizeof(float), &normals[0], GL_STATIC_DRAW);
}

//drawing the stuff
void Mesh::draw(GLuint shaderProgram) const
{
    if (vertexCount == 0)
        return;

    glUniform3f(glGetUniformLocation(shaderProgram, "model_offset"), position.x(), position.y(), position.z());
    glUniform3f(glGetUniformLocation(shaderProgram, "object_color"), color.x(), color.y(), color.z());
    glUniform1i(glGetUniformLocation(shaderProgram, "is_unlit"), isUnlit ? 1 : 0);

    glBindBuffer(GL_ARRAY_BUFFER, posVBO);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);

    glBindBuffer(GL_ARRAY_BUFFER, normVBO);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, 0);

    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
}


// box testing in sunlight
Mesh Mesh::createBox(float widthX, float depthY, float heightZ, const Vector3& color)
{
    float hx = widthX * 0.5f;
    float hy = depthY * 0.5f;
    float hz = heightZ;

    Vector3 p[8] = {
        Vector3(-hx, -hy, 0.0f), Vector3( hx, -hy, 0.0f),
        Vector3( hx,  hy, 0.0f), Vector3(-hx,  hy, 0.0f),
        Vector3(-hx, -hy,   hz), Vector3( hx, -hy,   hz),
        Vector3( hx,  hy,   hz), Vector3(-hx,  hy,   hz)
    };

    // 6 faces * 2 triangles * 3 vertices = 36 vertices (12 triangles total)
    int idx[36] = {
        0, 3, 2,  2, 1, 0, // Bottom (-Z)
        4, 5, 6,  6, 7, 4, // Top    (+Z)
        0, 1, 5,  5, 4, 0, // Front  (-Y)
        2, 3, 7,  7, 6, 2, // Back   (+Y)
        3, 0, 4,  4, 7, 3, // Left   (-X)
        1, 2, 6,  6, 5, 1  // Right  (+X)
    };

    Vector3 faceNormals[6] = {
        Vector3( 0.0f,  0.0f, -1.0f),
        Vector3( 0.0f,  0.0f,  1.0f),
        Vector3( 0.0f, -1.0f,  0.0f),
        Vector3( 0.0f,  1.0f,  0.0f),
        Vector3(-1.0f,  0.0f,  0.0f),
        Vector3( 1.0f,  0.0f,  0.0f)
    };

    std::vector<Vector3> verts(36);
    std::vector<Vector3> norms(36);
    for (int i = 0; i < 36; ++i)
    {
        verts[i] = p[idx[i]];
        norms[i] = faceNormals[i / 6];
    }

    Mesh mesh;
    mesh.setColor(color);
    mesh.upload(verts, norms);
    return mesh;
}

//cylinders we will use for trees

Mesh Mesh::createCylinder(float radius, float height, int segments, const Vector3& color)
{
    std::vector<Vector3> verts;
    std::vector<Vector3> norms;
    verts.reserve(segments * 12);
    norms.reserve(segments * 12);

    float step = 2.0f * static_cast<float>(M_PI) / static_cast<float>(segments);

    for (int i = 0; i < segments; ++i)
    {
        float a0 = i * step;
        float a1 = (i + 1) * step;

        float x0 = radius * cos(a0), y0 = radius * sin(a0);
        float x1 = radius * cos(a1), y1 = radius * sin(a1);

        Vector3 n0(cos(a0), sin(a0), 0.0f);
        Vector3 n1(cos(a1), sin(a1), 0.0f);

        Vector3 b0(x0, y0, 0.0f),   b1(x1, y1, 0.0f);
        Vector3 t0(x0, y0, height), t1(x1, y1, height);

        // Side quad (2 triangles)
        verts.push_back(b0); norms.push_back(n0);
        verts.push_back(b1); norms.push_back(n1);
        verts.push_back(t1); norms.push_back(n1);

        verts.push_back(t1); norms.push_back(n1);
        verts.push_back(t0); norms.push_back(n0);
        verts.push_back(b0); norms.push_back(n0);

        // Top cap (1 triangle)
        Vector3 topCenter(0.0f, 0.0f, height);
        Vector3 topNorm(0.0f, 0.0f, 1.0f);
        verts.push_back(topCenter); norms.push_back(topNorm);
        verts.push_back(t0);        norms.push_back(topNorm);
        verts.push_back(t1);        norms.push_back(topNorm);

        // Bottom cap (1 triangle)
        Vector3 botCenter(0.0f, 0.0f, 0.0f);
        Vector3 botNorm(0.0f, 0.0f, -1.0f);
        verts.push_back(botCenter); norms.push_back(botNorm);
        verts.push_back(b1);        norms.push_back(botNorm);
        verts.push_back(b0);        norms.push_back(botNorm);
    }

    Mesh mesh;
    mesh.setColor(color);
    mesh.upload(verts, norms);
    return mesh;
}