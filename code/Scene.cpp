#include "libs.h"
#include "Scene.h"

namespace {
    // random getal tussen nul en een voor blaadjes
    float randLeaf01(unsigned int& state) {
        state = state * 1664525u + 1013904223u;
        return static_cast<float>((state >> 8) & 0x00FFFFFFu) / static_cast<float>(0x01000000u);
    }

    /* teken een cijfer op scherm voor fps teller */
    void drawSevenSegDigit(int digit, float x, float y, float w, float h, float thick) {
        static const unsigned char masks[10] = {
            0x3F, 
            0x06, 
            0x5B, 
            0x4F, 
            0x66, 
            0x6D, 
            0x7D, 
            0x07, 
            0x7F, 
            0x6F  
        };

        if (digit < 0 || digit > 9)
            return;

        unsigned char m = masks[digit];
        float midY = y + (h - thick) * 0.5f;

        // hulpfunctie voor een rechthoek segment
        auto rect = [](float rx, float ry, float rw, float rh) {
            glVertex2f(rx, ry);
            glVertex2f(rx + rw, ry);
            glVertex2f(rx + rw, ry + rh);
            glVertex2f(rx, ry + rh);
        };

        if (m & 0x01) rect(x, y, w, thick);
        if (m & 0x02) rect(x + w - thick, y, thick, h * 0.5f);
        if (m & 0x04) rect(x + w - thick, midY, thick, h * 0.5f);
        if (m & 0x08) rect(x, y + h - thick, w, thick);
        if (m & 0x10) rect(x, midY, thick, h * 0.5f);
        if (m & 0x20) rect(x, y, thick, h * 0.5f);
        if (m & 0x40) rect(x, midY, w, thick);
    }

    // teken de letters fps op het scherm
    void drawFPSLabel(float x, float y, float w, float h, float thick) {
        float midY = y + (h - thick) * 0.5f;
        /* maak quad voor elke letter lijn */
        auto rect = [](float rx, float ry, float rw, float rh) {
            glVertex2f(rx, ry);
            glVertex2f(rx + rw, ry);
            glVertex2f(rx + rw, ry + rh);
            glVertex2f(rx, ry + rh);
        };

        rect(x, y, thick, h);
        rect(x, y, w, thick);
        rect(x, midY, w * 0.8f, thick);

        float px = x + w + 6.0f;
        rect(px, y, thick, h);
        rect(px, y, w, thick);
        rect(px, midY, w, thick);
        rect(px + w - thick, y, thick, h * 0.5f + thick * 0.5f);

        float sx = px + w + 6.0f;
        rect(sx, y, w, thick);
        rect(sx, y, thick, h * 0.5f);
        rect(sx, midY, w, thick);
        rect(sx + w - thick, midY, thick, h * 0.5f);
        rect(sx, y + h - thick, w, thick);
    }

    // troubleshoot because idk wher te misake is

    /* zet muis vast of los voor menu en fps camera */
    void setCursorLocked(bool locked)
    {
#if SDL_VERSION_ATLEAST(2, 0, 0)
        SDL_SetRelativeMouseMode(locked ? SDL_TRUE : SDL_FALSE);
#else
        SDL_ShowCursor(locked ? SDL_DISABLE : SDL_ENABLE);
        SDL_WM_GrabInput(locked ? SDL_GRAB_ON : SDL_GRAB_OFF);
#endif
    }

    // teken een letter van het hoofdmenu
    void drawMenuChar(char ch, float x, float y, float w, float h, float t)
    {
        float midY = y + (h - t) * 0.5f;
        float midX = x + (w - t) * 0.5f;
        /* hulpfunctie voor blokje van letter */
        auto rect = [](float rx, float ry, float rw, float rh) {
            glVertex2f(rx, ry);
            glVertex2f(rx + rw, ry);
            glVertex2f(rx + rw, ry + rh);
            glVertex2f(rx, ry + rh);
        };

        switch (ch)
        {
            case 'A':
                rect(x, y, t, h); rect(x + w - t, y, t, h);
                rect(x, y, w, t); rect(x, midY, w, t);
                break;
            case 'E':
                rect(x, y, t, h); rect(x, y, w, t);
                rect(x, midY, w * 0.85f, t); rect(x, y + h - t, w, t);
                break;
            case 'F':
                rect(x, y, t, h); rect(x, y, w, t); rect(x, midY, w * 0.85f, t);
                break;
            case 'L':
                rect(x, y, t, h); rect(x, y + h - t, w, t);
                break;
            case 'M':
                rect(x, y, t, h); rect(x + w - t, y, t, h);
                rect(x, y, w, t); rect(midX, y, t, h * 0.68f);
                break;
            case 'O':
                rect(x, y, t, h); rect(x + w - t, y, t, h);
                rect(x, y, w, t); rect(x, y + h - t, w, t);
                break;
            case 'P':
                rect(x, y, t, h); rect(x, y, w, t); rect(x, midY, w, t);
                rect(x + w - t, y, t, h * 0.5f + t * 0.5f);
                break;
            case 'R':
                rect(x, y, t, h); rect(x, y, w, t); rect(x, midY, w, t);
                rect(x + w - t, y, t, h * 0.5f + t * 0.5f);
                rect(x + w * 0.55f, midY, t, h * 0.5f);
                break;
            case 'S':
                rect(x, y, w, t); rect(x, y, t, h * 0.5f);
                rect(x, midY, w, t); rect(x + w - t, midY, t, h * 0.5f);
                rect(x, y + h - t, w, t);
                break;
            case 'T':
                rect(x, y, w, t); rect(midX, y, t, h);
                break;
            case 'Y':
                rect(x, y, t, h * 0.5f + t * 0.5f);
                rect(x + w - t, y, t, h * 0.5f + t * 0.5f);
                rect(x, midY, w, t);
                rect(midX, midY, t, h * 0.5f);
                break;
            default:
                break;
        }
    }

    /* teken hele tekst voor menu titel en knop */
    void drawMenuText(const std::string& text, float x, float y, float charW, float charH, float thick, float spacing)
    {
        float cx = x;
        // loop door elke letter in de string
        for (char ch : text)
        {
            if (ch != ' ')
                drawMenuChar(ch, cx, y, charW, charH, thick);
            cx += charW + spacing;
        }
    }

    // check of opengl errors geeft
    void checkGLError(const char* stage)
    {
        GLenum err;
        /* lees alle opengl foutcodes uit */
        while ((err = glGetError()) != GL_NO_ERROR)
        {
            std::cout << "[GL ERROR] at " << stage << ": 0x" << std::hex << err << std::dec << std::endl;
        }
    }
}

/* constructor voor scene variabelen */
Scene::Scene(InputState & inputstate) 
: inputstate(inputstate),
	width(800),
	height(600),
	cameraYaw(0.0f),
	cameraPitch(-0.08f),
	eyeHeight(10.0f),
    currentEyeHeight(10.0f),
    verticalVelocity(0.0f),
    isGrounded(true),
	vertexbufferobject_position(0),
	vertexbufferobject_normal(0),
	waterVBO(0),
    waterVertexCount(0),
    leafPosVBO(0),
    leafNormVBO(0),
    leafColorVBO(0),
    leafRngState(424242u),
    sunAngle(0.38f),
    elapsedTime(0.0f),
    fpsAccumTime(0.0),
    fpsFrameCount(0),
    currentFPS(60),
    inMainMenu(true),
    wireframeMode(false),
    branchPosVBO(0),
    branchNormVBO(0),
    branchColorVBO(0),
    groundShadowPosVBO(0),
    groundShadowColorVBO(0),
    staticLeafPosVBO(0),
    staticLeafNormVBO(0),
    staticLeafColorVBO(0),
    staticLeafVertexCount(0),
    hasSword(false),
    templePlatformTopZ(0.0f),
    swordPickupAnimTimer(0.0f),
    swordSwingTimer(0.0f),
    swordDidHitThisSwing(false),
    handSwordPosVBO(0),
    handSwordNormVBO(0),
    handSwordColorVBO(0),
    stumpPosVBO(0),
    stumpNormVBO(0),
    stumpColVBO(0),
    stumpDirty(false),
    fallingPosVBO(0),
    fallingNormVBO(0),
    fallingColVBO(0)
{}

/* initialiseer terrein shaders bos tempel en zwaard */
bool Scene::initialize()
{
    // troubleshoot code
    Uint32 t0 = SDL_GetTicks();
    std::cout << "[INIT] GL_VENDOR:   " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "[INIT] GL_RENDERER: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "[INIT] GL_VERSION:  " << glGetString(GL_VERSION) << std::endl;

	// attempt to load our terrain data
	generateRollingHills();
    generateRiver();

    // ts code
    std::cout << "[INIT] Terrain & river ready (" << (SDL_GetTicks() - t0) << " ms)" << std::endl;

    if (!terrainshader.loadShaderProgram("terrain"))
    {
        std::cout << terrainshader.getErrorMessage() << std::endl;
        return false;
    }
    if (!watershader.loadShaderProgram("water"))
    {
        std::cout << watershader.getErrorMessage() << std::endl;
        return false;
    }

	// enable depth testing and set to less or equal mode
	// only pixels that are closer or equally close are shown
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_DEPTH_TEST);

	// spawnpoint
    float startX = -120.0f;
    float startY = -80.0f;
    viewpoint = Vector3(startX, startY, getTerrainHeightAt(startX, startY) + eyeHeight);
    cameraYaw = 0.35f;
    cameraPitch = -0.10f;

	Vector3 forward(
		cos(cameraPitch) * cos(cameraYaw),
		cos(cameraPitch) * sin(cameraYaw),
		sin(cameraPitch)
	);
	viewtarget = viewpoint + forward;

	sunPosition = Vector3(250.0f, 80.0f, 180.0f);
	sunIntensity = Vector3(1.0f, 0.98f, 0.92f);
    // round sphere sun
    sunMesh = Mesh::createSphere(68.0f, 24, 32, Vector3(1.0f, 0.96f, 0.72f));
    sunMesh.setUnlit(true);

    // forest
    generateForest();

    buildTemple();
    pedestalMesh = Mesh::createCylinder(
        2.2f * PEDESTAL_SIZE_SCALAR,
        2.0f * PEDESTAL_SIZE_SCALAR,
        16,
        Vector3(0.46f, 0.49f, 0.52f)
    );

    /* bouw 3d zwaard mesh voor in de pedestal */
    {
        float s = PEDESTAL_SIZE_SCALAR;
        std::vector<Vector3> swPos, swNorm, swCol;

        // hulpfunctie voor vierkant uit twee driehoeken
        auto addQuad = [&](const Vector3& a, const Vector3& b, const Vector3& c, const Vector3& d,
                           const Vector3& n, const Vector3& col)
        {
            swPos.push_back(a); swNorm.push_back(n); swCol.push_back(col);
            swPos.push_back(b); swNorm.push_back(n); swCol.push_back(col);
            swPos.push_back(c); swNorm.push_back(n); swCol.push_back(col);

            swPos.push_back(c); swNorm.push_back(n); swCol.push_back(col);
            swPos.push_back(d); swNorm.push_back(n); swCol.push_back(col);
            swPos.push_back(a); swNorm.push_back(n); swCol.push_back(col);
        };

        /* bouw 3d blok voor onderdelen van het zwaard */
        auto addBox3D = [&](float hx, float hy, float z0, float z1, const Vector3& col)
        {
            addQuad(Vector3(-hx, -hy, z1), Vector3( hx, -hy, z1), Vector3( hx,  hy, z1), Vector3(-hx,  hy, z1), Vector3( 0,  0,  1), col);
            addQuad(Vector3(-hx,  hy, z0), Vector3( hx,  hy, z0), Vector3( hx, -hy, z0), Vector3(-hx, -hy, z0), Vector3( 0,  0, -1), col * 0.75f);
            addQuad(Vector3(-hx, -hy, z0), Vector3( hx, -hy, z0), Vector3( hx, -hy, z1), Vector3(-hx, -hy, z1), Vector3( 0, -1,  0), col * 0.92f);
            addQuad(Vector3( hx,  hy, z0), Vector3(-hx,  hy, z0), Vector3(-hx,  hy, z1), Vector3( hx,  hy, z1), Vector3( 0,  1,  0), col * 0.85f);
            addQuad(Vector3(-hx,  hy, z0), Vector3(-hx, -hy, z0), Vector3(-hx, -hy, z1), Vector3(-hx,  hy, z1), Vector3(-1,  0,  0), col * 0.88f);
            addQuad(Vector3( hx, -hy, z0), Vector3( hx,  hy, z0), Vector3( hx,  hy, z1), Vector3( hx, -hy, z1), Vector3( 1,  0,  0), col * 0.95f);
        };

        Vector3 bladeCol(0.84f, 0.90f, 0.98f);
        Vector3 guardCol(0.94f, 0.76f, 0.22f);
        Vector3 gripCol (0.28f, 0.17f, 0.10f);

        addBox3D(0.18f * s, 0.05f * s, 0.0f, 2.60f * s, bladeCol);
        addBox3D(0.62f * s, 0.12f * s, 2.60f * s, 2.82f * s, guardCol);
        addBox3D(0.09f * s, 0.08f * s, 2.82f * s, 3.65f * s, gripCol);
        addBox3D(0.16f * s, 0.14f * s, 3.65f * s, 3.88f * s, guardCol);

        pedestalSwordMesh.setColor(Vector3(1.0f, 1.0f, 1.0f));
        pedestalSwordMesh.upload(swPos, swNorm, swCol);
    }

    // ts
    setCursorLocked(false);
    checkGLError("initialize_complete");
    std::cout << "[INIT] Complete in " << (SDL_GetTicks() - t0) << " ms" << std::endl;
	return true;
}

/* update functie voor menu camera speler beweging collision en zon */
void Scene::update(int width, int height, double deltatime)
{
    this->width = width;
    this->height = height;
    float dt = std::min(static_cast<float>(deltatime), 0.05f); // clamp so never jumps
    elapsedTime += dt;

    fpsAccumTime += deltatime;
    fpsFrameCount++;
    if (fpsAccumTime >= 0.25) {
        currentFPS = static_cast<int>(fpsFrameCount / fpsAccumTime + 0.5);
        fpsAccumTime = 0.0;
        fpsFrameCount = 0;
    }

    if (inputstate.keyspress[SDLK_p])
        wireframeMode = !wireframeMode;

    // main menu
    if (inMainMenu)
    {
        static bool menuCursorUnlocked = false;
        if (!menuCursorUnlocked)
        {
            setCursorLocked(false);
            menuCursorUnlocked = true;
        }
        // laat camera rond het bos en de tempel vliegen
        float orbitA = elapsedTime * 0.14f;
        float camX = TEMPLE_CENTER_X + cosf(orbitA) * 145.0f;
        float camY = TEMPLE_CENTER_Y + sinf(orbitA) * 145.0f;
        float camZ = std::max(computeProceduralHeight(camX, camY), WATER_LEVEL) + 68.0f;
        viewpoint  = Vector3(camX, camY, camZ);
        viewtarget = Vector3(TEMPLE_CENTER_X * 0.5f - 45.0f, TEMPLE_CENTER_Y * 0.5f - 25.0f, templePlatformTopZ + 12.0f);

        float btnW = 240.0f;
        float btnH = 64.0f;
        float btnX = (static_cast<float>(width) - btnW) * 0.5f;
        float btnY = static_cast<float>(height) * 0.56f;

        int mx = 0, my = 0;
        Uint8 mouseButtons = SDL_GetMouseState(&mx, &my);
        bool hovered = (mx >= btnX && mx <= btnX + btnW && my >= btnY && my <= btnY + btnH);
        bool clickedPlay = (hovered && (inputstate.mouseLeftPress || (mouseButtons & SDL_BUTTON(1)))) ||
                           inputstate.keyspress[SDLK_RETURN] || inputstate.keyspress[SDLK_KP_ENTER];

        sunAngle += 0.04f * dt;
        float orbitRadius = 1800.0f;
        sunPosition = Vector3(orbitRadius * cos(sunAngle), 140.0f, orbitRadius * sin(sunAngle));
        float sunHeight = sin(sunAngle);
        float dayFactor = std::clamp(sunHeight, 0.0f, 1.0f);
        sunIntensity = Vector3(0.16f + 0.84f * dayFactor, 0.18f + 0.78f * dayFactor, 0.26f + 0.66f * dayFactor);

        updateLeaves(dt);
        updateInteractiveBranches(dt);
        updateGroundShadows();

        if (clickedPlay)
        {
            inMainMenu = false;
            float startX = -120.0f;
            float startY = -80.0f;
            viewpoint = Vector3(startX, startY, computeProceduralHeight(startX, startY) + eyeHeight);
            cameraYaw = 0.35f;
            cameraPitch = -0.10f;
            verticalVelocity = 0.0f;
            isGrounded = true;
            inputstate.mouseDX = 0;
            inputstate.mouseDY = 0;
            inputstate.mouseLeftPress = false;
            menuCursorUnlocked = false;
            setCursorLocked(true);
        }
        return;
    }

    // fps camera look
    float mouseSensitivity = 0.0015f;
    cameraYaw += inputstate.mouseDX * mouseSensitivity;
    cameraPitch += inputstate.mouseDY * mouseSensitivity;

    float distPedX = viewpoint.x() - pedestalPos.x();
    float distPedY = viewpoint.y() - pedestalPos.y();

    bool nearPedestal = (!hasSword && (distPedX * distPedX + distPedY * distPedY) < TEMPLE_PICKUP_RADIUS * TEMPLE_PICKUP_RADIUS);

    if (nearPedestal && inputstate.keyspress[SDLK_f])
    {
        hasSword = true;
        swordPickupAnimTimer = 2.4f;
        std::cout << "[GAME] Sword equipped! Left-click to slash trees." << std::endl;
    }
    if (swordPickupAnimTimer > 0.0f)
    {
        swordPickupAnimTimer = std::max(0.0f, swordPickupAnimTimer - dt);
        float t = 1.0f - (swordPickupAnimTimer / 2.4f);
        float smoothT = t * t * (3.0f - 2.0f * t);

        /* draai camera rond pedestal terwijl zwaard omhoog komt */
        float orbitAng = -2.4f + smoothT * 3.66f;
        float radius   = 22.0f - smoothT * 10.5f;
        float camH     = 6.5f + sinf(smoothT * 3.14159f) * 7.5f;

        Vector3 swordFocus = pedestalPos + Vector3(0.0f, 0.0f, 4.5f + smoothT * 4.5f);
        viewpoint = Vector3(
            pedestalPos.x() + cosf(orbitAng) * radius,
            pedestalPos.y() + sinf(orbitAng) * radius,
            pedestalPos.z() + camH
        );
        viewtarget = swordFocus;

        sunAngle += 0.04f * dt;
        float orbitRadius = 1800.0f;
        sunPosition = Vector3(orbitRadius * cos(sunAngle), 140.0f, orbitRadius * sin(sunAngle));
        updateLeaves(dt);
        updateInteractiveBranches(dt);
        updateGroundShadows();

        if (swordPickupAnimTimer <= 0.0f)
        {
            viewpoint = Vector3(
                pedestalPos.x() - 10.5f,
                pedestalPos.y(),
                templePlatformTopZ + currentEyeHeight
            );
            cameraYaw   = 0.0f;
            cameraPitch = -0.06f;
            inputstate.mouseDX = 0;
            inputstate.mouseDY = 0;
        }
        return;
    }

    float keyTurnSpeed = 1.8f * dt;
    if (inputstate.keysdown[SDLK_q]) cameraYaw += keyTurnSpeed;
    if (inputstate.keysdown[SDLK_e]) cameraYaw -= keyTurnSpeed;

    if (hasSword && inputstate.mouseLeftPress && swordSwingTimer <= 0.0f)
    {
        swordSwingTimer = 0.34f;
        swordDidHitThisSwing = false;
    }
    if (swordSwingTimer > 0.0f)
    {
        swordSwingTimer = std::max(0.0f, swordSwingTimer - dt);
    }

    const float maxPitch = 1.48f;
    cameraPitch = std::clamp(cameraPitch, -maxPitch, maxPitch);

    // fps movement
    bool isCrouching = inputstate.keysdown[SDLK_LSHIFT] || inputstate.keysdown[SDLK_c]; // shift or c for crouch
    float targetEyeHeight = isCrouching ? 5.2f : eyeHeight; // change it dynamically
    currentEyeHeight += (targetEyeHeight - currentEyeHeight) * std::min(1.0f, 12.0f * dt); // check eyeheight


    Vector3 flatForward(cos(cameraYaw), sin(cameraYaw), 0.0f);
    Vector3 right(sin(cameraYaw), -cos(cameraYaw), 0.0f);
    // if crouch slower than normal
    float moveSpeed = (isCrouching ? 34.0f : 65.0f) * dt; 

    if (inputstate.keysdown[SDLK_UP] || inputstate.keysdown[SDLK_w])
        viewpoint += flatForward * moveSpeed;
    if (inputstate.keysdown[SDLK_DOWN] || inputstate.keysdown[SDLK_s])
        viewpoint -= flatForward * moveSpeed;
    if (inputstate.keysdown[SDLK_RIGHT] || inputstate.keysdown[SDLK_d])
        viewpoint += right * moveSpeed;
    if (inputstate.keysdown[SDLK_LEFT] || inputstate.keysdown[SDLK_a])
        viewpoint -= right * moveSpeed;

    // tree collision mechanics
    const float playerRadius = 2.4f;
    /* loop door alle bomen en duw speler weg uit de stam */
    for (size_t i = 0; i < treeCollider.size(); ++i)
    {
        const TreeCollider& tree = treeCollider[i];
        float activeHeight = tree.isCut ? tree.cutHeight : tree.height;
        if (viewpoint.z() - currentEyeHeight > tree.basePos.z() + activeHeight || viewpoint.z() < tree.basePos.z() - 2.0f)
            continue;

        float dx = viewpoint.x() - tree.basePos.x();
        float dy = viewpoint.y() - tree.basePos.y();
        float minDist = playerRadius + tree.radius;
        float distSq = dx * dx + dy * dy;

        if (distSq < minDist * minDist)
        {
            float dist = sqrt(std::max(distSq, 0.0001f));
            float pushOut = minDist - dist;
            viewpoint.x() += (dx / dist) * pushOut;
            viewpoint.y() += (dy / dist) * pushOut;
        }
    }
    // temple collision
    const float pillarSigns[4][2] = { {-1.0f, -1.0f}, {1.0f, -1.0f}, {1.0f, 1.0f}, {-1.0f, 1.0f} };
    /* loop door de vier pilaren van de tempel voor collision */
    for (int p = 0; p < 4; ++p)
    {
        float px = TEMPLE_CENTER_X + pillarSigns[p][0] * TEMPLE_PILLAR_OFFSET;
        float py = TEMPLE_CENTER_Y + pillarSigns[p][1] * TEMPLE_PILLAR_OFFSET;
        float dx = viewpoint.x() - px;
        float dy = viewpoint.y() - py;
        float minDist = playerRadius + TEMPLE_PILLAR_RAD;
        float distSq = dx * dx + dy * dy;
        if (distSq < minDist * minDist)
        {
            float dist = sqrt(std::max(distSq, 0.0001f));
            float pushOut = minDist - dist;
            viewpoint.x() += (dx / dist) * pushOut;
            viewpoint.y() += (dy / dist) * pushOut;
        }
    }

    // jump mechanics adn gravity
    // no double jumps 
    const float PLAYER_GRAVITY = 64.0f;
    const float JUMP_IMPULSE   = 26.0f;

    if (inputstate.keysdown[SDLK_SPACE] && isGrounded)
    {
        verticalVelocity = JUMP_IMPULSE;
        isGrounded = false;
    }

    verticalVelocity -= PLAYER_GRAVITY * dt;
    viewpoint.z() += verticalVelocity * dt;

    float groundZ = computeProceduralHeight(viewpoint.x(), viewpoint.y());
    float walkSurfaceZ = std::max(groundZ, WATER_LEVEL - 1.2f);

    float relX = std::abs(viewpoint.x() - TEMPLE_CENTER_X);
    float relY = std::abs(viewpoint.y() - TEMPLE_CENTER_Y);
    float maxRel = std::max(relX, relY);
    float totalStepSpan = TEMPLE_STEP_COUNT * TEMPLE_STEP_DEPTH;
    if (maxRel <= TEMPLE_PLATFORM_HALF)
    {
        walkSurfaceZ = std::max(walkSurfaceZ, templePlatformTopZ);
    }
    else if (maxRel <= TEMPLE_PLATFORM_HALF + totalStepSpan)
    {
        float distOut = maxRel - TEMPLE_PLATFORM_HALF;
        int stepIdx = std::clamp(static_cast<int>(distOut / TEMPLE_STEP_DEPTH), 0, TEMPLE_STEP_COUNT - 1);
        float stepTopZ = (templePlatformTopZ - TEMPLE_PLATFORM_H) +
                         (TEMPLE_STEP_COUNT - stepIdx) * (TEMPLE_PLATFORM_H / static_cast<float>(TEMPLE_STEP_COUNT + 1));
        walkSurfaceZ = std::max(walkSurfaceZ, stepTopZ);
    }

    float floorZ = walkSurfaceZ + currentEyeHeight;
    if (viewpoint.z() <= floorZ)
    {
        viewpoint.z() = floorZ;
        verticalVelocity = 0.0f;
        isGrounded = true;
    }

    Vector3 lookDir(
        cos(cameraPitch) * cos(cameraYaw),
        cos(cameraPitch) * sin(cameraYaw),
        sin(cameraPitch)
    );
    viewtarget = viewpoint + lookDir;

    // slow round sun orbit
    float orbitSpeed = 0.04f; // slow realistic sun movement
    sunAngle += orbitSpeed * dt;

    float orbitRadius = 1800.0f;
    sunPosition.x() = orbitRadius * cos(sunAngle);
    sunPosition.y() = 140.0f;
    sunPosition.z() = orbitRadius * sin(sunAngle);

    float sunHeight = sin(sunAngle);
    float dayFactor = std::clamp(sunHeight, 0.0f, 1.0f);
    float sunsetGlow = std::clamp(1.0f - std::abs(sunHeight) * 3.0f, 0.0f, 1.0f) * (sunHeight > -0.15f ? 1.0f : 0.0f);

    sunIntensity = Vector3(
        0.16f + 0.84f * dayFactor + 0.15f * sunsetGlow,
        0.18f + 0.78f * dayFactor,
        0.26f + 0.66f * dayFactor - 0.10f * sunsetGlow
    );

    // update leaves function in wind random detach trickle fall and regrow
    updateLeaves(dt);
    updateInteractiveBranches(dt);
    updateGroundShadows();

    // after cutting a tree
    if (hasSword && !swordDidHitThisSwing && swordSwingTimer > 0.12f && swordSwingTimer < 0.28f)
    {
        Vector3 aimDir(cosf(cameraPitch) * cosf(cameraYaw), cosf(cameraPitch) * sinf(cameraYaw), sinf(cameraPitch));
        float bestDist = 999.0f;
        int hitIdx = -1;
        float hitZ = 0.0f;

        /* zoek dichtstbijzijnde boom voor zwaard slag */
        for (size_t i = 0; i < treeCollider.size(); ++i)
        {
            const TreeCollider& tr = treeCollider[i];
            if (tr.isCut)
                continue;

            float maxReach = tr.radius + 7.5f;
            float dx = tr.basePos.x() - viewpoint.x();
            float dy = tr.basePos.y() - viewpoint.y();
            float fwd = dx * aimDir.x() + dy * aimDir.y();
            if (fwd < 0.8f || fwd > maxReach)
                continue;

            float perpSq = (dx * dx + dy * dy) - fwd * fwd;
            float hitRad = tr.radius + 1.6f;
            if (perpSq <= hitRad * hitRad && fwd < bestDist)
            {
                float aimZ = viewpoint.z() + aimDir.z() * fwd;
                if (aimZ >= tr.basePos.z() + 0.6f && aimZ <= tr.basePos.z() + tr.height * 0.72f)
                {
                    bestDist = fwd;
                    hitIdx = static_cast<int>(i);
                    hitZ = aimZ;
                }
            }
        }

        if (hitIdx >= 0)
        {
            swordDidHitThisSwing = true;
            sliceTreeAtHeight(static_cast<size_t>(hitIdx), hitZ, Vector3(cosf(cameraYaw), sinf(cameraYaw), 0.0f));
        }
    }

    updateCutTrees(dt);
}

/* render alle objecten in de scene */
void Scene::render()
{
    glViewport(0, 0, width, height);

    Matrix4 modelviewmatrix = Matrix4::lookAtMatrix(
        viewpoint,
        viewtarget,
        Vector3(0.0f, 0.0f, 1.0f)
    );
    Matrix4 projectionmatrix = Matrix4::perspectiveMatrix(
        (float)M_PI_4,
        (float)width / (float)height,
        1.0f,
        10000.0f
    );

    float dayFactor = std::clamp(static_cast<float>(sin(sunAngle)), 0.0f, 1.0f);
    Vector3 skyColor(
        0.06f + 0.49f * dayFactor,
        0.08f + 0.72f * dayFactor,
        0.16f + 0.76f * dayFactor
    );

    glClearColor(skyColor.x(), skyColor.y(), skyColor.z(), 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    GLuint prog = terrainshader.getProgram();
    glUseProgram(prog);

    glUniform1i(glGetUniformLocation(prog, "is_shadow"), 0);
    glUniformMatrix4fv(glGetUniformLocation(prog, "matmodelview"), 1, GL_TRUE, modelviewmatrix.elements());
    glUniformMatrix4fv(glGetUniformLocation(prog, "matprojection"), 1, GL_TRUE, projectionmatrix.elements());
    glUniform3f(glGetUniformLocation(prog, "camera_position"), viewpoint.x(), viewpoint.y(), viewpoint.z());
    glUniform3f(glGetUniformLocation(prog, "light_position"), sunPosition.x(), sunPosition.y(), sunPosition.z());
    glUniform3f(glGetUniformLocation(prog, "light_intensity"), sunIntensity.x(), sunIntensity.y(), sunIntensity.z());
    glUniform3f(glGetUniformLocation(prog, "sky_color"), skyColor.x(), skyColor.y(), skyColor.z());

    if (wireframeMode)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // draw rolling hills terrain
    glUniform1i(glGetUniformLocation(prog, "is_terrain"), 1);
    glUniform1i(glGetUniformLocation(prog, "is_unlit"), 0);
    glUniform1i(glGetUniformLocation(prog, "use_vertex_color"), 0);
    glUniform3f(glGetUniformLocation(prog, "model_offset"), 0.0f, 0.0f, 0.0f);
    glUniform3f(glGetUniformLocation(prog, "object_color"), 1.0f, 1.0f, 1.0f);

    GLint posLoc  = glGetAttribLocation(prog, "in_position");
    GLint normLoc = glGetAttribLocation(prog, "in_normal");
    GLint colLoc  = glGetAttribLocation(prog, "in_color");

    if (colLoc >= 0)
        glDisableVertexAttribArray(colLoc);

    if (posLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_position);
        glEnableVertexAttribArray(posLoc);
        glVertexAttribPointer(posLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    if (normLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_normal);
        glEnableVertexAttribArray(normLoc);
        glVertexAttribPointer(normLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }
    glDrawArrays(GL_TRIANGLES, 0, GRID_SIZE * GRID_SIZE * 6);

    if (posLoc >= 0)  glDisableVertexAttribArray(posLoc);
    if (normLoc >= 0) glDisableVertexAttribArray(normLoc);

    // draw forest falling leaves interactive branches and sun
    glUniform1i(glGetUniformLocation(prog, "is_terrain"), 0);
    forestMesh.setPosition(Vector3(0.0f, 0.0f, 0.0f));
    forestMesh.draw(prog);

    renderLeaves(prog);
    renderInteractiveBranches(prog);

    renderCutTrees(prog);
    renderSwordAndPedestal(prog, modelviewmatrix);

    sunMesh.setPosition(sunPosition);
    sunMesh.draw(prog);

    // draw river water and shadows
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDepthMask(GL_FALSE);
    renderGroundShadows(prog);

    // draw static floor leaves per tree
    if (staticLeafVertexCount > 0)
    {
        glUniform1i(glGetUniformLocation(prog, "is_terrain"), 0);
        glUniform1i(glGetUniformLocation(prog, "is_unlit"), 0);
        glUniform1i(glGetUniformLocation(prog, "use_vertex_color"), 1);
        glUniform3f(glGetUniformLocation(prog, "model_offset"), 0.0f, 0.0f, 0.0f);
        glUniform3f(glGetUniformLocation(prog, "object_color"), 1.0f, 1.0f, 1.0f);

        if (posLoc >= 0) {
            glBindBuffer(GL_ARRAY_BUFFER, staticLeafPosVBO);
            glEnableVertexAttribArray(posLoc);
            glVertexAttribPointer(posLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
        }
        if (normLoc >= 0) {
            glBindBuffer(GL_ARRAY_BUFFER, staticLeafNormVBO);
            glEnableVertexAttribArray(normLoc);
            glVertexAttribPointer(normLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
        }
        if (colLoc >= 0) {
            glBindBuffer(GL_ARRAY_BUFFER, staticLeafColorVBO);
            glEnableVertexAttribArray(colLoc);
            glVertexAttribPointer(colLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
        }
        glDrawArrays(GL_TRIANGLES, 0, staticLeafVertexCount);
        if (posLoc >= 0)  glDisableVertexAttribArray(posLoc);
        if (normLoc >= 0) glDisableVertexAttribArray(normLoc);
        if (colLoc >= 0)  glDisableVertexAttribArray(colLoc);
    }

    GLuint waterProg = watershader.getProgram();
    glUseProgram(waterProg);

    glUniformMatrix4fv(glGetUniformLocation(waterProg, "matmodelview"), 1, GL_TRUE, modelviewmatrix.elements());
    glUniformMatrix4fv(glGetUniformLocation(waterProg, "matprojection"), 1, GL_TRUE, projectionmatrix.elements());
    glUniform3f(glGetUniformLocation(waterProg, "camera_position"), viewpoint.x(), viewpoint.y(), viewpoint.z());
    glUniform3f(glGetUniformLocation(waterProg, "light_position"), sunPosition.x(), sunPosition.y(), sunPosition.z());
    glUniform3f(glGetUniformLocation(waterProg, "light_intensity"), sunIntensity.x(), sunIntensity.y(), sunIntensity.z());
    glUniform3f(glGetUniformLocation(waterProg, "sky_color"), skyColor.x(), skyColor.y(), skyColor.z());
    glUniform1f(glGetUniformLocation(waterProg, "time"), elapsedTime);

    GLint waterPosLoc = glGetAttribLocation(waterProg, "in_position");
    if (waterPosLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, waterVBO);
        glEnableVertexAttribArray(waterPosLoc);
        glVertexAttribPointer(waterPosLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    glDrawArrays(GL_TRIANGLES, 0, waterVertexCount);

    if (waterPosLoc >= 0)
        glDisableVertexAttribArray(waterPosLoc);

    if (inMainMenu)
        renderMenuScreen();
    else
        renderFPSCounter();
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

/* bereken middenlijn van de slingerende rivier */
float Scene::getRiverCenterY(float worldX) const
{
    return 52.0f * sin(worldX * 0.014f) + 18.0f * cos(worldX * 0.029f);
}

// bereken hoogte van terrein met heuvels rivier en vlakke stukken
float Scene::computeProceduralHeight(float worldX, float worldY) const
{
    /* bereken ruwe heuvel hoogte en rivierdal */
    auto evalRawTerrain = [&](float wx, float wy) -> float {
        float h1 = 18.0f * sin(wx * 0.015f) * cos(wy * 0.015f);
        float h2 =  9.5f * sin(wx * 0.031f + 1.1f) + 8.5f * cos(wy * 0.027f - 0.6f);
        float h3 =  3.0f * sin((wx + wy) * 0.055f);
        float hillHeight = 22.0f + h1 + h2 + h3;

        float distToRiver = std::abs(wy - getRiverCenterY(wx));
        float innerHalfWidth = 14.0f;
        float bankOuterWidth = 52.0f;

        float t = std::clamp((distToRiver - innerHalfWidth) / (bankOuterWidth - innerHalfWidth), 0.0f, 1.0f);
        float smoothBank = t * t * (3.0f - 2.0f * t);

        float riverbedDepth = -4.2f;
        return riverbedDepth * (1.0f - smoothBank) + hillHeight * smoothBank;
    };

    float rawZ = evalRawTerrain(worldX, worldY);

    float dxT = worldX - TEMPLE_CENTER_X;
    float dyT = worldY - TEMPLE_CENTER_Y;
    float distT = sqrtf(dxT * dxT + dyT * dyT);

    const float FLAT_RAD  = (TEMPLE_PLATFORM_HALF + TEMPLE_STEP_COUNT * TEMPLE_STEP_DEPTH) * 1.42f + 4.0f;
    const float BLEND_RAD = FLAT_RAD + 26.0f;
    if (distT < BLEND_RAD)
    {
        float templeGroundZ = evalRawTerrain(TEMPLE_CENTER_X, TEMPLE_CENTER_Y);
        float u = std::clamp((distT - FLAT_RAD) / (BLEND_RAD - FLAT_RAD), 0.0f, 1.0f);
        float smooth = u * u * (3.0f - 2.0f * u);
        return templeGroundZ * (1.0f - smooth) + rawZ * smooth;
    }

    /* loop door alle bomen en maak de grond onder elke stam vlak */
    for (size_t i = 0; i < treeCollider.size(); ++i)
    {
        const TreeCollider& tr = treeCollider[i];
        float flatRad  = tr.radius * 1.15f + 2.0f;
        float blendRad = flatRad + 11.0f;

        float dx = worldX - tr.basePos.x();
        float dy = worldY - tr.basePos.y();
        if (std::abs(dx) >= blendRad || std::abs(dy) >= blendRad)
            continue;

        float dist = sqrtf(dx * dx + dy * dy);
        if (dist < blendRad)
        {
            float padZ = tr.basePos.z() + 0.18f;
            if (dist <= flatRad)
            {
                rawZ = padZ;
            }
            else
            {
                float u = (dist - flatRad) / (blendRad - flatRad);
                float smooth = u * u * (3.0f - 2.0f * u);
                rawZ = padZ * (1.0f - smooth) + rawZ * smooth;
            }
        }
    }

    return rawZ;
}

/* bouw het terrein grid en upload vbos */
void Scene::generateRollingHills()
{
    const size_t stride = GRID_SIZE + 1;
    heightfield.resize(stride * stride);

    // vul heightfield array met hoogtes voor elke tile
    for (size_t y = 0; y < stride; ++y)
    {
        float worldY = WORLD_HALF_SIZE - static_cast<float>(y) * TILE_SIZE;
        for (size_t x = 0; x < stride; ++x)
        {
            float worldX = -WORLD_HALF_SIZE + static_cast<float>(x) * TILE_SIZE;
            heightfield[y * stride + x] = computeProceduralHeight(worldX, worldY);
        }
    }

    std::vector<Vector3> positions(GRID_SIZE * GRID_SIZE * 6);
    std::vector<Vector3> normals(GRID_SIZE * GRID_SIZE * 6);

    /* maak twee driehoeken en normals per grid tile */
    for (size_t y = 0; y < GRID_SIZE; ++y)
    {
        for (size_t x = 0; x < GRID_SIZE; ++x)
        {
            size_t idx = (y * GRID_SIZE + x) * 6;
            positions[idx + 0] = getTerrainVertex(x, y);
            positions[idx + 1] = getTerrainVertex(x + 1, y);
            positions[idx + 2] = getTerrainVertex(x + 1, y + 1);
            positions[idx + 3] = getTerrainVertex(x + 1, y + 1);
            positions[idx + 4] = getTerrainVertex(x, y + 1);
            positions[idx + 5] = getTerrainVertex(x, y);

            normals[idx + 0] = getTerrainNormal(x, y);
            normals[idx + 1] = getTerrainNormal(x + 1, y);
            normals[idx + 2] = getTerrainNormal(x + 1, y + 1);
            normals[idx + 3] = getTerrainNormal(x + 1, y + 1);
            normals[idx + 4] = getTerrainNormal(x, y + 1);
            normals[idx + 5] = getTerrainNormal(x, y);
        }
    }

    if (vertexbufferobject_position == 0)
        glGenBuffers(1, &vertexbufferobject_position);
    glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_position);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * 3 * sizeof(float), &positions[0], GL_STATIC_DRAW);

    if (vertexbufferobject_normal == 0)
        glGenBuffers(1, &vertexbufferobject_normal);
    glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_normal);
    glBufferData(GL_ARRAY_BUFFER, normals.size() * 3 * sizeof(float), &normals[0], GL_STATIC_DRAW);
}

// maak water vlak langs de bocht van de rivier
void Scene::generateRiver()
{
    const int lengthSegments = 128;
    const int widthSegments  = 10;
    const float riverHalfSpan = 36.0f;

    std::vector<Vector3> waterVerts;
    waterVerts.reserve(lengthSegments * widthSegments * 6);

    /* loop over lengte en breedte segmenten voor water quads */
    for (int i = 0; i < lengthSegments; ++i)
    {
        float x0 = -WORLD_HALF_SIZE + (WORLD_SIZE * static_cast<float>(i)) / lengthSegments;
        float x1 = -WORLD_HALF_SIZE + (WORLD_SIZE * static_cast<float>(i + 1)) / lengthSegments;

        float cy0 = getRiverCenterY(x0);
        float cy1 = getRiverCenterY(x1);

        for (int j = 0; j < widthSegments; ++j)
        {
            float v0 = -1.0f + 2.0f * static_cast<float>(j) / widthSegments;
            float v1 = -1.0f + 2.0f * static_cast<float>(j + 1) / widthSegments;

            Vector3 p00(x0, cy0 + v0 * riverHalfSpan, WATER_LEVEL);
            Vector3 p10(x1, cy1 + v0 * riverHalfSpan, WATER_LEVEL);
            Vector3 p11(x1, cy1 + v1 * riverHalfSpan, WATER_LEVEL);
            Vector3 p01(x0, cy0 + v1 * riverHalfSpan, WATER_LEVEL);

            waterVerts.push_back(p00);
            waterVerts.push_back(p10);
            waterVerts.push_back(p11);

            waterVerts.push_back(p11);
            waterVerts.push_back(p01);
            waterVerts.push_back(p00);
        }
    }

    waterVertexCount = static_cast<GLsizei>(waterVerts.size());

    glGenBuffers(1, &waterVBO);
    glBindBuffer(GL_ARRAY_BUFFER, waterVBO);
    glBufferData(GL_ARRAY_BUFFER, waterVerts.size() * 3 * sizeof(float), &waterVerts[0], GL_STATIC_DRAW);
}

/* genereer hele bos static vloer blaadjes en interactieve takken */
void Scene::generateForest()
{
    forestPositions.clear();
    forestNormals.clear();
    forestColors.clear();
    // reserve memory
    forestPositions.reserve(650000);
    forestNormals.reserve(650000);
    forestColors.reserve(650000);
    canopyNodes.clear();
    treeCollider.clear();
    int forestBound = static_cast<int>(WORLD_HALF_SIZE - 32.0f);

    interactiveBranches.clear();
    /* loop door grid punten en plaats bomen waar genoeg plek is */
    for (int gx = -forestBound; gx <= forestBound; gx += 64)
    {
        for (int gy = -forestBound; gy <= forestBound; gy += 52)
        {
            unsigned int seed = static_cast<unsigned int>((gx + 900) * 73856093u ^ (gy + 900) * 19349663u);
            float fseed = static_cast<float>(gx * 31 + gy * 17);

            float worldX = static_cast<float>(gx) + 10.0f * sin(fseed * 0.13f);
            float worldY = static_cast<float>(gy) + 10.0f * cos(fseed * 0.19f);

            float groundZ = getTerrainHeightAt(worldX, worldY);
            float distToRiver = std::abs(worldY - getRiverCenterY(worldX));
            if (groundZ < 5.0f || distToRiver < 58.0f)
                continue;

            float distToSpawn  = sqrt((worldX + 120.0f) * (worldX + 120.0f) + (worldY + 80.0f) * (worldY + 80.0f));
            float distToTemple = sqrt((worldX - TEMPLE_CENTER_X) * (worldX - TEMPLE_CENTER_X) +
                                      (worldY - TEMPLE_CENTER_Y) * (worldY - TEMPLE_CENTER_Y));
            if (distToSpawn < 24.0f || distToTemple < TEMPLE_CLEAR_RADIUS)
                continue;

            float scale = (0.95f + 0.45f * (0.5f + 0.5f * sin(fseed * 0.27f))) * TREE_SIZE_SCALAR;
            Vector3 rootPos(worldX, worldY, groundZ);

            size_t startVert = forestPositions.size();
            Mesh::appendTree(
                forestPositions,
                forestNormals,
                forestColors,
                canopyNodes,
                rootPos,
                scale,
                seed
            );
            size_t vertCount = forestPositions.size() - startVert;

            int treeIdx = static_cast<int>(treeCollider.size());
            TreeCollider col;
            col.basePos   = rootPos;
            col.radius    = 2.80f * scale;
            col.height    = 18.0f * scale;
            col.cutHeight = 0.0f;
            col.scale     = scale;
            col.seed      = seed;
            col.startVert = startVert;
            col.vertCount = vertCount;
            col.isCut     = false;
            treeCollider.push_back(col);

            const int BRANCHES_PER_TREE = 4;
            float branchSizeScale = 0.6f + 0.4f * TREE_SIZE_SCALAR;
            // maak kleine zijtakken aan de stam
            for (int b = 0; b < BRANCHES_PER_TREE; ++b) { // hvl branches lower small
                
                float bAngle = randLeaf01(leafRngState) * 6.28318f;
                float heightFrac = (static_cast<float>(b) + randLeaf01(leafRngState) * 0.7f) / static_cast<float>(BRANCHES_PER_TREE);
                float bHeight = (5.5f + heightFrac * 11.2f) * scale;

                InteractiveBranch br;
                br.treeIndex  = treeIdx;
                br.basePos = rootPos + Vector3(cosf(bAngle) * col.radius * 0.90f, sinf(bAngle) * col.radius * 0.85f, bHeight);
                br.restDir = Vector3(cosf(bAngle) * 0.92f, sinf(bAngle) * 0.92f, 0.28f).normalize();
                br.length  = (6.5f + 1.0f * randLeaf01(leafRngState)) * branchSizeScale;
                br.radius  = 0.13f * branchSizeScale;
                br.bendX   = 0.0f;
                br.bendY   = 0.0f;
                br.velX    = 0.0f;
                br.velY    = 0.0f;
                br.broken  = false;
                br.breakTimer = 0.0f;
                interactiveBranches.push_back(br);
            }
        }
    }
    generateRollingHills();
    std::vector<Vector3> staticPos, staticNorm, staticCol;
    staticPos.reserve(treeCollider.size() * 80 * 6);
    staticNorm.reserve(treeCollider.size() * 80 * 6);
    staticCol.reserve(treeCollider.size() * 80 * 6);

    /* bak tachtig statische blaadjes op de grond rond elke boom */
    for (size_t t = 0; t < treeCollider.size(); ++t)
    {
        const TreeCollider& tc = treeCollider[t];
        for (int k = 0; k < 80; ++k)
        {
            float ang  = randLeaf01(leafRngState) * 6.28318f;
            float dist = (1.4f + 13.5f * sqrtf(randLeaf01(leafRngState))) * tc.scale;
            float lx   = tc.basePos.x() + cosf(ang) * dist;
            float ly   = tc.basePos.y() + sinf(ang) * dist;
            float lz   = getTerrainHeightAt(lx, ly);
            // blaadjes niet op pedestel of temple
            float dxT = std::abs(lx - TEMPLE_CENTER_X);
            float dyT = std::abs(ly - TEMPLE_CENTER_Y);
            float maxStepHalf = TEMPLE_PLATFORM_HALF + TEMPLE_STEP_COUNT * TEMPLE_STEP_DEPTH + 1.0f;
            if (lz < WATER_LEVEL + 0.25f || (dxT < maxStepHalf && dyT < maxStepHalf))
                continue;

            lz += 0.05f;
            float spin = randLeaf01(leafRngState) * 6.28318f;
            float sz   = (0.72f + 0.38f * randLeaf01(leafRngState)) * LEAF_SIZE_SCALAR;
            Vector3 fwd(cosf(spin), sinf(spin), 0.02f);
            Vector3 side(-sinf(spin), cosf(spin), 0.0f);
            Vector3 up(0.0f, 0.0f, 1.0f);

            Vector3 cStem = (randLeaf01(leafRngState) < 0.35f) ? Vector3(0.32f, 0.20f, 0.06f) : Vector3(0.14f, 0.30f, 0.06f);
            Vector3 cTip  = (randLeaf01(leafRngState) < 0.35f) ? Vector3(0.68f, 0.42f, 0.10f) : Vector3(0.26f, 0.48f, 0.10f);

            Vector3 pB = Vector3(lx, ly, lz) - fwd * (sz * 0.5f);
            Vector3 pT = Vector3(lx, ly, lz) + fwd * (sz * 0.6f);
            Vector3 pL = Vector3(lx, ly, lz) - side * (sz * 0.42f) + up * 0.06f;
            Vector3 pR = Vector3(lx, ly, lz) + side * (sz * 0.42f) + up * 0.06f;

            staticPos.push_back(pB); staticNorm.push_back(up); staticCol.push_back(cStem);
            staticPos.push_back(pR); staticNorm.push_back(up); staticCol.push_back(cTip);
            staticPos.push_back(pT); staticNorm.push_back(up); staticCol.push_back(cTip);

            staticPos.push_back(pB); staticNorm.push_back(up); staticCol.push_back(cStem);
            staticPos.push_back(pT); staticNorm.push_back(up); staticCol.push_back(cTip);
            staticPos.push_back(pL); staticNorm.push_back(up); staticCol.push_back(cTip);
        }
    }

    staticLeafVertexCount = static_cast<GLsizei>(staticPos.size());
    if (staticLeafVertexCount > 0)
    {
        glGenBuffers(1, &staticLeafPosVBO);
        glBindBuffer(GL_ARRAY_BUFFER, staticLeafPosVBO);
        glBufferData(GL_ARRAY_BUFFER, staticPos.size() * 3 * sizeof(float), &staticPos[0], GL_STATIC_DRAW);

        glGenBuffers(1, &staticLeafNormVBO);
        glBindBuffer(GL_ARRAY_BUFFER, staticLeafNormVBO);
        glBufferData(GL_ARRAY_BUFFER, staticNorm.size() * 3 * sizeof(float), &staticNorm[0], GL_STATIC_DRAW);

        glGenBuffers(1, &staticLeafColorVBO);
        glBindBuffer(GL_ARRAY_BUFFER, staticLeafColorVBO);
        glBufferData(GL_ARRAY_BUFFER, staticCol.size() * 3 * sizeof(float), &staticCol[0], GL_STATIC_DRAW);
    }

    forestMesh.setColor(Vector3(1.0f, 1.0f, 1.0f));
    forestMesh.upload(forestPositions, forestNormals, forestColors);

    // testing
    std::cout << "Forest loaded: " << treeCollider.size() << " trees ("
              << forestPositions.size() << " vertices)" << std::endl;

    activeLeaves.clear();
    activeLeaves.reserve(MAX_ACTIVE_LEAVES);
    float scatterSpan = WORLD_HALF_SIZE - 50.0f;

    // strooi losse bewegende blaadjes en takjes over het terrein
    for (int i = 0; i < 1000; ++i)
    {
        float rx = -scatterSpan + (2.0f * scatterSpan) * randLeaf01(leafRngState);
        float ry = -scatterSpan + (2.0f * scatterSpan) * randLeaf01(leafRngState);
        float gz = getTerrainHeightAt(rx, ry);
        if (gz < WATER_LEVEL + 0.3f)
            continue;

        bool isStick = (randLeaf01(leafRngState) < 0.14f);
        LeafParticle p;
        p.pos            = Vector3(rx, ry, gz + 0.07f);
        p.vel            = Vector3(0.0f, 0.0f, 0.0f);
        p.normal         = Vector3(0.0f, 0.0f, 1.0f);
        p.kind           = isStick ? 1 : 0;
        p.stemColor      = isStick ? Vector3(0.24f, 0.15f, 0.08f) : Vector3(0.16f, 0.32f, 0.07f);
        p.tipColor       = isStick ? Vector3(0.36f, 0.23f, 0.12f) : Vector3(0.64f, 0.42f, 0.11f);
        p.size           = isStick ? (1.3f + 0.7f * randLeaf01(leafRngState)) : (0.85f + 0.35f * randLeaf01(leafRngState));
        p.phase          = randLeaf01(leafRngState) * 6.28318f;
        p.state          = 2;
        p.vanishMidAir = false;
        p.timer          = 35.0f + 25.0f * randLeaf01(leafRngState);
        activeLeaves.push_back(p);
    }

    size_t maxVerts = MAX_ACTIVE_LEAVES * 12;
    leafRenderPos.reserve(maxVerts);
    leafRenderNorm.reserve(maxVerts);
    leafRenderColor.reserve(maxVerts);

    glGenBuffers(1, &leafPosVBO);
    glBindBuffer(GL_ARRAY_BUFFER, leafPosVBO);
    glBufferData(GL_ARRAY_BUFFER, maxVerts * 3 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    glGenBuffers(1, &leafNormVBO);
    glBindBuffer(GL_ARRAY_BUFFER, leafNormVBO);
    glBufferData(GL_ARRAY_BUFFER, maxVerts * 3 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    glGenBuffers(1, &leafColorVBO);
    glBindBuffer(GL_ARRAY_BUFFER, leafColorVBO);
    glBufferData(GL_ARRAY_BUFFER, maxVerts * 3 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    size_t maxBranchVerts = interactiveBranches.size() * 100;
    branchRenderPos.reserve(maxBranchVerts);
    branchRenderNorm.reserve(maxBranchVerts);
    branchRenderColor.reserve(maxBranchVerts);

    glGenBuffers(1, &branchPosVBO);
    glBindBuffer(GL_ARRAY_BUFFER, branchPosVBO);
    glBufferData(GL_ARRAY_BUFFER, maxBranchVerts * 3 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    glGenBuffers(1, &branchNormVBO);
    glBindBuffer(GL_ARRAY_BUFFER, branchNormVBO);
    glBufferData(GL_ARRAY_BUFFER, maxBranchVerts * 3 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    glGenBuffers(1, &branchColorVBO);
    glBindBuffer(GL_ARRAY_BUFFER, branchColorVBO);
    glBufferData(GL_ARRAY_BUFFER, maxBranchVerts * 3 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    groundShadowPos.reserve(MAX_GROUND_SHADOW_VERTS);
    groundShadowColor.reserve(MAX_GROUND_SHADOW_VERTS);

    glGenBuffers(1, &groundShadowPosVBO);
    glBindBuffer(GL_ARRAY_BUFFER, groundShadowPosVBO);
    glBufferData(GL_ARRAY_BUFFER, MAX_GROUND_SHADOW_VERTS * 3 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    glGenBuffers(1, &groundShadowColorVBO);
    glBindBuffer(GL_ARRAY_BUFFER, groundShadowColorVBO);
    glBufferData(GL_ARRAY_BUFFER, MAX_GROUND_SHADOW_VERTS * 3 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
}

/* update vallende blaadjes en bladeren op de grond */
void Scene::updateLeaves(float dt)
{
    const float GRAVITY = 9.8f;
    const float SPAWN_RADIUS_SQ   = 95.0f * 95.0f;
    const float RENDER_RADIUS_SQ  = 115.0f * 115.0f;

    float windX = 2.4f * static_cast<float>(sin(elapsedTime * 0.65f)) + 1.1f;
    float windY = 1.6f * static_cast<float>(cos(elapsedTime * 0.50f));

    if (!canopyNodes.empty() && activeLeaves.size() < MAX_ACTIVE_LEAVES)
    {
        // spawn nieuwe vallende blaadjes in de buurt van de speler
        for (int a = 0; a < 25 && activeLeaves.size() < MAX_ACTIVE_LEAVES; ++a)
        {
            size_t idx = static_cast<size_t>(randLeaf01(leafRngState) * canopyNodes.size()) % canopyNodes.size();
            const LeafNode& node = canopyNodes[idx];

            float dx = node.position.x() - viewpoint.x();
            float dy = node.position.y() - viewpoint.y();
            if (dx * dx + dy * dy <= SPAWN_RADIUS_SQ && randLeaf01(leafRngState) < 0.44f)
            {
                bool isStick = (randLeaf01(leafRngState) < 0.07f);
                LeafParticle p;
                p.pos            = node.position;
                p.vel            = Vector3(windX * 0.30f, windY * 0.30f, -0.6f);
                p.normal         = node.normal;
                p.kind           = isStick ? 1 : 0;
                p.stemColor      = isStick ? Vector3(0.24f, 0.15f, 0.08f) : (node.color * 0.55f);
                p.tipColor       = isStick ? Vector3(0.38f, 0.24f, 0.13f) : node.color;
                p.size = isStick ? (1.35f + 0.65f * randLeaf01(leafRngState)) : (node.size * LEAF_SIZE_SCALAR);
                p.phase          = randLeaf01(leafRngState) * 6.28318f;
                p.state          = 1;
                p.vanishMidAir = (!isStick && randLeaf01(leafRngState) < 0.38f);
                p.timer          = 28.0f + 16.0f * randLeaf01(leafRngState);
                activeLeaves.push_back(p);
            }
        }
    }

    float playerFeetZ = viewpoint.z() - currentEyeHeight;
    const float KICK_RADIUS_SQ = 3.0f * 3.0f;

    leafRenderPos.clear();
    leafRenderNorm.clear();
    leafRenderColor.clear();

    /* update positie en wind voor elk actief blaadje */
    for (size_t i = 0; i < activeLeaves.size(); )
    {
        LeafParticle& leaf = activeLeaves[i];

        float distPlayerX = leaf.pos.x() - viewpoint.x();
        float distPlayerY = leaf.pos.y() - viewpoint.y();
        float distPlayerSq = distPlayerX * distPlayerX + distPlayerY * distPlayerY;

        if (leaf.state == 1 && distPlayerSq > RENDER_RADIUS_SQ)
        {
            activeLeaves[i] = activeLeaves.back();
            activeLeaves.pop_back();
            continue;
        }

        if (distPlayerSq < KICK_RADIUS_SQ && leaf.pos.z() <= playerFeetZ + 3.2f)
        {
            float dist = sqrt(std::max(distPlayerSq, 0.01f));
            float pushStrength = (3.0f - dist) * (leaf.kind == 1 ? 5.0f : 8.0f);
            leaf.vel.x() += (distPlayerX / dist) * pushStrength;
            leaf.vel.y() += (distPlayerY / dist) * pushStrength;
            leaf.vel.z() = std::max(leaf.vel.z(), (leaf.kind == 1 ? 1.8f : 3.4f));
            leaf.state = 1;
            leaf.vanishMidAir = false;
        }

        float flutter = elapsedTime * 2.2f + leaf.phase;
        float floorZ = std::max(computeProceduralHeight(leaf.pos.x(), leaf.pos.y()), WATER_LEVEL) + 0.07f;

        if (leaf.state == 1)
        {
            float drag = (leaf.kind == 1) ? 0.6f : 1.8f;
            float gravScale = (leaf.kind == 1) ? 1.90f : 1.35f;
            float terminalVel = (leaf.kind == 1) ? -22.0f : (-11.4f - 2.0f * static_cast<float>(sin(flutter)));

            leaf.vel.x() += (windX * (leaf.kind == 1 ? 0.35f : 1.65f) + 3.0f * static_cast<float>(sin(flutter * 1.5f)) - leaf.vel.x() * drag) * dt;
            leaf.vel.y() += (windY * (leaf.kind == 1 ? 0.35f : 1.65f) + 3.0f * static_cast<float>(cos(flutter * 1.2f)) - leaf.vel.y() * drag) * dt;
            leaf.vel.z() = std::max(leaf.vel.z() - GRAVITY * gravScale * dt, terminalVel);

            leaf.pos += leaf.vel * dt;

            if (leaf.vanishMidAir && leaf.pos.z() <= floorZ + 2.2f)
            {
                activeLeaves[i] = activeLeaves.back();
                activeLeaves.pop_back();
                continue;
            }

            if (leaf.pos.z() <= floorZ)
            {
                leaf.pos.z() = floorZ;
                leaf.vel = Vector3(0.0f, 0.0f, 0.0f);
                leaf.state = 2;
            }
        }
        else
        {
            if (leaf.pos.z() <= WATER_LEVEL + 0.12f)
                leaf.pos.x() += 3.0f * dt;

            leaf.timer -= dt;
            if (leaf.timer <= 0.0f)
            {
                activeLeaves[i] = activeLeaves.back();
                activeLeaves.pop_back();
                continue;
            }
        }

        if (distPlayerSq <= RENDER_RADIUS_SQ)
        {
            float spin = (leaf.state == 2) ? leaf.phase : (leaf.phase + elapsedTime * (leaf.kind == 1 ? 3.2f : 1.5f));
            float pitch = (leaf.state == 2) ? 0.03f : (0.45f * static_cast<float>(sin(elapsedTime * 2.6f + leaf.phase)));

            Vector3 fwd = Vector3(cos(spin), sin(spin), pitch).normalize();
            Vector3 side(-sin(spin), cos(spin), 0.0f);
            Vector3 up(0.0f, 0.0f, 1.0f);

            float leafScale = (leaf.kind == 1) ? 1.0f : LEAF_SIZE_SCALAR;
            float len  = leaf.size * leafScale * (leaf.kind == 1 ? 1.85f : 1.35f);
            float wid  = leaf.size * leafScale * (leaf.kind == 1 ? 0.16f : 0.80f);
            float fold = (leaf.kind == 1) ? 0.06f : (wid * 0.24f);

            Vector3 pBase  = leaf.pos - fwd * (len * 0.45f);
            Vector3 pMid   = leaf.pos;
            Vector3 pTip   = leaf.pos + fwd * (len * 0.55f);
            Vector3 pLeft  = leaf.pos - side * (wid * 0.5f) + up * fold;
            Vector3 pRight = leaf.pos + side * (wid * 0.5f) + up * fold;

            Vector3 nL = (up - side * 0.35f).normalize();
            Vector3 nR = (up + side * 0.35f).normalize();
            Vector3 midCol = leaf.stemColor * 0.45f + leaf.tipColor * 0.55f;

            leafRenderPos.push_back(pBase);  leafRenderNorm.push_back(nL); leafRenderColor.push_back(leaf.stemColor);
            leafRenderPos.push_back(pMid);   leafRenderNorm.push_back(nL); leafRenderColor.push_back(midCol);
            leafRenderPos.push_back(pLeft);  leafRenderNorm.push_back(nL); leafRenderColor.push_back(midCol);

            leafRenderPos.push_back(pMid);   leafRenderNorm.push_back(nL); leafRenderColor.push_back(midCol);
            leafRenderPos.push_back(pTip);   leafRenderNorm.push_back(nL); leafRenderColor.push_back(leaf.tipColor);
            leafRenderPos.push_back(pLeft);  leafRenderNorm.push_back(nL); leafRenderColor.push_back(midCol);

            leafRenderPos.push_back(pBase);  leafRenderNorm.push_back(nR); leafRenderColor.push_back(leaf.stemColor);
            leafRenderPos.push_back(pRight); leafRenderNorm.push_back(nR); leafRenderColor.push_back(midCol);
            leafRenderPos.push_back(pMid);   leafRenderNorm.push_back(nR); leafRenderColor.push_back(midCol);

            leafRenderPos.push_back(pMid);   leafRenderNorm.push_back(nR); leafRenderColor.push_back(midCol);
            leafRenderPos.push_back(pRight); leafRenderNorm.push_back(nR); leafRenderColor.push_back(midCol);
            leafRenderPos.push_back(pTip);   leafRenderNorm.push_back(nR); leafRenderColor.push_back(leaf.tipColor);
        }

        ++i;
    }

    if (leafRenderPos.empty())
        return;

    size_t byteSize = leafRenderPos.size() * 3 * sizeof(float);

    glBindBuffer(GL_ARRAY_BUFFER, leafPosVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, byteSize, &leafRenderPos[0]);

    glBindBuffer(GL_ARRAY_BUFFER, leafNormVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, byteSize, &leafRenderNorm[0]);

    glBindBuffer(GL_ARRAY_BUFFER, leafColorVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, byteSize, &leafRenderColor[0]);
}

// teken alle vallende blaadjes op het scherm
void Scene::renderLeaves(GLuint prog)
{
    if (leafRenderPos.empty())
        return;

    glUniform1i(glGetUniformLocation(prog, "is_terrain"), 0);
    glUniform1i(glGetUniformLocation(prog, "is_unlit"), 0);
    glUniform1i(glGetUniformLocation(prog, "use_vertex_color"), 1);
    glUniform3f(glGetUniformLocation(prog, "model_offset"), 0.0f, 0.0f, 0.0f);
    glUniform3f(glGetUniformLocation(prog, "object_color"), 1.0f, 1.0f, 1.0f);

    GLint posLoc  = glGetAttribLocation(prog, "in_position");
    GLint normLoc = glGetAttribLocation(prog, "in_normal");
    GLint colLoc  = glGetAttribLocation(prog, "in_color");

    if (posLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, leafPosVBO);
        glEnableVertexAttribArray(posLoc);
        glVertexAttribPointer(posLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    if (normLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, leafNormVBO);
        glEnableVertexAttribArray(normLoc);
        glVertexAttribPointer(normLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    if (colLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, leafColorVBO);
        glEnableVertexAttribArray(colLoc);
        glVertexAttribPointer(colLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(leafRenderPos.size()));

    if (posLoc >= 0)  glDisableVertexAttribArray(posLoc);
    if (normLoc >= 0) glDisableVertexAttribArray(normLoc);
    if (colLoc >= 0)  glDisableVertexAttribArray(colLoc);
}

/* teken fps teller rechts boven in de hoek */
void Scene::renderFPSCounter()
{
    glUseProgram(0);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0, static_cast<double>(width), static_cast<double>(height), 0.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    std::string fpsStr = std::to_string(std::clamp(currentFPS, 0, 999));
    float digitW = 12.0f;
    float digitH = 20.0f;
    float thick  = 3.0f;
    float gap    = 6.0f;

    float labelWidth  = (digitW * 3.0f) + 12.0f;
    float digitsWidth = static_cast<float>(fpsStr.size()) * (digitW + gap);
    float boxW = labelWidth + 14.0f + digitsWidth + 16.0f;
    float boxH = 34.0f;
    float boxX = static_cast<float>(width) - boxW - 16.0f;
    float boxY = 16.0f;

    glBegin(GL_QUADS);
    glColor4f(0.05f, 0.08f, 0.10f, 0.72f);
    glVertex2f(boxX, boxY);
    glVertex2f(boxX + boxW, boxY);
    glVertex2f(boxX + boxW, boxY + boxH);
    glVertex2f(boxX, boxY + boxH);

    glColor4f(0.35f, 0.96f, 0.45f, 1.0f);
    float textY = boxY + 7.0f;
    drawFPSLabel(boxX + 10.0f, textY, digitW, digitH, thick);

    float cursorX = boxX + 10.0f + labelWidth + 14.0f;
    // loop door alle cijfers van de fps string
    for (char ch : fpsStr)
    {
        drawSevenSegDigit(ch - '0', cursorX, textY, digitW, digitH, thick);
        cursorX += digitW + gap;
    }
    glEnd();

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
}

// geef 3d positie van terrein vertex op grid
Vector3 Scene::getTerrainVertex(size_t x, size_t y) const
{
    const size_t stride = GRID_SIZE + 1;
    float worldX = -WORLD_HALF_SIZE + static_cast<float>(x) * TILE_SIZE;
    float worldY = WORLD_HALF_SIZE - static_cast<float>(y) * TILE_SIZE;
    return Vector3(worldX, worldY, heightfield[y * stride + x]);
}

/* bereken normal vector van terrein met buur vertices */
Vector3 Scene::getTerrainNormal(size_t x, size_t y) const
{
    const size_t stride = GRID_SIZE + 1;
    float dx, dy;

    if (x == 0)
        dx = (heightfield[y * stride + (x + 1)] - heightfield[y * stride + x]) / TILE_SIZE;
    else if (x == GRID_SIZE)
        dx = (heightfield[y * stride + x] - heightfield[y * stride + (x - 1)]) / TILE_SIZE;
    else
        dx = (heightfield[y * stride + (x + 1)] - heightfield[y * stride + (x - 1)]) / (2.0f * TILE_SIZE);

    if (y == 0)
        dy = (heightfield[(y + 1) * stride + x] - heightfield[y * stride + x]) / TILE_SIZE;
    else if (y == GRID_SIZE)
        dy = (heightfield[y * stride + x] - heightfield[(y - 1) * stride + x]) / TILE_SIZE;
    else
        dy = (heightfield[(y + 1) * stride + x] - heightfield[(y - 1) * stride + x]) / (2.0f * TILE_SIZE);

    float invLen = 1.0f / sqrt(dx * dx + dy * dy + 1.0f);
    return Vector3(-dx * invLen, dy * invLen, 1.0f * invLen);
}

// interpoleer terrein hoogte op elke wereld positie
float Scene::getTerrainHeightAt(float worldX, float worldY) const
{
    if (heightfield.empty())
        return 0.0f;

    const size_t stride = GRID_SIZE + 1;
    float gx = std::clamp((worldX + WORLD_HALF_SIZE) / TILE_SIZE, 0.0f, static_cast<float>(GRID_SIZE));
    float gy = std::clamp((WORLD_HALF_SIZE - worldY) / TILE_SIZE, 0.0f, static_cast<float>(GRID_SIZE));

    size_t x0 = static_cast<size_t>(gx);
    size_t y0 = static_cast<size_t>(gy);
    size_t x1 = std::min(x0 + 1, static_cast<size_t>(GRID_SIZE));
    size_t y1 = std::min(y0 + 1, static_cast<size_t>(GRID_SIZE));

    float tx = gx - static_cast<float>(x0);
    float ty = gy - static_cast<float>(y0);

    float h00 = heightfield[y0 * stride + x0];
    float h10 = heightfield[y0 * stride + x1];
    float h01 = heightfield[y1 * stride + x0];
    float h11 = heightfield[y1 * stride + x1];

    float h0 = h00 * (1.0f - tx) + h10 * tx;
    float h1 = h01 * (1.0f - tx) + h11 * tx;
    return h0 * (1.0f - ty) + h1 * ty;
}

/* update zijtakken op de stam alleen als speler dichtbij is */
void Scene::updateInteractiveBranches(float dt)
{
    if (interactiveBranches.empty())
        return;

    const float STIFFNESS = 28.0f;
    const float DAMPING   = 5.2f;
    const float PUSH_RAD  = 4.6f;
    const float RENDER_SQ = 120.0f * 120.0f;

    branchRenderPos.clear();
    branchRenderNorm.clear();
    branchRenderColor.clear();

    Vector3 barkCol(0.30f, 0.19f, 0.10f);
    Vector3 leafStem(0.09f, 0.27f, 0.06f);
    Vector3 leafTip(0.22f, 0.52f, 0.11f);

    Vector3 lookDir(cosf(cameraPitch) * cosf(cameraYaw), cosf(cameraPitch) * sinf(cameraYaw), sinf(cameraPitch));

    /* loop door alle zijtakken en check afstand en buiging */
    for (size_t i = 0; i < interactiveBranches.size(); ++i)
    {
        InteractiveBranch& br = interactiveBranches[i];

        if (br.broken)
        {
            br.breakTimer -= dt;
            if (br.breakTimer <= 0.0f)
            {
                br.broken = false;
                br.bendX = 0.0f;
                br.bendY = 0.0f;
                br.velX  = 0.0f;
                br.velY  = 0.0f;
            }
            continue;
        }

        float dxPlayer = br.basePos.x() - viewpoint.x();
        float dyPlayer = br.basePos.y() - viewpoint.y();
        float distSq = dxPlayer * dxPlayer + dyPlayer * dyPlayer;
        if (distSq > RENDER_SQ)
            continue;

        Vector3 curDir = (br.restDir + Vector3(br.bendX, br.bendY, 0.0f)).normalize();
        Vector3 midPos = br.basePos + curDir * (br.length * 0.55f);
        Vector3 tipPos = br.basePos + curDir * br.length;

        float playerFeetZ = viewpoint.z() - currentEyeHeight;
        float playerHeadZ = viewpoint.z() + 0.8f;

        bool hitByBody = false;
        if (tipPos.z() >= playerFeetZ && tipPos.z() <= playerHeadZ)
        {
            float px = midPos.x() - viewpoint.x();
            float py = midPos.y() - viewpoint.y();
            float dSq = px * px + py * py;
            if (dSq < PUSH_RAD * PUSH_RAD)
            {
                float d = sqrtf(std::max(dSq, 0.01f));
                float force = (PUSH_RAD - d) * 32.0f;
                br.velX += (px / d) * force * dt;
                br.velY += (py / d) * force * dt;
                hitByBody = true;
            }
        }

        bool hitBySword = false;
        if (hasSword && swordSwingTimer > 0.16f && swordSwingTimer < 0.28f)
        {
            Vector3 toBranch = midPos - viewpoint;
            float fwdDist = toBranch.x() * lookDir.x() + toBranch.y() * lookDir.y() + toBranch.z() * lookDir.z();
            if (fwdDist > 0.5f && fwdDist < 7.5f)
            {
                Vector3 closest = viewpoint + lookDir * fwdDist;
                Vector3 diff = midPos - closest;
                if (diff.x() * diff.x() + diff.y() * diff.y() + diff.z() * diff.z() < 3.2f * 3.2f)
                    hitBySword = true;
            }
        }

        float breezeX = 0.06f * sinf(elapsedTime * 1.9f + br.basePos.x() * 0.1f);
        float breezeY = 0.06f * cosf(elapsedTime * 1.6f + br.basePos.y() * 0.1f);

        float accX = -STIFFNESS * (br.bendX - breezeX) - DAMPING * br.velX;
        float accY = -STIFFNESS * (br.bendY - breezeY) - DAMPING * br.velY;

        br.velX += accX * dt;
        br.velY += accY * dt;
        br.bendX = std::clamp(br.bendX + br.velX * dt, -1.35f, 1.35f);
        br.bendY = std::clamp(br.bendY + br.velY * dt, -1.35f, 1.35f);

        float bendMagSq = br.bendX * br.bendX + br.bendY * br.bendY;
        if (hitBySword || (hitByBody && bendMagSq > 0.52f))
        {
            br.broken = true;
            br.breakTimer = 18.0f;

            // laat takje en blaadjes vallen als de tak afbreekt
            for (int p = 0; p < 4 && activeLeaves.size() < MAX_ACTIVE_LEAVES; ++p)
            {
                bool isStick = (p == 0);
                LeafParticle lp;
                lp.pos = (p == 0) ? midPos : tipPos;
                lp.vel = Vector3((randLeaf01(leafRngState) - 0.5f) * 5.0f,
                                 (randLeaf01(leafRngState) - 0.5f) * 5.0f,
                                 1.5f + randLeaf01(leafRngState) * 2.0f);
                lp.normal = Vector3(0.0f, 0.0f, 1.0f);
                lp.kind = isStick ? 1 : 0;
                lp.stemColor = isStick ? barkCol : leafStem;
                lp.tipColor  = isStick ? Vector3(0.38f, 0.24f, 0.13f) : leafTip;
                lp.size = isStick ? 1.8f : 1.05f;
                lp.phase = randLeaf01(leafRngState) * 6.28318f;
                lp.state = 1;
                lp.vanishMidAir = false;
                lp.timer = 20.0f;
                activeLeaves.push_back(lp);
            }
            continue;
        }

        Vector3 dir1 = (br.restDir + Vector3(br.bendX * 0.45f, br.bendY * 0.45f, 0.0f)).normalize();
        Vector3 dir2 = (br.restDir + Vector3(br.bendX, br.bendY, -0.12f)).normalize();
        Vector3 pMid = br.basePos + dir1 * (br.length * 0.5f);
        Vector3 pTip = pMid + dir2 * (br.length * 0.5f);

        Vector3 side(-dir2.y(), dir2.x(), 0.0f);
        if (side.x() * side.x() + side.y() * side.y() < 0.0001f)
            side = Vector3(1.0f, 0.0f, 0.0f);
        side = side.normalize();
        Vector3 up(0.0f, 0.0f, 1.0f);

        float r0 = br.radius;
        float r1 = br.radius * 0.55f;

        branchRenderPos.push_back(br.basePos - side * r0); branchRenderNorm.push_back(up); branchRenderColor.push_back(barkCol);
        branchRenderPos.push_back(br.basePos + side * r0); branchRenderNorm.push_back(up); branchRenderColor.push_back(barkCol);
        branchRenderPos.push_back(pMid + side * r1);       branchRenderNorm.push_back(up); branchRenderColor.push_back(barkCol);

        branchRenderPos.push_back(pMid + side * r1);       branchRenderNorm.push_back(up); branchRenderColor.push_back(barkCol);
        branchRenderPos.push_back(pMid - side * r1);       branchRenderNorm.push_back(up); branchRenderColor.push_back(barkCol);
        branchRenderPos.push_back(br.basePos - side * r0); branchRenderNorm.push_back(up); branchRenderColor.push_back(barkCol);

        branchRenderPos.push_back(pMid - side * r1);       branchRenderNorm.push_back(up); branchRenderColor.push_back(barkCol);
        branchRenderPos.push_back(pMid + side * r1);       branchRenderNorm.push_back(up); branchRenderColor.push_back(barkCol);
        branchRenderPos.push_back(pTip);                   branchRenderNorm.push_back(up); branchRenderColor.push_back(barkCol);

        float leafLen = 2.2f * 2.0f;
        float leafWid = 1.45f * 2.0f;
        Vector3 lBase  = pTip - dir2 * 0.5f;
        Vector3 lTip   = pTip + dir2 * leafLen;
        Vector3 lLeft  = pTip + dir2 * (leafLen * 0.45f) - side * leafWid + up * 0.30f;
        Vector3 lRight = pTip + dir2 * (leafLen * 0.45f) + side * leafWid + up * 0.30f;

        branchRenderPos.push_back(lBase);  branchRenderNorm.push_back(up); branchRenderColor.push_back(leafStem);
        branchRenderPos.push_back(lRight); branchRenderNorm.push_back(up); branchRenderColor.push_back(leafTip);
        branchRenderPos.push_back(lTip);   branchRenderNorm.push_back(up); branchRenderColor.push_back(leafTip);

        branchRenderPos.push_back(lBase);  branchRenderNorm.push_back(up); branchRenderColor.push_back(leafStem);
        branchRenderPos.push_back(lTip);   branchRenderNorm.push_back(up); branchRenderColor.push_back(leafTip);
        branchRenderPos.push_back(lLeft);  branchRenderNorm.push_back(up); branchRenderColor.push_back(leafTip);

        Vector3 lTop2 = pTip + dir2 * (leafLen * 0.45f) + up * (leafWid * 0.85f);
        Vector3 lBot2 = pTip + dir2 * (leafLen * 0.45f) - up * (leafWid * 0.65f);

        branchRenderPos.push_back(lBase); branchRenderNorm.push_back(side); branchRenderColor.push_back(leafStem);
        branchRenderPos.push_back(lTop2); branchRenderNorm.push_back(side); branchRenderColor.push_back(leafTip);
        branchRenderPos.push_back(lTip);  branchRenderNorm.push_back(side); branchRenderColor.push_back(leafTip);

        branchRenderPos.push_back(lBase); branchRenderNorm.push_back(side); branchRenderColor.push_back(leafStem);
        branchRenderPos.push_back(lTip);  branchRenderNorm.push_back(side); branchRenderColor.push_back(leafTip);
        branchRenderPos.push_back(lBot2); branchRenderNorm.push_back(side); branchRenderColor.push_back(leafTip);
    }

    if (branchRenderPos.empty())
        return;

    size_t byteSize = branchRenderPos.size() * 3 * sizeof(float);
    glBindBuffer(GL_ARRAY_BUFFER, branchPosVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, byteSize, &branchRenderPos[0]);

    glBindBuffer(GL_ARRAY_BUFFER, branchNormVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, byteSize, &branchRenderNorm[0]);

    glBindBuffer(GL_ARRAY_BUFFER, branchColorVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, byteSize, &branchRenderColor[0]);
}

// teken alle zichtbare interactieve zijtakken
void Scene::renderInteractiveBranches(GLuint prog)
{
    if (branchRenderPos.empty())
        return;

    glUniform1i(glGetUniformLocation(prog, "is_terrain"), 0);
    glUniform1i(glGetUniformLocation(prog, "is_unlit"), 0);
    glUniform1i(glGetUniformLocation(prog, "use_vertex_color"), 1);
    glUniform3f(glGetUniformLocation(prog, "model_offset"), 0.0f, 0.0f, 0.0f);
    glUniform3f(glGetUniformLocation(prog, "object_color"), 1.0f, 1.0f, 1.0f);

    GLint posLoc  = glGetAttribLocation(prog, "in_position");
    GLint normLoc = glGetAttribLocation(prog, "in_normal");
    GLint colLoc  = glGetAttribLocation(prog, "in_color");

    if (posLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, branchPosVBO);
        glEnableVertexAttribArray(posLoc);
        glVertexAttribPointer(posLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    if (normLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, branchNormVBO);
        glEnableVertexAttribArray(normLoc);
        glVertexAttribPointer(normLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    if (colLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, branchColorVBO);
        glEnableVertexAttribArray(colLoc);
        glVertexAttribPointer(colLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(branchRenderPos.size()));

    if (posLoc >= 0)  glDisableVertexAttribArray(posLoc);
    if (normLoc >= 0) glDisableVertexAttribArray(normLoc);
    if (colLoc >= 0)  glDisableVertexAttribArray(colLoc);
}

/* projecteer schaduwen van bomen en blaadjes op de grond */
void Scene::updateGroundShadows()
{
    groundShadowPos.clear();
    groundShadowColor.clear();

    Vector3 sunDir = (sunPosition - viewpoint).normalize();
    if (sunDir.z() <= 0.04f)
        return;

    float invSunZ = 1.0f / std::max(sunDir.z(), 0.24f);
    float sDirX = -sunDir.x() * invSunZ;
    float sDirY = -sunDir.y() * invSunZ;
    float sLen  = sqrtf(sDirX * sDirX + sDirY * sDirY);
    float perpX = (sLen > 0.001f) ? (-sDirY / sLen) : 1.0f;
    float perpY = (sLen > 0.001f) ? ( sDirX / sLen) : 0.0f;

    const float SHADOW_DIST_SQ = 145.0f * 145.0f;

    // voeg schaduw driehoek met alpha fade toe
    auto pushShadowTri = [&](const Vector3& a, float alphaA,
                             const Vector3& b, float alphaB,
                             const Vector3& c, float alphaC)
    {
        if (groundShadowPos.size() + 3 > MAX_GROUND_SHADOW_VERTS)
            return;
        groundShadowPos.push_back(a); groundShadowColor.push_back(Vector3(alphaA, 0.0f, 0.0f));
        groundShadowPos.push_back(b); groundShadowColor.push_back(Vector3(alphaB, 0.0f, 0.0f));
        groundShadowPos.push_back(c); groundShadowColor.push_back(Vector3(alphaC, 0.0f, 0.0f));
    };

    /* maak ronde bladerdak schaduw op terrein */
    auto pushCanopyDisc = [&](float cx, float cy, float rad, float centerAlpha)
    {
        float cz = computeProceduralHeight(cx, cy) + 0.09f;
        if (cz < WATER_LEVEL) return;
        Vector3 center(cx, cy, cz);
        const int SEG = 6;
        for (int k = 0; k < SEG; ++k)
        {
            float a0 = (6.283185f * k) / SEG;
            float a1 = (6.283185f * (k + 1)) / SEG;
            float x0 = cx + cosf(a0) * rad;
            float y0 = cy + sinf(a0) * rad;
            float x1 = cx + cosf(a1) * rad;
            float y1 = cy + sinf(a1) * rad;
            Vector3 p0(x0, y0, computeProceduralHeight(x0, y0) + 0.09f);
            Vector3 p1(x1, y1, computeProceduralHeight(x1, y1) + 0.09f);
            pushShadowTri(center, centerAlpha, p0, 0.0f, p1, 0.0f);
        }
    };

    /* loop door bomen dichtbij en bereken stam en kroon schaduw */
    for (size_t i = 0; i < treeCollider.size(); ++i)
    {
        const TreeCollider& tr = treeCollider[i];
        float dx = tr.basePos.x() - viewpoint.x();
        float dy = tr.basePos.y() - viewpoint.y();
        if (dx * dx + dy * dy > SHADOW_DIST_SQ)
            continue;

        float trunkReach = tr.isCut ? tr.cutHeight : (tr.height * 0.62f);
        float tipX = tr.basePos.x() + sDirX * trunkReach;
        float tipY = tr.basePos.y() + sDirY * trunkReach;

        float spread   = trunkReach * 0.055f;
        float coreBase = tr.radius * 0.75f;
        float coreTip  = std::max(tr.radius * 0.25f, 0.12f);
        float outBase  = tr.radius * 1.45f;
        float outTip   = tr.radius * 1.10f + spread;

        // hulpfunctie voor punt net boven de grond
        auto groundPt = [&](float wx, float wy) {
            return Vector3(wx, wy, computeProceduralHeight(wx, wy) + 0.08f);
        };

        Vector3 bOutL  = groundPt(tr.basePos.x() - perpX * outBase,  tr.basePos.y() - perpY * outBase);
        Vector3 bCoreL = groundPt(tr.basePos.x() - perpX * coreBase, tr.basePos.y() - perpY * coreBase);
        Vector3 bCoreR = groundPt(tr.basePos.x() + perpX * coreBase, tr.basePos.y() + perpY * coreBase);
        Vector3 bOutR  = groundPt(tr.basePos.x() + perpX * outBase,  tr.basePos.y() + perpY * outBase);

        Vector3 tOutL  = groundPt(tipX - perpX * outTip,  tipY - perpY * outTip);
        Vector3 tCoreL = groundPt(tipX - perpX * coreTip, tipY - perpY * coreTip);
        Vector3 tCoreR = groundPt(tipX + perpX * coreTip, tipY + perpY * coreTip);
        Vector3 tOutR  = groundPt(tipX + perpX * outTip,  tipY + perpY * outTip);

        pushShadowTri(bOutL, 0.0f, bCoreL, 0.44f, tCoreL, 0.24f);
        pushShadowTri(tCoreL, 0.24f, tOutL, 0.0f, bOutL, 0.0f);
        pushShadowTri(bCoreL, 0.44f, bCoreR, 0.44f, tCoreR, 0.24f);
        pushShadowTri(tCoreR, 0.24f, tCoreL, 0.24f, bCoreL, 0.44f);
        pushShadowTri(bCoreR, 0.44f, bOutR, 0.0f, tOutR, 0.0f);
        pushShadowTri(tOutR, 0.0f, tCoreR, 0.24f, bCoreR, 0.44f);

        if (!tr.isCut) {
            float swayX = 0.45f * sinf(elapsedTime * 1.4f + tr.basePos.x() * 0.1f);
            float swayY = 0.45f * cosf(elapsedTime * 1.2f + tr.basePos.y() * 0.1f);
            float cX = tr.basePos.x() + sDirX * (tr.height * 0.68f) + swayX;
            float cY = tr.basePos.y() + sDirY * (tr.height * 0.68f) + swayY;
            float cRad = tr.scale * 6.6f;

            pushCanopyDisc(cX, cY, cRad, 0.42f);
            pushCanopyDisc(cX + perpX * (cRad * 0.52f), cY + perpY * (cRad * 0.52f), cRad * 0.72f, 0.30f);
            pushCanopyDisc(cX - perpX * (cRad * 0.52f), cY - perpY * (cRad * 0.52f), cRad * 0.72f, 0.30f);
        }
    }

    /* loop door vallende blaadjes en maak kleine schaduw op de grond */
    for (size_t i = 0; i < activeLeaves.size(); ++i)
    {
        const LeafParticle& lf = activeLeaves[i];
        if (lf.state != 1)
            continue;

        float dx = lf.pos.x() - viewpoint.x();
        float dy = lf.pos.y() - viewpoint.y();
        if (dx * dx + dy * dy > 80.0f * 80.0f)
            continue;

        float groundZ = computeProceduralHeight(lf.pos.x(), lf.pos.y());
        if (groundZ < WATER_LEVEL)
            continue;

        float hAbove = std::max(lf.pos.z() - groundZ, 0.0f);
        if (hAbove > 18.0f)
            continue;

        float sx = lf.pos.x() + sDirX * hAbove;
        float sy = lf.pos.y() + sDirY * hAbove;
        float sz = computeProceduralHeight(sx, sy) + 0.06f;

        float proximity = 1.0f - (hAbove / 18.0f);
        float alpha = 0.14f + 0.32f * proximity;
        float r = lf.size * (0.55f + 0.25f * (1.0f - proximity));

        Vector3 c(sx, sy, sz);
        Vector3 p0(sx - r, sy - r, sz);
        Vector3 p1(sx + r, sy - r, sz);
        Vector3 p2(sx + r, sy + r, sz);
        Vector3 p3(sx - r, sy + r, sz);

        pushShadowTri(c, alpha, p0, 0.0f, p1, 0.0f);
        pushShadowTri(c, alpha, p1, 0.0f, p2, 0.0f);
        pushShadowTri(c, alpha, p2, 0.0f, p3, 0.0f);
        pushShadowTri(c, alpha, p3, 0.0f, p0, 0.0f);
    }

    if (groundShadowPos.empty())
        return;

    size_t byteSize = groundShadowPos.size() * 3 * sizeof(float);
    glBindBuffer(GL_ARRAY_BUFFER, groundShadowPosVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, byteSize, &groundShadowPos[0]);

    glBindBuffer(GL_ARRAY_BUFFER, groundShadowColorVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, byteSize, &groundShadowColor[0]);
}

// teken alle grond schaduwen met alpha blending
void Scene::renderGroundShadows(GLuint prog)
{
    if (groundShadowPos.empty())
        return;

    glUniform1i(glGetUniformLocation(prog, "is_shadow"), 1);
    glUniform1i(glGetUniformLocation(prog, "is_terrain"), 0);
    glUniform1i(glGetUniformLocation(prog, "is_unlit"), 0);
    glUniform1i(glGetUniformLocation(prog, "use_vertex_color"), 1);
    glUniform3f(glGetUniformLocation(prog, "model_offset"), 0.0f, 0.0f, 0.0f);
    glUniform3f(glGetUniformLocation(prog, "object_color"), 1.0f, 1.0f, 1.0f);

    GLint posLoc  = glGetAttribLocation(prog, "in_position");
    GLint normLoc = glGetAttribLocation(prog, "in_normal");
    GLint colLoc  = glGetAttribLocation(prog, "in_color");

    if (normLoc >= 0)
        glDisableVertexAttribArray(normLoc);

    if (posLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, groundShadowPosVBO);
        glEnableVertexAttribArray(posLoc);
        glVertexAttribPointer(posLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    if (colLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, groundShadowColorVBO);
        glEnableVertexAttribArray(colLoc);
        glVertexAttribPointer(colLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(groundShadowPos.size()));

    if (posLoc >= 0) glDisableVertexAttribArray(posLoc);
    if (colLoc >= 0) glDisableVertexAttribArray(colLoc);

    glUniform1i(glGetUniformLocation(prog, "is_shadow"), 0);
}

/* hak boom door op raakhoogte en maak stronk en vallend deel */
void Scene::sliceTreeAtHeight(size_t treeIdx, float hitWorldZ, const Vector3& slashDir)
{
    TreeCollider& tr = treeCollider[treeIdx];
    if (tr.isCut)
        return;

    tr.isCut = true;
    float cutHeight = std::clamp(hitWorldZ - tr.basePos.z(), 1.2f, tr.height * 0.62f);
    tr.cutHeight = cutHeight;

    // haal originele boom weg uit static bos buffer
    for (size_t v = tr.startVert; v < tr.startVert + tr.vertCount && v < forestPositions.size(); ++v)
        forestPositions[v] = Vector3(0.0f, 0.0f, 0.0f);
    forestMesh.upload(forestPositions, forestNormals, forestColors);

    // zet zijtakken van deze boom uit
    for (size_t b = 0; b < interactiveBranches.size(); ++b)
    {
        if (interactiveBranches[b].treeIndex == static_cast<int>(treeIdx))
        {
            interactiveBranches[b].broken = true;
            interactiveBranches[b].breakTimer = 999999.0f;
        }
    }

    std::vector<Vector3> tmpPos, tmpNorm, tmpCol;
    std::vector<LeafNode> tmpLeaves;
    Mesh::appendTree(tmpPos, tmpNorm, tmpCol, tmpLeaves, Vector3(0.0f, 0.0f, 0.0f), tr.scale, tr.seed);

    FallingTree ft;
    ft.pivotPos    = tr.basePos + Vector3(0.0f, 0.0f, cutHeight);
    ft.trunkRadius = tr.radius * 0.85f;
    ft.fallYaw     = atan2f(slashDir.y(), slashDir.x());
    ft.tiltAngle   = 0.04f;
    ft.tiltVel     = 0.95f;
    ft.rollAngle   = 0.0f;
    ft.rollVel     = 0.0f;
    ft.lifeTimer   = 10.0f;

    /* splits alle driehoeken in onderkant stronk en bovenkant boom */
    for (size_t i = 0; i + 2 < tmpPos.size(); i += 3)
    {
        float avgZ = (tmpPos[i].z() + tmpPos[i + 1].z() + tmpPos[i + 2].z()) / 3.0f;
        if (avgZ <= cutHeight)
        {
            for (int k = 0; k < 3; ++k)
            {
                Vector3 p = tmpPos[i + k];
                if (p.z() > cutHeight) p.z() = cutHeight;
                stumpPos.push_back(tr.basePos + p);
                stumpNorm.push_back(tmpNorm[i + k]);
                stumpCol.push_back(tmpCol[i + k]);
            }
        }
        else
        {
            for (int k = 0; k < 3; ++k)
            {
                Vector3 p = tmpPos[i + k];
                if (p.z() < cutHeight) p.z() = cutHeight;
                ft.localPos.push_back(p - Vector3(0.0f, 0.0f, cutHeight));
                ft.localNorm.push_back(tmpNorm[i + k]);
                ft.localCol.push_back(tmpCol[i + k]);
            }
        }
    }

    Vector3 woodRingCol(0.76f, 0.58f, 0.34f);
    float capR = tr.radius * (1.0f - 0.35f * (cutHeight / tr.height));
    const int CAP_SEG = 10;
    // maak binnenkant hout cirkel op stronk en vallende boom
    for (int s = 0; s < CAP_SEG; ++s)
    {
        float a0 = (6.283185f * s) / CAP_SEG;
        float a1 = (6.283185f * (s + 1)) / CAP_SEG;
        Vector3 r0(cosf(a0) * capR, sinf(a0) * capR, 0.0f);
        Vector3 r1(cosf(a1) * capR, sinf(a1) * capR, 0.0f);

        stumpPos.push_back(ft.pivotPos);      stumpNorm.push_back(Vector3(0, 0, 1)); stumpCol.push_back(woodRingCol);
        stumpPos.push_back(ft.pivotPos + r0); stumpNorm.push_back(Vector3(0, 0, 1)); stumpCol.push_back(woodRingCol);
        stumpPos.push_back(ft.pivotPos + r1); stumpNorm.push_back(Vector3(0, 0, 1)); stumpCol.push_back(woodRingCol);

        ft.localPos.push_back(Vector3(0, 0, 0)); ft.localNorm.push_back(Vector3(0, 0, -1)); ft.localCol.push_back(woodRingCol);
        ft.localPos.push_back(r1);               ft.localNorm.push_back(Vector3(0, 0, -1)); ft.localCol.push_back(woodRingCol);
        ft.localPos.push_back(r0);               ft.localNorm.push_back(Vector3(0, 0, -1)); ft.localCol.push_back(woodRingCol);
    }

    /* spawn houtsnippers en blaadjes bij de zaagsnede */
    for (int p = 0; p < 12 && activeLeaves.size() < MAX_ACTIVE_LEAVES; ++p)
    {
        LeafParticle lp;
        lp.pos = ft.pivotPos + Vector3((randLeaf01(leafRngState) - 0.5f) * 1.6f,
                                       (randLeaf01(leafRngState) - 0.5f) * 1.6f,
                                       (randLeaf01(leafRngState) - 0.5f) * 1.2f);
        lp.vel = Vector3((randLeaf01(leafRngState) - 0.5f) * 7.0f,
                         (randLeaf01(leafRngState) - 0.5f) * 7.0f,
                         2.0f + randLeaf01(leafRngState) * 3.0f);
        lp.normal = Vector3(0, 0, 1);
        lp.kind = (p < 4) ? 1 : 0;
        lp.stemColor = (p < 4) ? woodRingCol : Vector3(0.12f, 0.30f, 0.06f);
        lp.tipColor  = (p < 4) ? Vector3(0.55f, 0.38f, 0.18f) : Vector3(0.28f, 0.55f, 0.12f);
        lp.size = (p < 4) ? 1.1f : 0.95f;
        lp.phase = randLeaf01(leafRngState) * 6.28318f;
        lp.state = 1;
        lp.vanishMidAir = false;
        lp.timer = 14.0f;
        activeLeaves.push_back(lp);
    }

    stumpDirty = true;
    fallingTrees.push_back(std::move(ft));
}

// laat omgehakte bomen omvallen en op de grond blijven liggen
void Scene::updateCutTrees(float dt)
{
    if (stumpDirty && !stumpPos.empty())
    {
        if (stumpPosVBO == 0)
        {
            glGenBuffers(1, &stumpPosVBO);
            glGenBuffers(1, &stumpNormVBO);
            glGenBuffers(1, &stumpColVBO);
        }
        size_t bytes = stumpPos.size() * 3 * sizeof(float);
        glBindBuffer(GL_ARRAY_BUFFER, stumpPosVBO);
        glBufferData(GL_ARRAY_BUFFER, bytes, &stumpPos[0], GL_DYNAMIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER, stumpNormVBO);
        glBufferData(GL_ARRAY_BUFFER, bytes, &stumpNorm[0], GL_DYNAMIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER, stumpColVBO);
        glBufferData(GL_ARRAY_BUFFER, bytes, &stumpCol[0], GL_DYNAMIC_DRAW);
        stumpDirty = false;
    }

    fallingRenderPos.clear();
    fallingRenderNorm.clear();
    fallingRenderCol.clear();

    if (fallingTrees.empty())
        return;

    const float HALF_PI = 1.5707963f;

    /* loop door alle vallende bomen en bereken kanteling naar de grond */
    for (size_t i = 0; i < fallingTrees.size(); )
    {
        FallingTree& ft = fallingTrees[i];
        ft.lifeTimer -= dt;
        if (ft.lifeTimer <= 0.0f)
        {
            fallingTrees[i] = std::move(fallingTrees.back());
            fallingTrees.pop_back();
            continue;
        }

        float fx = cosf(ft.fallYaw);
        float fy = sinf(ft.fallYaw);
        float px = -fy;
        float py = fx;

        float hBase = computeProceduralHeight(ft.pivotPos.x(), ft.pivotPos.y());
        float hDown = computeProceduralHeight(ft.pivotPos.x() + fx * 8.0f, ft.pivotPos.y() + fy * 8.0f);
        float slopeAngle = atan2f(hDown - hBase, 8.0f);
        float restTilt = std::clamp(HALF_PI - slopeAngle, 1.15f, 1.95f);

        if (ft.tiltAngle < restTilt)
        {
            ft.tiltVel += 4.6f * sinf(std::max(ft.tiltAngle, 0.18f)) * dt;
            ft.tiltAngle += ft.tiltVel * dt;
            if (ft.tiltAngle >= restTilt)
            {
                ft.tiltAngle = restTilt;
                ft.tiltVel = 0.0f;
            }
        }

        float fallFrac = std::clamp(ft.tiltAngle / restTilt, 0.0f, 1.0f);
        float groundZ = std::max(hBase, WATER_LEVEL - 0.35f) + ft.trunkRadius;
        float targetZ = ft.pivotPos.z() * (1.0f - fallFrac) + groundZ * fallFrac;
        ft.pivotPos.z() += (targetZ - ft.pivotPos.z()) * std::min(1.0f, 10.0f * dt);

        float shrink = std::clamp(ft.lifeTimer / 1.2f, 0.0f, 1.0f);
        float cT = cosf(ft.tiltAngle), sT = sinf(ft.tiltAngle);

        // draai positie van vallende boom vertex
        auto xformPos = [&](const Vector3& v) -> Vector3 {
            float rx = v.x() * shrink;
            float ry = v.y() * shrink;
            float rz = v.z() * shrink;

            float alongF = rx * fx + ry * fy;
            float alongP = rx * px + ry * py;

            float newF = alongF * cT + rz * sT;
            float newZ = -alongF * sT + rz * cT;

            return ft.pivotPos + Vector3(fx * newF + px * alongP, fy * newF + py * alongP, newZ);
        };

        // draai normal van vallende boom vertex
        auto xformNorm = [&](const Vector3& n) -> Vector3 {
            float alongF = n.x() * fx + n.y() * fy;
            float alongP = n.x() * px + n.y() * py;
            float newF = alongF * cT + n.z() * sT;
            float newZ = -alongF * sT + n.z() * cT;
            return Vector3(fx * newF + px * alongP, fy * newF + py * alongP, newZ);
        };

        for (size_t k = 0; k < ft.localPos.size(); ++k)
        {
            fallingRenderPos.push_back(xformPos(ft.localPos[k]));
            fallingRenderNorm.push_back(xformNorm(ft.localNorm[k]));
            fallingRenderCol.push_back(ft.localCol[k]);
        }

        ++i;
    }

    if (!fallingRenderPos.empty())
    {
        if (fallingPosVBO == 0)
        {
            glGenBuffers(1, &fallingPosVBO);
            glGenBuffers(1, &fallingNormVBO);
            glGenBuffers(1, &fallingColVBO);
        }
        size_t bytes = fallingRenderPos.size() * 3 * sizeof(float);
        glBindBuffer(GL_ARRAY_BUFFER, fallingPosVBO);
        glBufferData(GL_ARRAY_BUFFER, bytes, &fallingRenderPos[0], GL_DYNAMIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER, fallingNormVBO);
        glBufferData(GL_ARRAY_BUFFER, bytes, &fallingRenderNorm[0], GL_DYNAMIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER, fallingColVBO);
        glBufferData(GL_ARRAY_BUFFER, bytes, &fallingRenderCol[0], GL_DYNAMIC_DRAW);
    }
}

/* teken stronken en vallende bomen */
void Scene::renderCutTrees(GLuint prog)
{
    glUniform1i(glGetUniformLocation(prog, "is_terrain"), 0);
    glUniform1i(glGetUniformLocation(prog, "is_unlit"), 0);
    glUniform1i(glGetUniformLocation(prog, "use_vertex_color"), 1);
    glUniform3f(glGetUniformLocation(prog, "model_offset"), 0.0f, 0.0f, 0.0f);
    glUniform3f(glGetUniformLocation(prog, "object_color"), 1.0f, 1.0f, 1.0f);

    GLint posLoc  = glGetAttribLocation(prog, "in_position");
    GLint normLoc = glGetAttribLocation(prog, "in_normal");
    GLint colLoc  = glGetAttribLocation(prog, "in_color");

    if (!stumpPos.empty())
    {
        if (posLoc >= 0)  { glBindBuffer(GL_ARRAY_BUFFER, stumpPosVBO);  glEnableVertexAttribArray(posLoc);  glVertexAttribPointer(posLoc, 3, GL_FLOAT, GL_FALSE, 0, 0); }
        if (normLoc >= 0) { glBindBuffer(GL_ARRAY_BUFFER, stumpNormVBO); glEnableVertexAttribArray(normLoc); glVertexAttribPointer(normLoc, 3, GL_FLOAT, GL_FALSE, 0, 0); }
        if (colLoc >= 0)  { glBindBuffer(GL_ARRAY_BUFFER, stumpColVBO);  glEnableVertexAttribArray(colLoc);  glVertexAttribPointer(colLoc, 3, GL_FLOAT, GL_FALSE, 0, 0); }
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(stumpPos.size()));
    }

    if (!fallingRenderPos.empty())
    {
        if (posLoc >= 0)  { glBindBuffer(GL_ARRAY_BUFFER, fallingPosVBO);  glEnableVertexAttribArray(posLoc);  glVertexAttribPointer(posLoc, 3, GL_FLOAT, GL_FALSE, 0, 0); }
        if (normLoc >= 0) { glBindBuffer(GL_ARRAY_BUFFER, fallingNormVBO); glEnableVertexAttribArray(normLoc); glVertexAttribPointer(normLoc, 3, GL_FLOAT, GL_FALSE, 0, 0); }
        if (colLoc >= 0)  { glBindBuffer(GL_ARRAY_BUFFER, fallingColVBO);  glEnableVertexAttribArray(colLoc);  glVertexAttribPointer(colLoc, 3, GL_FLOAT, GL_FALSE, 0, 0); }
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(fallingRenderPos.size()));
    }

    if (posLoc >= 0)  glDisableVertexAttribArray(posLoc);
    if (normLoc >= 0) glDisableVertexAttribArray(normLoc);
    if (colLoc >= 0)  glDisableVertexAttribArray(colLoc);
}

/* teken tempel pedestal en zwaard in pedestal of in de hand */
void Scene::renderSwordAndPedestal(GLuint prog, const Matrix4& viewMat)
{
    glUniform1i(glGetUniformLocation(prog, "is_terrain"), 0);
    glUniform1i(glGetUniformLocation(prog, "is_unlit"), 0);
    glUniform1i(glGetUniformLocation(prog, "use_vertex_color"), 0);
    // 0 temple
    glUniform1i(glGetUniformLocation(prog, "use_vertex_color"), 1);
    templeMesh.setPosition(Vector3(0.0f, 0.0f, 0.0f));
    templeMesh.setColor(Vector3(1.0f, 1.0f, 1.0f));
    templeMesh.draw(prog);
    // stone pedestal op de tempelvloer
    glUniform1i(glGetUniformLocation(prog, "use_vertex_color"), 0);
    pedestalMesh.setPosition(pedestalPos + Vector3(0.0f, 0.0f, -0.10f));
    pedestalMesh.setColor(Vector3(0.46f, 0.49f, 0.52f));
    pedestalMesh.draw(prog);

    if (!hasSword || swordPickupAnimTimer > 0.0f)
    {
        float lift = 0.0f;
        float pulse = 0.88f + 0.12f * sinf(elapsedTime * 3.5f);
        if (swordPickupAnimTimer > 0.0f)
        {
            float t = 1.0f - (swordPickupAnimTimer / 2.4f);
            lift = (t * t) * 6.5f;
            pulse = 1.0f + 0.35f * sinf(t * 9.42f);
        }

        glUniform1i(glGetUniformLocation(prog, "use_vertex_color"), 1);
        pedestalSwordMesh.setPosition(pedestalPos + Vector3(0.0f, 0.0f, 1.65f * PEDESTAL_SIZE_SCALAR + lift));
        pedestalSwordMesh.setColor(Vector3(pulse, pulse, 1.0f));
        pedestalSwordMesh.draw(prog);
        return;
    }

    // first person zwaard in rechterhand
    float swingT = (swordSwingTimer > 0.0f) ? sinf((1.0f - swordSwingTimer / 0.34f) * 3.14159f) : 0.0f;
    float walkBob = 0.035f * sinf(elapsedTime * 7.0f);

    float pitchA = 0.28f - swingT * 1.15f;
    float yawA   = -0.22f + swingT * 1.35f;
    float cP = cosf(pitchA), sP = sinf(pitchA);
    float cY = cosf(yawA),   sY = sinf(yawA);

    Vector3 handPivot(0.55f - swingT * 0.95f, -0.45f + walkBob - swingT * 0.15f, -1.70f - swingT * 0.25f);

    /* zet lokale zwaard coordinaten om naar camera ruimte */
    auto toView = [&](float lx, float ly, float lz) -> Vector3 {
        float y1 = ly * cP - lz * sP;
        float z1 = ly * sP + lz * cP;
        float x2 = lx * cY + z1 * sY;
        float z2 = -lx * sY + z1 * cY;
        return handPivot + Vector3(x2, y1, z2);
    };

    std::vector<Vector3> sPos, sNorm, sCol;
    // voeg driehoek van het handzwaard toe
    auto pushTri = [&](const Vector3& a, const Vector3& b, const Vector3& c, const Vector3& col) {
        Vector3 n(0.3f, 0.7f, 0.6f);
        sPos.push_back(a); sNorm.push_back(n); sCol.push_back(col);
        sPos.push_back(b); sNorm.push_back(n); sCol.push_back(col);
        sPos.push_back(c); sNorm.push_back(n); sCol.push_back(col);
    };

    Vector3 bladeEdge(0.88f, 0.93f, 0.99f);
    Vector3 bladeCore(0.70f, 0.78f, 0.88f);
    Vector3 goldCol(0.92f, 0.74f, 0.22f);
    Vector3 gripCol(0.24f, 0.16f, 0.42f);

    Vector3 bBaseL = toView(-0.08f, 0.0f,  0.0f);
    Vector3 bBaseR = toView( 0.08f, 0.0f,  0.0f);
    Vector3 bBaseC = toView( 0.00f, 0.03f, 0.0f);
    Vector3 bMidL  = toView(-0.06f, 1.15f, -0.35f);
    Vector3 bMidR  = toView( 0.06f, 1.15f, -0.35f);
    Vector3 bMidC  = toView( 0.00f, 1.15f, -0.32f);
    Vector3 bTip   = toView( 0.00f, 1.65f, -0.52f);

    pushTri(bBaseL, bBaseC, bMidC, bladeCore);
    pushTri(bMidC,  bMidL,  bBaseL, bladeEdge);
    pushTri(bBaseC, bBaseR, bMidR, bladeEdge);
    pushTri(bMidR,  bMidC,  bBaseC, bladeCore);
    pushTri(bMidL,  bMidC,  bTip,  bladeEdge);
    pushTri(bMidC,  bMidR,  bTip,  bladeEdge);

    Vector3 gL0 = toView(-0.26f, -0.04f,  0.03f);
    Vector3 gR0 = toView( 0.26f, -0.04f,  0.03f);
    Vector3 gR1 = toView( 0.26f,  0.05f, -0.02f);
    Vector3 gL1 = toView(-0.26f,  0.05f, -0.02f);
    pushTri(gL0, gR0, gR1, goldCol);
    pushTri(gR1, gL1, gL0, goldCol);

    Vector3 hL0 = toView(-0.04f, -0.38f, 0.12f);
    Vector3 hR0 = toView( 0.04f, -0.38f, 0.12f);
    Vector3 hR1 = toView( 0.04f, -0.04f, 0.02f);
    Vector3 hL1 = toView(-0.04f, -0.04f, 0.02f);
    pushTri(hL0, hR0, hR1, gripCol);
    pushTri(hR1, hL1, hL0, gripCol);

    Matrix4 camView = Matrix4::lookAtMatrix(Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, -1.0f), Vector3(0.0f, 1.0f, 0.0f));
    glUniformMatrix4fv(glGetUniformLocation(prog, "matmodelview"), 1, GL_TRUE, camView.elements());
    glUniform1i(glGetUniformLocation(prog, "use_vertex_color"), 1);
    glUniform3f(glGetUniformLocation(prog, "model_offset"), 0.0f, 0.0f, 0.0f);
    glUniform3f(glGetUniformLocation(prog, "object_color"), 1.0f, 1.0f, 1.0f);

    size_t bytes = sPos.size() * 3 * sizeof(float);
    if (handSwordPosVBO == 0)
    {
        glGenBuffers(1, &handSwordPosVBO);
        glBindBuffer(GL_ARRAY_BUFFER, handSwordPosVBO);
        glBufferData(GL_ARRAY_BUFFER, 120 * 3 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

        glGenBuffers(1, &handSwordNormVBO);
        glBindBuffer(GL_ARRAY_BUFFER, handSwordNormVBO);
        glBufferData(GL_ARRAY_BUFFER, 120 * 3 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

        glGenBuffers(1, &handSwordColorVBO);
        glBindBuffer(GL_ARRAY_BUFFER, handSwordColorVBO);
        glBufferData(GL_ARRAY_BUFFER, 120 * 3 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
    }

    glBindBuffer(GL_ARRAY_BUFFER, handSwordPosVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, bytes, &sPos[0]);
    glBindBuffer(GL_ARRAY_BUFFER, handSwordNormVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, bytes, &sNorm[0]);
    glBindBuffer(GL_ARRAY_BUFFER, handSwordColorVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, bytes, &sCol[0]);

    GLint posLoc  = glGetAttribLocation(prog, "in_position");
    GLint normLoc = glGetAttribLocation(prog, "in_normal");
    GLint colLoc  = glGetAttribLocation(prog, "in_color");

    if (posLoc >= 0)  { glBindBuffer(GL_ARRAY_BUFFER, handSwordPosVBO);   glEnableVertexAttribArray(posLoc);  glVertexAttribPointer(posLoc, 3, GL_FLOAT, GL_FALSE, 0, 0); }
    if (normLoc >= 0) { glBindBuffer(GL_ARRAY_BUFFER, handSwordNormVBO);  glEnableVertexAttribArray(normLoc); glVertexAttribPointer(normLoc, 3, GL_FLOAT, GL_FALSE, 0, 0); }
    if (colLoc >= 0)  { glBindBuffer(GL_ARRAY_BUFFER, handSwordColorVBO); glEnableVertexAttribArray(colLoc);  glVertexAttribPointer(colLoc, 3, GL_FLOAT, GL_FALSE, 0, 0); }

    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(sPos.size()));

    if (posLoc >= 0)  glDisableVertexAttribArray(posLoc);
    if (normLoc >= 0) glDisableVertexAttribArray(normLoc);
    if (colLoc >= 0)  glDisableVertexAttribArray(colLoc);

    glUniformMatrix4fv(glGetUniformLocation(prog, "matmodelview"), 1, GL_TRUE, viewMat.elements());
}

/* bouw de tempel met platform treden pilaren en dak */
void Scene::buildTemple()
{
    float baseZ = getTerrainHeightAt(TEMPLE_CENTER_X, TEMPLE_CENTER_Y);
    templePlatformTopZ = baseZ + TEMPLE_PLATFORM_H;
    pedestalPos = Vector3(TEMPLE_CENTER_X, TEMPLE_CENTER_Y, templePlatformTopZ);

    std::vector<Vector3> tPos, tNorm, tCol;

    // maak stenen blok voor vloer treden en dak
    auto addBox = [&](float x0, float x1, float y0, float y1, float z0, float z1, const Vector3& col)
    {
        /* teken een zijde van het blok met schaduw tint */
        auto quad = [&](const Vector3& a, const Vector3& b, const Vector3& c, const Vector3& d, const Vector3& n, float shade)
        {
            Vector3 sc = col * shade;
            tPos.push_back(a); tNorm.push_back(n); tCol.push_back(sc);
            tPos.push_back(b); tNorm.push_back(n); tCol.push_back(sc);
            tPos.push_back(c); tNorm.push_back(n); tCol.push_back(sc);

            tPos.push_back(c); tNorm.push_back(n); tCol.push_back(sc);
            tPos.push_back(d); tNorm.push_back(n); tCol.push_back(sc);
            tPos.push_back(a); tNorm.push_back(n); tCol.push_back(sc);
        };

        quad(Vector3(x0, y0, z1), Vector3(x1, y0, z1), Vector3(x1, y1, z1), Vector3(x0, y1, z1), Vector3(0, 0, 1), 1.00f);
        quad(Vector3(x0, y1, z0), Vector3(x1, y1, z0), Vector3(x1, y0, z0), Vector3(x0, y0, z0), Vector3(0, 0, -1), 0.70f);
        quad(Vector3(x0, y1, z0), Vector3(x0, y0, z0), Vector3(x0, y0, z1), Vector3(x0, y1, z1), Vector3(-1, 0, 0), 0.90f);
        quad(Vector3(x1, y0, z0), Vector3(x1, y1, z0), Vector3(x1, y1, z1), Vector3(x1, y0, z1), Vector3(1, 0, 0), 0.88f);
        quad(Vector3(x0, y0, z0), Vector3(x1, y0, z0), Vector3(x1, y0, z1), Vector3(x0, y0, z1), Vector3(0, -1, 0), 0.94f);
        quad(Vector3(x1, y1, z0), Vector3(x0, y1, z0), Vector3(x0, y1, z1), Vector3(x1, y1, z1), Vector3(0, 1, 0), 0.84f);
    };

    /* bouw ronde pilaar voor de hoeken van de tempel */
    auto addCylinder = [&](float cx, float cy, float z0, float z1, float rad, int segs, const Vector3& col)
    {
        for (int s = 0; s < segs; ++s)
        {
            float a0 = (6.283185f * s) / segs;
            float a1 = (6.283185f * (s + 1)) / segs;
            float c0 = cosf(a0), s0 = sinf(a0);
            float c1 = cosf(a1), s1 = sinf(a1);

            Vector3 p00(cx + c0 * rad, cy + s0 * rad, z0);
            Vector3 p10(cx + c1 * rad, cy + s1 * rad, z0);
            Vector3 p11(cx + c1 * rad, cy + s1 * rad, z1);
            Vector3 p01(cx + c0 * rad, cy + s0 * rad, z1);
            Vector3 n0(c0, s0, 0.0f);
            Vector3 n1(c1, s1, 0.0f);

            tPos.push_back(p00); tNorm.push_back(n0); tCol.push_back(col);
            tPos.push_back(p10); tNorm.push_back(n1); tCol.push_back(col);
            tPos.push_back(p11); tNorm.push_back(n1); tCol.push_back(col);

            tPos.push_back(p11); tNorm.push_back(n1); tCol.push_back(col);
            tPos.push_back(p01); tNorm.push_back(n0); tCol.push_back(col);
            tPos.push_back(p00); tNorm.push_back(n0); tCol.push_back(col);
        }
    };

    Vector3 stoneLight(0.68f, 0.69f, 0.66f);
    Vector3 stoneMid(0.56f, 0.58f, 0.55f);
    Vector3 stoneDark(0.45f, 0.47f, 0.45f);
    Vector3 roofMoss(0.42f, 0.50f, 0.40f);

    float embedZ = baseZ - 1.6f * TEMPLE_SIZE_SCALAR;

    addBox(TEMPLE_CENTER_X - TEMPLE_PLATFORM_HALF, TEMPLE_CENTER_X + TEMPLE_PLATFORM_HALF,
           TEMPLE_CENTER_Y - TEMPLE_PLATFORM_HALF, TEMPLE_CENTER_Y + TEMPLE_PLATFORM_HALF,
           embedZ, templePlatformTopZ, stoneMid);

    // maak traptreden rondom alle vier kanten van de tempel
    for (int st = 0; st < TEMPLE_STEP_COUNT; ++st)
    {
        float stepHalf = TEMPLE_PLATFORM_HALF + (st + 1) * TEMPLE_STEP_DEPTH;
        float stepZ1   = baseZ + (TEMPLE_STEP_COUNT - st) * (TEMPLE_PLATFORM_H / static_cast<float>(TEMPLE_STEP_COUNT + 1));
        addBox(TEMPLE_CENTER_X - stepHalf, TEMPLE_CENTER_X + stepHalf,
               TEMPLE_CENTER_Y - stepHalf, TEMPLE_CENTER_Y + stepHalf,
               embedZ, stepZ1, (st % 2 == 0) ? stoneLight : stoneMid);
    }

    const float signs[4][2] = { {-1.0f, -1.0f}, {1.0f, -1.0f}, {1.0f, 1.0f}, {-1.0f, 1.0f} };
    float pillarTopZ = templePlatformTopZ + TEMPLE_PILLAR_H;
    float plinthHalf = 1.15f * TEMPLE_SIZE_SCALAR;
    float capHalf    = 1.25f * TEMPLE_SIZE_SCALAR;
    float capH       = 0.65f * TEMPLE_SIZE_SCALAR;

    /* plaats de vier pilaren op de hoeken */
    for (int p = 0; p < 4; ++p)
    {
        float px = TEMPLE_CENTER_X + signs[p][0] * TEMPLE_PILLAR_OFFSET;
        float py = TEMPLE_CENTER_Y + signs[p][1] * TEMPLE_PILLAR_OFFSET;

        addBox(px - plinthHalf, px + plinthHalf, py - plinthHalf, py + plinthHalf, templePlatformTopZ, templePlatformTopZ + capH, stoneDark);
        addCylinder(px, py, templePlatformTopZ + capH, pillarTopZ - capH, TEMPLE_PILLAR_RAD, 20, stoneLight);
        addBox(px - capHalf, px + capHalf, py - capHalf, py + capHalf, pillarTopZ - capH, pillarTopZ, stoneDark);
    }

    const float roofHalves[3]  = { 11.6f * TEMPLE_SIZE_SCALAR, 8.4f * TEMPLE_SIZE_SCALAR, 5.2f * TEMPLE_SIZE_SCALAR };
    const float roofHeights[3] = { 1.15f * TEMPLE_SIZE_SCALAR, 1.15f * TEMPLE_SIZE_SCALAR, 1.15f * TEMPLE_SIZE_SCALAR };
    const Vector3 roofCols[3]  = { stoneMid, stoneLight, roofMoss };

    float curRoofZ = pillarTopZ;
    // stapel drie dak lagen boven op de pilaren
    for (int r = 0; r < 3; ++r)
    {
        float h = roofHalves[r];
        addBox(TEMPLE_CENTER_X - h, TEMPLE_CENTER_X + h,
               TEMPLE_CENTER_Y - h, TEMPLE_CENTER_Y + h,
               curRoofZ, curRoofZ + roofHeights[r], roofCols[r]);
        curRoofZ += roofHeights[r];
    }

    templeMesh.setColor(Vector3(1.0f, 1.0f, 1.0f));
    templeMesh.upload(tPos, tNorm, tCol);
}

// teken het start menu met titel en play knop
void Scene::renderMenuScreen()
{
    glUseProgram(0);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0, static_cast<double>(width), static_cast<double>(height), 0.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    float W = static_cast<float>(width);
    float H = static_cast<float>(height);

    float btnW = 240.0f;
    float btnH = 64.0f;
    float btnX = (W - btnW) * 0.5f;
    float btnY = H * 0.56f;

    int mx = 0, my = 0;
    SDL_GetMouseState(&mx, &my);
    bool hovered = (mx >= btnX && mx <= btnX + btnW && my >= btnY && my <= btnY + btnH);

    glBegin(GL_QUADS);

    glColor4f(0.03f, 0.05f, 0.07f, 0.42f);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(W, 0.0f);
    glVertex2f(W, H);
    glVertex2f(0.0f, H);

    std::string title = "FOREST REALM";
    float tCharW = 28.0f, tCharH = 46.0f, tThick = 6.0f, tGap = 10.0f;
    float titleW = static_cast<float>(title.size()) * (tCharW + tGap) - tGap;
    float titleX = (W - titleW) * 0.5f;
    float titleY = H * 0.28f;

    glColor4f(0.05f, 0.09f, 0.08f, 0.76f);
    glVertex2f(titleX - 32.0f, titleY - 22.0f);
    glVertex2f(titleX + titleW + 32.0f, titleY - 22.0f);
    glVertex2f(titleX + titleW + 32.0f, titleY + tCharH + 22.0f);
    glVertex2f(titleX - 32.0f, titleY + tCharH + 22.0f);

    glColor4f(0.95f, 0.84f, 0.36f, 1.0f);
    drawMenuText(title, titleX, titleY, tCharW, tCharH, tThick, tGap);

    float pad = 4.0f;
    if (hovered)
        glColor4f(0.96f, 0.85f, 0.35f, 1.0f);
    else
        glColor4f(0.32f, 0.78f, 0.42f, 0.95f);
    glVertex2f(btnX - pad, btnY - pad);
    glVertex2f(btnX + btnW + pad, btnY - pad);
    glVertex2f(btnX + btnW + pad, btnY + btnH + pad);
    glVertex2f(btnX - pad, btnY + btnH + pad);

    if (hovered)
        glColor4f(0.18f, 0.48f, 0.25f, 0.94f);
    else
        glColor4f(0.08f, 0.22f, 0.13f, 0.88f);
    glVertex2f(btnX, btnY);
    glVertex2f(btnX + btnW, btnY);
    glVertex2f(btnX + btnW, btnY + btnH);
    glVertex2f(btnX, btnY + btnH);

    std::string playLabel = "PLAY";
    float pCharW = 22.0f, pCharH = 34.0f, pThick = 5.0f, pGap = 9.0f;
    float playW = static_cast<float>(playLabel.size()) * (pCharW + pGap) - pGap;
    float playX = btnX + (btnW - playW) * 0.5f;
    float playY = btnY + (btnH - pCharH) * 0.5f;

    glColor4f(0.96f, 0.98f, 0.95f, 1.0f);
    drawMenuText(playLabel, playX, playY, pCharW, pCharH, pThick, pGap);

    glEnd();

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
}