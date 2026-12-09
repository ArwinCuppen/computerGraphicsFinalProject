#ifndef SCENE_H
#define SCENE_H

#include "InputState.h"
#include "ShaderProgram.h"
#include "geometry.h"
#include "mesh.h"

#include <vector>

// definitions
#define WORLD_SIZE 1024.0f
#define WORLD_HALF_SIZE (WORLD_SIZE * 0.5f)

// scalars
constexpr float TREE_SIZE_SCALAR     = 5.0f;
constexpr float LEAF_SIZE_SCALAR     = 4.0f;
constexpr float TEMPLE_SIZE_SCALAR   = 5.0f;
constexpr float PEDESTAL_SIZE_SCALAR = 2.5f;


/* globale maten voor tempel en pedestal */
constexpr float TEMPLE_CENTER_X      = -175.0f;
constexpr float TEMPLE_CENTER_Y      = -240.0f;
constexpr float TEMPLE_PLATFORM_HALF = 11.0f * TEMPLE_SIZE_SCALAR;
constexpr float TEMPLE_PLATFORM_H    = 1.8f * TEMPLE_SIZE_SCALAR;
constexpr int   TEMPLE_STEP_COUNT    = 12;
constexpr float TEMPLE_STEP_DEPTH    = (4.8f * TEMPLE_SIZE_SCALAR) / static_cast<float>(TEMPLE_STEP_COUNT);
constexpr float TEMPLE_STEP_HALF_W   = 4.8f;
constexpr float TEMPLE_CLEAR_RADIUS  = (TEMPLE_PLATFORM_HALF + TEMPLE_STEP_COUNT * TEMPLE_STEP_DEPTH) * 1.42f + 8.0f;
constexpr float TEMPLE_PILLAR_OFFSET = 8.8f  * TEMPLE_SIZE_SCALAR;
constexpr float TEMPLE_PILLAR_RAD    = 0.85f * TEMPLE_SIZE_SCALAR;
constexpr float TEMPLE_PILLAR_H      = 11.5f * TEMPLE_SIZE_SCALAR;
constexpr float TEMPLE_PICKUP_RADIUS = 13.5f;

// dont walk through trees
struct TreeCollider
{
    Vector3 basePos;
    float radius;
    float height;
    float cutHeight;
    float scale;
    unsigned int seed;
    size_t startVert;
    size_t vertCount;
    bool isCut;
};

/* struct voor buigende takken aan de stam */
struct InteractiveBranch
{
    int treeIndex;
    Vector3 basePos;
    Vector3 restDir;
    float length;
    float radius;
    float bendX;
    float bendY;
    float velX;
    float velY;
    bool broken;
    float breakTimer;
};

// struct voor vallende boom na hakken
struct FallingTree
{
    Vector3 pivotPos;
    float trunkRadius;
    float fallYaw;
    float tiltAngle;
    float tiltVel;
    float rollAngle;
    float rollVel;
    float lifeTimer;
    std::vector<Vector3> localPos;
    std::vector<Vector3> localNorm;
    std::vector<Vector3> localCol;
};

/* data voor bewegende blaadjes en takjes */
struct LeafParticle
{
    Vector3 pos;
    Vector3 vel;
    Vector3 normal;
    Vector3 stemColor;
	Vector3 tipColor;
    float size;
    float phase;
    int state;      // 0 aan tak 1 vallend in wind 2 op de grond
	int kind;
	bool vanishMidAir; // sometimes vanish sometimes no
    float timer;
};

/* hoofd class voor de hele 3d wereld */
class Scene
{
public:
	Scene(InputState & inputstate);
	// setup data
	bool initialize();
	// called before each render deltatime is in seconds
	void update(int width, int height, double deltatime);
	// render the scene
	void render();

private:

	// use this for procedural generation
	// creating a grid and tile
	static const int GRID_SIZE = 128; // basically chunksize
    static constexpr float TILE_SIZE =  WORLD_SIZE / static_cast<float>(GRID_SIZE); // world size in chunks
	static constexpr float WATER_LEVEL = 0.25f;

	InputState & inputstate; // inputs
	int width, height; // window

	// camera state yaw pitch most common namings
	Vector3 viewpoint, viewtarget;
	float cameraYaw; // omhoog laag
	float cameraPitch; // links rechts
	float eyeHeight; // viewpoint
	float currentEyeHeight;
    float verticalVelocity;
    bool isGrounded;

	// terrain buffers
	// two buffers to store our vertex data
	GLuint vertexbufferobject_position;
	GLuint vertexbufferobject_normal;
	std::vector<float> heightfield;
	
	// river buffer
	GLuint waterVBO;
	GLsizei waterVertexCount;

	// leaf buffer en state
    static const size_t MAX_ACTIVE_LEAVES = 750; // adjust for better fps
    std::vector<LeafNode> canopyNodes;
    std::vector<LeafParticle> activeLeaves;
    std::vector<Vector3> leafRenderPos;
    std::vector<Vector3> leafRenderNorm;
    std::vector<Vector3> leafRenderColor;
    GLuint leafPosVBO;
    GLuint leafNormVBO;
    GLuint leafColorVBO;
    unsigned int leafRngState;

	// sun state buffer and time
	Vector3 sunPosition;
    Vector3 sunIntensity;
	float sunAngle;
	float elapsedTime;

	// fps stats for me
    double fpsAccumTime;
    int fpsFrameCount;
    int currentFPS;
	
	ShaderProgram terrainshader; // terrainshader
	ShaderProgram watershader;
    bool inMainMenu;
	bool wireframeMode;
	
    std::vector<Vector3> forestPositions;
    std::vector<Vector3> forestNormals;
    std::vector<Vector3> forestColors;

	// interactive branches
	std::vector<InteractiveBranch> interactiveBranches;
    std::vector<Vector3> branchRenderPos;
    std::vector<Vector3> branchRenderNorm;
    std::vector<Vector3> branchRenderColor;
    GLuint branchPosVBO;
    GLuint branchNormVBO;
    GLuint branchColorVBO;

    // ground shadows
    static const size_t MAX_GROUND_SHADOW_VERTS = 18000;
    std::vector<Vector3> groundShadowPos;
    std::vector<Vector3> groundShadowColor;
    GLuint groundShadowPosVBO;
    GLuint groundShadowColorVBO;

    // static leaves
    GLuint staticLeafPosVBO;
    GLuint staticLeafNormVBO;
    GLuint staticLeafColorVBO;
    GLsizei staticLeafVertexCount;

    // sword
    bool hasSword;
    Vector3 pedestalPos;
    float templePlatformTopZ;
    float swordPickupAnimTimer;
    float swordSwingTimer;
    bool swordDidHitThisSwing;
    Mesh templeMesh;
    Mesh pedestalMesh;
    Mesh pedestalSwordMesh;
    GLuint handSwordPosVBO;
    GLuint handSwordNormVBO;
    GLuint handSwordColorVBO;

    // stump after falling logic
    std::vector<Vector3> stumpPos;
    std::vector<Vector3> stumpNorm;
    std::vector<Vector3> stumpCol;
    GLuint stumpPosVBO;
    GLuint stumpNormVBO;
    GLuint stumpColVBO;
    bool stumpDirty;

    // tree after fell logic
    std::vector<FallingTree> fallingTrees;
    std::vector<Vector3> fallingRenderPos;
    std::vector<Vector3> fallingRenderNorm;
    std::vector<Vector3> fallingRenderCol;
    GLuint fallingPosVBO;
    GLuint fallingNormVBO;
    GLuint fallingColVBO;

    void updateGroundShadows();
    void renderGroundShadows(GLuint prog);
    void renderSwordAndPedestal(GLuint prog, const Matrix4& viewMat);
    void sliceTreeAtHeight(size_t treeIdx, float hitWorldZ, const Vector3& slashDir);
    void updateCutTrees(float dt);
    void renderCutTrees(GLuint prog);

	void updateInteractiveBranches(float dt);
    void renderInteractiveBranches(GLuint prog);

	// terrain code
	Mesh sunMesh;
	Mesh forestMesh;

	std::vector<TreeCollider> treeCollider;

	float getRiverCenterY(float worldX) const;
    float computeProceduralHeight(float worldX, float worldY) const;
    Vector3 getTerrainVertex(size_t x, size_t y) const;
    Vector3 getTerrainNormal(size_t x, size_t y) const;
    float getTerrainHeightAt(float worldX, float worldY) const;
    void generateRollingHills();
	void generateRiver();
    void generateForest();
	void updateLeaves(float dt);
    void renderLeaves(GLuint prog);
    void renderFPSCounter();

    void buildTemple();

    void renderMenuScreen();
	
};

#endif