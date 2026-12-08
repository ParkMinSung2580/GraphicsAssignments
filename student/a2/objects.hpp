#pragma once

#include "mesh.hpp"
using namespace std;

// CPU scene data. Mesh is shared; each Object owns only its transform state.
struct Object
{
    const Mesh* mesh = nullptr;
    Vec2 position{};
    float angle = 0; // radians
    Vec2 size{1, 1};
};

inline Mat3 translation(float x, float y)
{
    // Homogeneous Coordinates -> 동차 좌표계
    // TODO A2.1a: homogeneous 2D translation matrix.
    // Hint: Initialize Mat3 with nine entries in braces, written row by row as on paper.

    // L5 ppt26페이지 Translation Transformations
    return Mat3{
        1, 0, x,
        0, 1, y,
        0, 0, 1
    };

    //return Mat3::identity();
}

inline Mat3 rotation(float radians)
{
    // TODO A2.1b: counterclockwise 2D rotation matrix.
    // Hint: Use std::cos(radians), std::sin(radians), and a Mat3 initializer. Write entries row by row.
    
    // L5 ppt25페이지 Rotation Transformations
    return Mat3{
        cos(radians), -(sin(radians)), 0,
        sin(radians), cos(radians), 0,
        0, 0, 1
    };
}

inline Mat3 scaling(float x, float y)
{
    // TODO A2.1c: independent x/y scaling matrix.
    // Hint: Initialize Mat3 with x/y scale factors and the homogeneous coordinate entry. No OpenGL calls are needed here.
    
    // L5 ppt24페이지 Scaling Transformations
    return Mat3{
        x, 0, 0,
        0, y, 0,
        0, 0, 1
    };
}

inline Mat3 modelMatrix(const Object& o, bool useSRT = false)
{
    // TODO A2.2: TRS normally, SRT when useSRT is true.
    // Hint: Reuse translation, rotation, scaling, and Mat3::operator*. A * B applies B first.

    // 3개를 다적용시킨 행렬  
    Mat3 T = translation(o.position.x, o.position.y);
    Mat3 R = rotation(o.angle);
    Mat3 S = scaling(o.size.x, o.size.y);

    //useSRT이 true false에 따라 행렬 곱 순서 변경 - 행렬곱의 순서변경에 따라 결과값도 다르다.
    if (useSRT)
        return S * R * T;

    return T * R * S;
}

inline std::vector<Object> makeObjects(const Mesh& mesh)
{
    // TODO A2.3: create three objects sharing mesh, with distinct position/angle/size.
    // Hint: Add Object{mesh pointer, position, angle, size} entries to std::vector<Object>. A2 positions are not measured in pixels.
    return {
        {&mesh, {0, 0}, 0, {1, 1}}
    }; // Prior assignment's single house.
}

inline void updateObject(Object& o, const App& app)
{
    // TODO A2.4: WASD translation, Q/E rotation, Z/X scale, R resets position/angle/size to (0,0)/0/(1,1); use app.dt.
    // Hint: Use app.down(GLFW_KEY_...) for held keys, app.pressed(...) for a new key press, and app.dt for frame time in seconds.
    // Only modify o; do not recreate the VBO or modify shared mesh vertices.
}

inline void drawObject(const Object& o, GLuint program, bool useSRT = false)
{
    if (!o.mesh) return;

    // TODO A2.5: compute model matrix and upload uModel
    // Hint: Use the GLint returned by glGetUniformLocation(program, "uModel") with glProgramUniformMatrix3fv(program, location, count, transpose, data). Access matrix data with m.data().
    // (column-major, transpose GL_FALSE).
    // glProgramUniformMatrix3fv uploads to the named program.

    drawMesh(*o.mesh);
}
