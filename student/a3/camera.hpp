#pragma once

#include "objects.hpp"

struct Camera
{
    Vec2 position{};
    float angle = 0;
    float height = 6;
};

inline Mat3 viewMatrix(const Camera& c)
{
    // TODO A3.1: inverse camera pose; inverse rotation after inverse translation.
    // Hint: Reuse A2 rotation, translation, and Mat3 multiplication to construct the inverse camera transform.

    // TODO A3.1: 카메라 포즈 반전; 역변환 후 회전 반전.
    // 힌트: A2의 회전, 이동 및 Mat3의 곱셈 결과를 재사용하여 카메라 역변환을 구성하세요.
    
    //C = T * L  T = translation, L = Linear Transformation
    //C역행렬 = L⁻¹ * T⁻¹

    // 이동 역행렬
    Mat3 translation{
        1, 0, -c.position.x,
        0, 1, -c.position.y,
        0, 0, 1
    };

    // 회전 역행렬
    Mat3 rotation{
        cos(-c.angle), -sin(-c.angle), 0,
        sin (-c.angle), cos(-c.angle), 0,
        0, 0, 1
    };

    return rotation * translation;
}

inline Mat3 cameraToClipSpace(const Camera& c, float aspect)
{
    // TODO A3.2: map the visible camera rectangle to clip-space xy in [-1, 1] with w = 1.
    // Hint: Reuse A2 scaling. Map each camera half-extent to 1 in NDC.

    // aspect = height / width ​
    // width = height * aspect

    //half-extent
    //half-height = halfHelight = c.height/2
    //half-width = (c.height * aspect) / 2

    return Mat3{
        2 / (c.height * aspect) , 0 , 0,
        0, 2 / c.height ,0,
        0, 0 ,1
    };
}

inline void updateCamera(Camera& c, const App& app)
{
    // TODO A3.3: arrows pan, U/J rotate, =/- zoom, C resets; clamp height to [2, 20].
    // Hint: Use app.down, app.pressed, and app.dt. Limit height with std::clamp or std::min/std::max.
    // Pan in world axes. Camera motion does not edit Object positions.
}

inline std::vector<Object> makeWorld(const Mesh& mesh)
{
    // TODO A3.4: place houses both inside and outside the initial camera view.
    // Hint: Use std::vector<Object> with a shared mesh pointer. Determine the visible region from the initial camera height and aspect ratio.
    return makeObjects(mesh);
}

inline void uploadCamera(GLuint program, const Camera& c, int width, int height)
{
    if (width <= 0 || height <= 0) return;

    // TODO A3.5: compute aspect from framebuffer pixels;
    // Hint: Use viewMatrix, cameraToClipSpace, glGetUniformLocation, and glProgramUniformMatrix3fv. Use floating-point division for aspect and GL_FALSE for transpose.
    // upload uView and uCameraToClipSpace.
    // Matrices are column-major.
}
