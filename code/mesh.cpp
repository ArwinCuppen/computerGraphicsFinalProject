/*I want to create a Mesh file where i can reuse shapes
it hjolds VBOs, the vertex count and world position with RGB.*/

#include "mesh.h"

//make class like before
Mesh::Mesh()
    : posVBO(0),
      normVBO(0),
      colorVBO(0),
      vertexCount(0),
      position(0.0f, 0.0f, 0.0f),
      color(1.0f, 1.0f, 1.0f),
      isUnlit(false)
{}

// upload VBO to openGL buffer 
void Mesh::upload(const std::vector<Vector3>& positions, const std::vector<Vector3>& normals, const std::vector<Vector3>& colors)
{
    vertexCount = static_cast<GLsizei>(positions.size());

    if (vertexCount == 0) {
        return;
    }
    if (posVBO == 0) glGenBuffers(1, &posVBO);
    glBindBuffer(GL_ARRAY_BUFFER, posVBO);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * 3 * sizeof(float), &positions[0], GL_STATIC_DRAW);

    if (normVBO == 0) glGenBuffers(1, &normVBO);
    glBindBuffer(GL_ARRAY_BUFFER, normVBO);
    glBufferData(GL_ARRAY_BUFFER, normals.size() * 3 * sizeof(float), &normals[0], GL_STATIC_DRAW);

    if (colorVBO == 0) glGenBuffers(1, &colorVBO);
    glBindBuffer(GL_ARRAY_BUFFER, colorVBO);
    glBufferData(GL_ARRAY_BUFFER, colors.size() * 3 * sizeof(float), &colors[0], GL_STATIC_DRAW);
}

//drawing the stuff
void Mesh::draw(GLuint shaderProgram) const
{
    if (vertexCount == 0)
        return;

    glUniform3f(glGetUniformLocation(shaderProgram, "model_offset"), position.x(), position.y(), position.z());
    glUniform3f(glGetUniformLocation(shaderProgram, "object_color"), color.x(), color.y(), color.z());
    glUniform1i(glGetUniformLocation(shaderProgram, "is_unlit"), isUnlit ? 1 : 0);
    glUniform1i(glGetUniformLocation(shaderProgram, "use_vertex_color"), 1);

    GLint posLoc  = glGetAttribLocation(shaderProgram, "in_position");
    GLint normLoc = glGetAttribLocation(shaderProgram, "in_normal");
    GLint colLoc  = glGetAttribLocation(shaderProgram, "in_color");

    if (posLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, posVBO);
        glEnableVertexAttribArray(posLoc);
        glVertexAttribPointer(posLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    if (normLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, normVBO);
        glEnableVertexAttribArray(normLoc);
        glVertexAttribPointer(normLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    if (colLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, colorVBO);
        glEnableVertexAttribArray(colLoc);
        glVertexAttribPointer(colLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    glDrawArrays(GL_TRIANGLES, 0, vertexCount);

    if (posLoc >= 0)  glDisableVertexAttribArray(posLoc);
    if (normLoc >= 0) glDisableVertexAttribArray(normLoc);
    if (colLoc >= 0)  glDisableVertexAttribArray(colLoc);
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
    std::vector<Vector3> cols(36, Vector3(1.0f, 1.0f, 1.0f));
    for (int i = 0; i < 36; ++i)
    {
        verts[i] = p[idx[i]];
        norms[i] = faceNormals[i / 6];
    }

    Mesh mesh;
    mesh.setColor(color);
    mesh.upload(verts, norms, cols);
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

    std::vector<Vector3> cols(verts.size(), Vector3(1.0f, 1.0f, 1.0f));
    Mesh mesh;
    mesh.setColor(color);
    mesh.upload(verts, norms, cols);
    return mesh;
}

Mesh Mesh::createSphere(float radius, int stacks, int slices, const Vector3& color)
{
    std::vector<Vector3> verts;
    std::vector<Vector3> norms;
    verts.reserve(stacks * slices * 6);
    norms.reserve(stacks * slices * 6);

    for (int i = 0; i < stacks; ++i)
    {
        float phi0 = static_cast<float>(M_PI) * (static_cast<float>(i) / stacks - 0.5f);
        float phi1 = static_cast<float>(M_PI) * (static_cast<float>(i + 1) / stacks - 0.5f);

        for (int j = 0; j < slices; ++j)
        {
            float theta0 = 2.0f * static_cast<float>(M_PI) * static_cast<float>(j) / slices;
            float theta1 = 2.0f * static_cast<float>(M_PI) * static_cast<float>(j + 1) / slices;

            Vector3 n00(cos(phi0) * cos(theta0), cos(phi0) * sin(theta0), sin(phi0));
            Vector3 n10(cos(phi1) * cos(theta0), cos(phi1) * sin(theta0), sin(phi1));
            Vector3 n11(cos(phi1) * cos(theta1), cos(phi1) * sin(theta1), sin(phi1));
            Vector3 n01(cos(phi0) * cos(theta1), cos(phi0) * sin(theta1), sin(phi0));

            verts.push_back(n00 * radius); norms.push_back(n00);
            verts.push_back(n10 * radius); norms.push_back(n10);
            verts.push_back(n11 * radius); norms.push_back(n11);

            verts.push_back(n11 * radius); norms.push_back(n11);
            verts.push_back(n01 * radius); norms.push_back(n01);
            verts.push_back(n00 * radius); norms.push_back(n00);
        }
    }

    std::vector<Vector3> cols(verts.size(), Vector3(1.0f, 1.0f, 1.0f));
    Mesh mesh;
    mesh.setColor(color);
    mesh.upload(verts, norms, cols);
    return mesh;
}

void Mesh::appendTree(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    std::vector<Vector3>& colors,
    const Vector3& rootPos,
    float scale,
    float seed)
{
    const int segments = 10; // Low-poly smooth look; keeps 120+ trees under 15k vertices
    float step = 2.0f * static_cast<float>(M_PI) / static_cast<float>(segments);

    // --- 1. PAINTING PALETTE (Customize these colors to paint your trees!) ---
    float tint = 0.85f + 0.30f * sin(seed * 13.7f);
    Vector3 barkBottom(0.24f, 0.15f, 0.08f);
    Vector3 barkTop(0.36f, 0.24f, 0.14f);

    Vector3 leafDeep(0.08f * tint, 0.28f * tint, 0.07f);  // Shaded inner/bottom needles
    Vector3 leafTip(0.18f * tint, 0.46f * tint, 0.12f);   // Sunlit outer/top needles

    // --- 2. TAPERED TRUNK ---
    float trunkH = 6.5f * scale;
    float rBot = 0.65f * scale;
    float rTop = 0.35f * scale;

    for (int i = 0; i < segments; ++i)
    {
        float a0 = i * step;
        float a1 = (i + 1) * step;

        Vector3 n0(cos(a0), sin(a0), 0.05f);
        Vector3 n1(cos(a1), sin(a1), 0.05f);

        Vector3 b0 = rootPos + Vector3(rBot * cos(a0), rBot * sin(a0), -0.5f);
        Vector3 b1 = rootPos + Vector3(rBot * cos(a1), rBot * sin(a1), -0.5f);
        Vector3 t0 = rootPos + Vector3(rTop * cos(a0), rTop * sin(a0), trunkH);
        Vector3 t1 = rootPos + Vector3(rTop * cos(a1), rTop * sin(a1), trunkH);

        positions.push_back(b0); normals.push_back(n0); colors.push_back(barkBottom);
        positions.push_back(b1); normals.push_back(n1); colors.push_back(barkBottom);
        positions.push_back(t1); normals.push_back(n1); colors.push_back(barkTop);

        positions.push_back(t1); normals.push_back(n1); colors.push_back(barkTop);
        positions.push_back(t0); normals.push_back(n0); colors.push_back(barkTop);
        positions.push_back(b0); normals.push_back(n0); colors.push_back(barkBottom);
    }

    // --- 3. LAYERED CONIFER CANOPY (3 overlapping tiers) ---
    int tiers = 3;
    for (int tier = 0; tier < tiers; ++tier)
    {
        float tierFrac = static_cast<float>(tier) / static_cast<float>(tiers);
        float zBase = rootPos.z() + (4.5f + tier * 3.4f) * scale;
        float coneH = (5.8f - tier * 0.7f) * scale;
        float coneR = (4.2f - tier * 0.85f) * scale;

        Vector3 apex(rootPos.x(), rootPos.y(), zBase + coneH);
        Vector3 apexColor = leafTip * (1.0f + 0.15f * tierFrac);

        for (int i = 0; i < segments; ++i)
        {
            float a0 = i * step + tier * 0.3f;
            float a1 = (i + 1) * step + tier * 0.3f;

            Vector3 p0(rootPos.x() + coneR * cos(a0), rootPos.y() + coneR * sin(a0), zBase);
            Vector3 p1(rootPos.x() + coneR * cos(a1), rootPos.y() + coneR * sin(a1), zBase);

            // Outward & upward cone normal for realistic sunlight falloff
            Vector3 n0 = Vector3(cos(a0) * coneH, sin(a0) * coneH, coneR).normalize();
            Vector3 n1 = Vector3(cos(a1) * coneH, sin(a1) * coneH, coneR).normalize();
            Vector3 nApex = Vector3(cos((a0 + a1) * 0.5f), sin((a0 + a1) * 0.5f), 0.8f).normalize();

            positions.push_back(p0);   normals.push_back(n0);    colors.push_back(leafDeep);
            positions.push_back(p1);   normals.push_back(n1);    colors.push_back(leafDeep);
            positions.push_back(apex); normals.push_back(nApex); colors.push_back(apexColor);
        }
    }
}