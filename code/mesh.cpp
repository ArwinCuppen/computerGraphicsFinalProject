/* i want to create a mesh file where i can reuse shapes
it holds vbos the vertex count and world position with rgb */

#include "mesh.h"

namespace {
    // bereken kruisproduct voor normal vector
    Vector3 crossVec3(const Vector3& a, const Vector3& b) {
        return Vector3(
            a.y() * b.z() - a.z() * b.y(),
            a.z() * b.x() - a.x() * b.z(),
            a.x() * b.y() - a.y() * b.x()
        );
    }

    /* snelle random generator voor unieke boom takken */
    float nextRand01(unsigned int& state) {
        state = state * 1664525u + 1013904223u;
        return static_cast<float>((state >> 8) & 0x00FFFFFFu) / static_cast<float>(0x01000000u);
    }

    // draai vector rond as met hoek in radialen
    Vector3 rotateAroundAxis(const Vector3& v, const Vector3& k, float angle) {
        float c = cos(angle);
        float s = sin(angle);
        float dotKV = k.x() * v.x() + k.y() * v.y() + k.z() * v.z();
        Vector3 kCrossV = crossVec3(k, v);
        return v * c + kCrossV * s + k * (dotKV * (1.0f - c));
    }

    /* maak 3d blad cluster met twee gekruiste vlakken */
    void appendLeafVolumetricCluster(
        std::vector<Vector3>& positions,
        std::vector<Vector3>& normals,
        std::vector<Vector3>& colors,
        const Vector3& center,
        const Vector3& forwardDir,
        const Vector3& upHint,
        float length,
        float width,
        const Vector3& stemColor,
        const Vector3& tipColor)
    {
        Vector3 fwd = forwardDir.normalize();
        Vector3 side = crossVec3(fwd, upHint);
        if (side.x() * side.x() + side.y() * side.y() + side.z() * side.z() < 0.0001f)
            side = crossVec3(fwd, Vector3(1.0f, 0.0f, 0.0f));
        side = side.normalize();
        Vector3 up = crossVec3(side, fwd).normalize();

        Vector3 midColor = stemColor * 0.45f + tipColor * 0.55f;

        // loop over twee hoeken om gekruiste bladeren te bouwen
        const float angles[2] = { 0.45f, -0.45f };
        for (int p = 0; p < 2; ++p)
        {
            float c = cosf(angles[p]);
            float s = sinf(angles[p]);
            Vector3 pSide = (side * c + up * s).normalize();
            Vector3 pUp   = crossVec3(pSide, fwd).normalize();

            Vector3 pBase  = center - fwd * (length * 0.45f);
            Vector3 pTip   = center + fwd * (length * 0.55f);
            Vector3 pLeft  = center - pSide * (width * 0.55f) + pUp * (width * 0.16f);
            Vector3 pRight = center + pSide * (width * 0.55f) + pUp * (width * 0.16f);

            positions.push_back(pBase);  normals.push_back(pUp); colors.push_back(stemColor);
            positions.push_back(pRight); normals.push_back(pUp); colors.push_back(midColor);
            positions.push_back(pTip);   normals.push_back(pUp); colors.push_back(tipColor);

            positions.push_back(pBase);  normals.push_back(pUp); colors.push_back(stemColor);
            positions.push_back(pTip);   normals.push_back(pUp); colors.push_back(tipColor);
            positions.push_back(pLeft);  normals.push_back(pUp); colors.push_back(midColor);
        }
    }
}

// make class like before
Mesh::Mesh()
    : posVBO(0),
      normVBO(0),
      colorVBO(0),
      vertexCount(0),
      position(0.0f, 0.0f, 0.0f),
      color(1.0f, 1.0f, 1.0f),
      isUnlit(false)
{}

// upload vbo to opengl buffer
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

// drawing the stuff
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

    int idx[36] = {
        0, 3, 2,  2, 1, 0,
        4, 5, 6,  6, 7, 4,
        0, 1, 5,  5, 4, 0,
        2, 3, 7,  7, 6, 2,
        3, 0, 4,  4, 7, 3,
        1, 2, 6,  6, 5, 1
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
    /* vul alle 36 hoekpunten en normals van de box */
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

// cylinders we will use for trees
Mesh Mesh::createCylinder(float radius, float height, int segments, const Vector3& color)
{
    std::vector<Vector3> verts;
    std::vector<Vector3> norms;
    verts.reserve(segments * 12);
    norms.reserve(segments * 12);

    float step = 2.0f * static_cast<float>(M_PI) / static_cast<float>(segments);

    /* loop door alle segmenten voor zijkant en boven en onderkant */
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

        verts.push_back(b0); norms.push_back(n0);
        verts.push_back(b1); norms.push_back(n1);
        verts.push_back(t1); norms.push_back(n1);

        verts.push_back(t1); norms.push_back(n1);
        verts.push_back(t0); norms.push_back(n0);
        verts.push_back(b0); norms.push_back(n0);

        Vector3 topCenter(0.0f, 0.0f, height);
        Vector3 topNorm(0.0f, 0.0f, 1.0f);
        verts.push_back(topCenter); norms.push_back(topNorm);
        verts.push_back(t0);        norms.push_back(topNorm);
        verts.push_back(t1);        norms.push_back(topNorm);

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

/* bouw bol mesh voor de zon */
Mesh Mesh::createSphere(float radius, int stacks, int slices, const Vector3& color)
{
    std::vector<Vector3> verts;
    std::vector<Vector3> norms;
    verts.reserve(stacks * slices * 6);
    norms.reserve(stacks * slices * 6);

    // loop door stacks en slices om bol driehoeken te maken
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

/* start punt voor het bouwen van een boom */
void Mesh::appendTree(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    std::vector<Vector3>& colors,
    std::vector<LeafNode>& leafNodes,
    const Vector3& rootPos,
    float scale,
    unsigned int seed)
{
    unsigned int rngState = seed ^ 0x9E3779B9u;

    Vector3 baseStart = rootPos - Vector3(0.0f, 0.0f, 0.6f);
    Vector3 trunkDir(0.0f, 0.0f, 1.0f);
    float trunkLength = (15.5f + 4.5f * nextRand01(rngState)) * scale;
    float trunkRadius = 2.80f * scale;
    int maxDepth = 4; // branches per tree

    appendBranch(
        positions,
        normals,
        colors,
        leafNodes,
        baseStart,
        trunkDir,
        trunkLength,
        trunkRadius,
        0,
        maxDepth,
        rngState
    );
}

/* recursieve functie die takken en bladeren toevoegt */
void Mesh::appendBranch(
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
    unsigned int& rngState)
{
    Vector3 endPos = startPos + dir * length;
    float rStart = radius;
    float rEnd   = (depth == maxDepth) ? (radius * 0.45f) : (radius * 0.68f);

    Vector3 ref = (std::abs(dir.z()) < 0.9f) ? Vector3(0.0f, 0.0f, 1.0f) : Vector3(1.0f, 0.0f, 0.0f);
    Vector3 u = crossVec3(dir, ref).normalize();
    Vector3 v = crossVec3(dir, u).normalize();

    // minder segmenten op kleine takken voor betere fps
    int segments = (depth == 0) ? 6 : (depth < maxDepth ? 4 : 3);
    float step = 2.0f * static_cast<float>(M_PI) / static_cast<float>(segments);

    float depthT0 = static_cast<float>(depth) / static_cast<float>(maxDepth + 1);
    float depthT1 = static_cast<float>(depth + 1) / static_cast<float>(maxDepth + 1);

    Vector3 barkDark(0.22f, 0.14f, 0.08f);
    Vector3 barkLight(0.38f, 0.25f, 0.14f);
    Vector3 c0 = barkDark * (1.0f - depthT0) + barkLight * depthT0;
    Vector3 c1 = barkDark * (1.0f - depthT1) + barkLight * depthT1;

    /* bouw cilinder van de tak met taps toelopende straal */
    for (int i = 0; i < segments; ++i)
    {
        float a0 = i * step;
        float a1 = (i + 1) * step;

        Vector3 radial0 = u * cos(a0) + v * sin(a0);
        Vector3 radial1 = u * cos(a1) + v * sin(a1);

        Vector3 b0 = startPos + radial0 * rStart;
        Vector3 b1 = startPos + radial1 * rStart;
        Vector3 t0 = endPos   + radial0 * rEnd;
        Vector3 t1 = endPos   + radial1 * rEnd;

        positions.push_back(b0); normals.push_back(radial0); colors.push_back(c0);
        positions.push_back(b1); normals.push_back(radial1); colors.push_back(c0);
        positions.push_back(t1); normals.push_back(radial1); colors.push_back(c1);

        positions.push_back(t1); normals.push_back(radial1); colors.push_back(c1);
        positions.push_back(t0); normals.push_back(radial0); colors.push_back(c1);
        positions.push_back(b0); normals.push_back(radial0); colors.push_back(c0);
    }

    // plaats blad clusters op de buitenste takken
    if (depth >= maxDepth - 2)
    {
        int clusterCount = (depth == maxDepth) ? 18 : (depth == maxDepth - 1 ? 10 : 4);
        float spreadScale = (depth == maxDepth) ? 0.78f : (depth == maxDepth - 1 ? 0.62f : 0.46f);

        /* loop om meerdere blad clusters rond de tak te zetten */
        for (int l = 0; l < clusterCount; ++l)
        {
            float tAlong = (depth == maxDepth) ? (0.25f + 0.82f * nextRand01(rngState))
                                               : (0.45f + 0.60f * nextRand01(rngState));
            Vector3 anchor = startPos + dir * (length * tAlong);

            float azimuth = (2.0f * static_cast<float>(M_PI) * l) / clusterCount + nextRand01(rngState) * 1.1f;
            float pitch   = -0.55f + 1.20f * nextRand01(rngState);
            float maxSpread = length * spreadScale;
            float radialDist = maxSpread * (0.25f + 0.90f * nextRand01(rngState));

            Vector3 radialDir = (u * cos(azimuth) + v * sin(azimuth)) * cos(pitch) + Vector3(0.0f, 0.0f, sin(pitch));
            Vector3 leafCenter = anchor + radialDir * radialDist;

            Vector3 jitterDir(
                nextRand01(rngState) - 0.5f,
                nextRand01(rngState) - 0.5f,
                -0.35f + 0.70f * nextRand01(rngState)
            );
            Vector3 leafFwd = (radialDir + jitterDir).normalize();
            Vector3 leafUp  = (Vector3(0.0f, 0.0f, 1.0f) + radialDir * 0.4f).normalize();

            float colorPick = nextRand01(rngState);
            Vector3 stemCol, tipCol;
            if (colorPick < 0.45f)
            {
                stemCol = Vector3(0.06f, 0.22f, 0.05f);
                tipCol  = Vector3(0.15f + 0.06f * nextRand01(rngState), 0.42f + 0.12f * nextRand01(rngState), 0.09f);
            }
            else if (colorPick < 0.78f)
            {
                stemCol = Vector3(0.10f, 0.28f, 0.06f);
                tipCol  = Vector3(0.22f + 0.07f * nextRand01(rngState), 0.50f + 0.12f * nextRand01(rngState), 0.11f);
            }
            else if (colorPick < 0.93f)
            {
                stemCol = Vector3(0.15f, 0.34f, 0.07f);
                tipCol  = Vector3(0.32f, 0.58f, 0.13f);
            }
            else
            {
                stemCol = Vector3(0.42f, 0.22f, 0.05f);
                tipCol  = Vector3(0.76f, 0.45f, 0.10f);
            }

            float leafLen = length * (0.95f + 0.40f * nextRand01(rngState));
            float leafWid = length * (0.72f + 0.30f * nextRand01(rngState));

            appendLeafVolumetricCluster(positions, normals, colors, leafCenter, leafFwd, leafUp, leafLen, leafWid, stemCol, tipCol);

            // sla twee punten per tak op waar vallende blaadjes kunnen spawnen
            if (depth == maxDepth && l < 2)
            {
                LeafNode node;
                node.position = leafCenter;
                node.normal   = leafUp;
                node.color    = tipCol;
                node.size     = 1.0f;
                leafNodes.push_back(node);
            }
        }
    }

    if (depth >= maxDepth)
        return;

    // splits de tak in twee richtingen naar boven
    float rollAngle = nextRand01(rngState) * 2.0f * static_cast<float>(M_PI);
    Vector3 splitAxis = (u * cos(rollAngle) + v * sin(rollAngle)).normalize();

    float spreadLeft  = 0.55f + 0.26f * nextRand01(rngState);
    float spreadRight = 0.55f + 0.26f * nextRand01(rngState);

    Vector3 dirLeft  = rotateAroundAxis(dir, splitAxis,  spreadLeft).normalize();
    Vector3 dirRight = rotateAroundAxis(dir, splitAxis, -spreadRight).normalize();

    dirLeft  = (dirLeft  + Vector3(0.0f, 0.0f, 0.04f)).normalize();
    dirRight = (dirRight + Vector3(0.0f, 0.0f, 0.04f)).normalize();

    float lenLeft  = length * (0.64f + 0.14f * nextRand01(rngState));
    float lenRight = length * (0.64f + 0.14f * nextRand01(rngState));

    appendBranch(positions, normals, colors, leafNodes, endPos, dirLeft,  lenLeft,  rEnd, depth + 1, maxDepth, rngState);
    appendBranch(positions, normals, colors, leafNodes, endPos, dirRight, lenRight, rEnd, depth + 1, maxDepth, rngState);
}