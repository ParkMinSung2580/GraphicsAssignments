#pragma once

#include "mesh.hpp"
#include <cmath>
using namespace std;

const float DEG_TO_RAD = pi / 180.0f;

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

    // 같은 mesh를 공유하지만 position과 angle,size가 별개인 3개의 오브젝트를 만들어라
    // 힌트 : vector<Object>에 Object{Mesh 포인터, position, angle, size} 형태로 객체를 추가해라. A2에서 사용하는 픽셀 단위가 아니다
    
    /*
     -1,1         1,1
            0,0
     -1,-1       1,-1
    */


    vector<Object> objects;

    objects.push_back({     //중앙
        &mesh,              //mesh pointer
        {0.0f, 0.0f},       //position
        0,                  //angle
        {0.3, 0.3f}         //size
    });   

    objects.push_back({     //오른쪽
        &mesh,              
        {0.5f, 0.3f},
        15 * DEG_TO_RAD,
        {0.5f,0.5f} 
    }); 
    objects.push_back({     //왼쪽
        &mesh, 
        {-0.5f, 0.3f}, 
        -15 * DEG_TO_RAD,
        {0.7f,0.7f}
    }); 

    return objects;
    /*return {
        {&mesh, {0, 0}, 0, {1, 1}}
    };*/ // Prior assignment's single house.

    return objects;
}

inline void updateObject(Object& o, const App& app)
{
    // TODO A2.4: WASD translation, Q/E rotation, Z/X scale, R resets position/angle/size to (0,0)/0/(1,1); use app.dt.
    // Hint: Use app.down(GLFW_KEY_...) for held keys, app.pressed(...) for a new key press, and app.dt for frame time in seconds.
    // Only modify o; do not recreate the VBO or modify shared mesh vertices.

    //WASD 이동 Q/E 회전 Z/X 스케일 R 리셋(포지션/앵글/사이즈) - ({0,0},0,{1,1}) 로 리셋 app.dt 사용 아마도 deltatime 인것같음
    // app.down(GLFW_KEY_...)를 사용해라. 아마도 유니티 getkeydown 함수인것같다 app.pressed -> 새로운 키를 눌렀을 때 frame 단위로 app.dt 
    // Object o 만 수정하고 vbo를 새로 만들거나 공유하는 메쉬 버텍스를 수정하지 마라 
    const float moveSpeed = 0.1f;
    const float rotationSpeed = 1.0f;
    const float scaleSpeed = 0.1f;

    // Translation
    if (app.down(GLFW_KEY_W))
        o.position.y += moveSpeed * app.dt; // speed * app.dt

    if (app.down(GLFW_KEY_S))
        o.position.y -= moveSpeed * app.dt;

    if (app.down(GLFW_KEY_A))
        o.position.x -= moveSpeed * app.dt;

    if (app.down(GLFW_KEY_D))
        o.position.x += moveSpeed * app.dt;

    // Rotation 
    if (app.down(GLFW_KEY_Q))
        o.angle -= rotationSpeed * app.dt;
 
    if(app.down(GLFW_KEY_E))
        o.angle += rotationSpeed * app.dt;

    // Scale
    if (app.down(GLFW_KEY_Z))
    {
        o.size.x += scaleSpeed * app.dt;
        o.size.y += scaleSpeed * app.dt;
    }

    if (app.down(GLFW_KEY_X))
    {
        o.size.x -= scaleSpeed * app.dt;
        o.size.y -= scaleSpeed * app.dt;
    }

    // Reset
    if (app.pressed(GLFW_KEY_R))
    {
        o.position = { 0, 0 };
        o.angle = 0;
        o.size = { 1, 1 };
    }
}

inline void drawObject(const Object& o, GLuint program, bool useSRT = false)
{
    if (!o.mesh) return;

    // TODO A2.5: compute model matrix and upload uModel
    // Hint: Use the GLint returned by glGetUniformLocation(program, "uModel") with glProgramUniformMatrix3fv(program, location, count, transpose, data). Access matrix data with m.data().
    // (column-major, transpose GL_FALSE).
    // glProgramUniformMatrix3fv uploads to the named program.

    // TODO 모델 행렬을 계산하것을 uModel에 업로드 
    // GLint 리턴값을 통하여 glGetUniformLocation함수를 호출하고 (유니폼 변수를 셰이더에서 들고와서)
    // glProgramUniformMatrix3fv함수를 통해 행렬 적용

    // (column-major, transpose GL_FALSE). -> GLSL 열 우선 
    #pragma region glGetUniformLocation, glProgramUniformMatrix3fv함수
    /*
        GLint glGetUniformLocation(
            GLuint program,         셰이더 프로그램의 ID
            const GLchar* name      셰이더(GLSL)에서 선언된 변수이름(문자열)
        )

        GLint glProgramUniformMatrix3fv(
            GLuint program,         셰이더 프로그램의 ID
            GLint location,         glGetUniformLocation()으로 얻은 uniform 변수의 위치
            GLsizei count,          전달할 3×3 행렬의 개수
            GLboolean transpose,    행렬을 전치행렬로 변경 true(열 우선(column-major)) or false(행 우선(row-major)) 
            const GLfloat *value    행렬 데이터가 저장된 GLfloat 배열의 시작 주소(mat3 -> 9개의 float)
        )
    */
    #pragma endregion
    // 모델 행렬 계산
    Mat3 model = modelMatrix(o, useSRT);

    // uModel 유니폼 Location 조회 및 행렬 데이터 전달
    GLint location =glGetUniformLocation(program, "uModel");   //ID는 입력 scene.vert 파일에서 uModel변수를 들고왔다.
    glProgramUniformMatrix3fv(program, location, 1, GL_FALSE, model.m.data());  //model의 행렬의 첫번째 주소 model.m.data();

    //Mesh를 그림
    drawMesh(*o.mesh);
}
