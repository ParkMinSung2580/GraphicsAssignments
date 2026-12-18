#pragma once

#include "camera.hpp"

struct Texture
{
    GLuint id = 0;
    int width = 0, height = 0;

    Texture() = default;
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    ~Texture() { glDeleteTextures(1, &id); }
};

inline void createTexture(Texture& texture, const Image& image)
{
    texture.width = image.width;
    texture.height = image.height;

    // TODO A4.1: DSA create, allocate one mip level (RGB8), upload RGB/UNSIGNED_BYTE pixels.
    // Hint: Use target=GL_TEXTURE_2D, internalformat=GL_RGB8, format=GL_RGB, and type=GL_UNSIGNED_BYTE. Set RGB row alignment with glPixelStorei(GL_UNPACK_ALIGNMENT, ...) and restore the previous state.
    // glCreateTextures / glTextureStorage2D / glTextureSubImage2D.
    // No mipmaps in this assignment; set a non-mipmap minification filter below.
    
    #pragma region DSA - Texture 함수
    /* 
        void glCreateTextures(      텍스처 객체 생성
            GLenum target,          텍스처 종류 (과제에서 GL_TEXTURE_2D)
            GLsizei n,              생성할 텍스처 객체 개수
            GLuint* textures        생성된 텍스처 ID를 저장할 포인터
    );

        void glTextureStorage2D(    GPU 텍스처 저장 공간 할당
            GLuint texture,         텍스처 객체 ID
            GLsizei levels,         Mipmap 레벨 개수
            GLenum internalformat,  내부 픽셀 저장 형식 (과제 - GL_RGB8)
            GLsizei width,          텍스처 너비
            GLsizei height          텍스처 높이
    );
        void glTextureSubImage2D(
            GLuint texture,         텍스터 객체 ID
            GLint level,            데이터를 업로드할 Mipmap 레벨
            GLint xoffset,          텍스처 내 업로드 시작 X 위치
            GLint yoffset,          텍스처 내 업로드 시작 Y 위치
            GLsizei width,          업로드할 이미지 너비
            GLsizei height,         업로드할 이미지 높이
            GLenum format,          전달하는 픽셀 데이터 형식 (GL_RGB)
            GLenum type,            픽셀 데이터의 자료형 (GL_UNSIGNED_BYTE)
            const void* pixels      실제 픽셀 데이터 포인터
    );
    */
    #pragma endregion

    glCreateTextures(GL_TEXTURE_2D, 1, &texture.id);
    glTextureStorage2D(texture.id, 1, GL_RGB8, texture.width, texture.height);
    glTextureSubImage2D(texture.id, 0, 0, 0, image.width, image.height, GL_RGB, GL_UNSIGNED_BYTE, image.rgb.data());
}

inline void textureSettings(const Texture& texture, bool linear, bool repeat)
{
    if (!texture.id) return;

    // TODO A4.2: set min/mag filters and S/T wrap with glTextureParameteri.
    // Hint: Set GL_TEXTURE_MIN_FILTER/MAG_FILTER to GL_NEAREST or GL_LINEAR, and GL_TEXTURE_WRAP_S/T to GL_REPEAT or GL_CLAMP_TO_EDGE.
    // F toggles filtering. V toggles wrapping on the separate checker texture.

    
    // in/mag filters - 텍스처가 화면 픽셀에 매핑될 때 축소되거나 확대될 때 어떤 방식으로 색상을 샘플링할지 결정하는 텍스처 필터링 옵션
    // GL_NEAREST -> uv좌표와 물리적 거리가 가장 가까운 텍셀 1개의 색상만 그대로 가져와서 사용 
    // GL_LINEAR -> uv좌표 주변의 가장 가까운 텍셀 4개의 색상을 거리에 따라 보간하여 사용
    
    // GL_TEXTURE_WRAP_S/T 
    // S/T 래핑 -  텍스처 좌표(UV)가 기본 범위인 0.0 ~ 1.0을 벗어났을 때 텍스처 바깥 영역을 어떻게 처리할지 정하는 규칙
    // GL_REPEAT -> uv좌표가 벗어나도 텍스쳐가 반복하도록 
    // GL_CLAMP_TO_EDGE -> uv좌표가 벗어나면 끝부분(가장자리) 색상이 이어지도록
    // Texture 필터링 관련 블로그 - https://202psj.tistory.com/1380

    GLint filter = linear ? GL_LINEAR : GL_NEAREST;
    GLint wrap = repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE;

    //함수 호출 main함수 부분에 F V키 에 다른 토글 변경이 존재 값만 전달
    glTextureParameteri(texture.id, GL_TEXTURE_MIN_FILTER, filter);
    glTextureParameteri(texture.id, GL_TEXTURE_MAG_FILTER, filter);
    glTextureParameteri(texture.id, GL_TEXTURE_WRAP_S, wrap);
    glTextureParameteri(texture.id, GL_TEXTURE_WRAP_T, wrap);   
}

inline void createTexturedQuad(Mesh& mesh)
{
    // TODO A4.3: four white vertices with position and UV, six indices; use A1 createMesh.
    // Hint: Use std::vector<Vertex>, std::vector<unsigned>, and createMesh. Vertex field order is x,y,r,g,b,u,v.
    // Bottom vertices have v=1, top vertices v=0 to match the provided PNG loader.

    // TODO A4.3: 위치(position)와 UV 좌표를 포함하는 4개의 흰색 정점(vertex) 및 6개의 인덱스(index)를 생성합니다. A1에서 구현한 createMesh를 사용하세요.
    // 힌트: std::vector<Vertex>, std::vector<unsigned> 및 createMesh를 사용하세요. Vertex 필드 순서는 x, y, r, g, b, u, v입니다.
    // 제공된 PNG 로더와 호환되도록, 아래쪽 정점의 v 값은 1, 위쪽 정점의 v 값은 0으로 설정하세요.
    if (!mesh.vao) return;

    //정점 필드 순서 x, y, r, g, b, u, v
    std::vector<Vertex> vertices;

    vector<Vertex> pos1{        // 왼쪽 하단 
        {-0.3f, -0.15f},        // x, y     (Postion)
        {1.0f,1.0f,1.0f},       // r, g, b  (Color)     흰색고정
        {0.0f,1.0f},            // u, v     (UV좌표)    아래쪽 정점 v = 1 위쪽 정점 v = 0
    };

    vector<Vertex> pos2{        //오른쪽 하단
        {0.3f, -0.15f},           
        {1.0f,1.0f,1.0f},       
        {1.0f,1.0f},           
    };

    vector<Vertex> pos3{        //오른쪽 상단
        {0.3f, 0.15f},
        {1.0f,1.0f,1.0f},
        {1.0f,0.0f},
    };  

    vector<Vertex> pos4{        //왼쪽 상단
        {-0.3f, 0.15f},
        {1.0f,1.0f,1.0f},
        {0.0f,0.0f},
    };
    
    vertices.insert(vertices.end(), pos1.begin(), pos1.end());
    vertices.insert(vertices.end(), pos2.begin(), pos2.end());
    vertices.insert(vertices.end(), pos3.begin(), pos3.end());
    vertices.insert(vertices.end(), pos4.begin(), pos4.end());

    // 0:좌하단 1:우하단 2:우상단 3:좌상단
    vector<unsigned int> indices{
        0,1,2, 0,2,3, 4,5,6, 7,8,9, 7,9,10, 11,12,13, 11,13,14
    };

    createMesh(mesh, vertices, indices);

    // TODO A4.4: connect UV attribute location 2 (two floats) to VBO binding 0.
    // Hint: Use glVertexArrayAttribFormat, glVertexArrayAttribBinding, glEnableVertexArrayAttrib, and offsetof(Vertex, u).
    // Existing position/color attributes come from A1 createMesh.

    //UV attribute(location=2)를 기존 VBO binding=0에 연결
    glVertexArrayAttribFormat(mesh.vao, 2, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, u));
    glVertexArrayAttribBinding(mesh.vao, 2, 0);
    glEnableVertexArrayAttrib(mesh.vao, 2);
}

struct UvRect
{
    Vec2 offset{0, 0};
    Vec2 scale{1, 1};
};

// Provided: keep LINEAR sampling inside a single atlas tile.
inline UvRect insetTile(UvRect uv, int width, int height)
{
    uv.offset.x += .5f / width;
    uv.offset.y += .5f / height;
    uv.scale.x -= 1.0f / width;
    uv.scale.y -= 1.0f / height;
    return uv;
}

inline UvRect atlasRect(int tile, int columns, int rows, int width, int height)
{
    // TODO A4.5: tile number -> row/column -> UV offset and scale.
    // Hint: Use integer / and % to find the row/column, and floating-point division for UV calculations. Finish with insetTile.
    // Return insetTile(uv, width, height) after computing the tile rectangle.
    return {}; // Whole atlas until tile selection is implemented.
}

struct Sprite
{
    Object object;
    const Texture* texture = nullptr;
    int tile = 0;
};

inline void drawSprite(const Sprite& sprite, GLuint program, UvRect uv)
{
    if (!sprite.texture || !sprite.texture->id) return;

    // TODO A4.6: bind texture to unit 0, connect sampler, upload textured mode and UV rect.
    // Hint: Use glBindTextureUnit, glGetUniformLocation, glProgramUniform1i (sampler and bool), and glProgramUniform2f (UV). The sampler value is a texture unit number, not a texture ID.
    // Reuse drawObject for model upload and indexed drawing.

    drawObject(sprite.object, program);
}
