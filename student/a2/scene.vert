#version 450 core

layout(location=0) in vec2 aPosition;
layout(location=1) in vec3 aColor;

uniform mat3 uModel;

out vec3 vColor;

void main()
{
    // TODO A2.6: apply model transform to homogeneous local position.
    // Hint: Use GLSL vec3(aPosition, 1.0) and mat3 * vec3. A final component of 0 would discard translation.
    // 로컬 동차 좌표에 model transform을 적용해라.

    vec3 localPosition = vec3(aPosition, 1.0);      // 2D 로컬 좌표 (x, y)를 동차 좌표 (x, y, 1)로 변환

    //gl_Position = uModel * localPosition;

    vec3 worldPosition = uModel * localPosition;    // Model Matrix를 적용하여 Local Space -> World Space 변환
       
    gl_Position = vec4(worldPosition.x, worldPosition.y, 0.0, 1.0); //전달할때 왜 vec4?인가?

    // 3D공간의 원근 투영(Perspective Projection) 처리 w좌표를 통한 원근감 -> (x = x / w, y = y / w, z = z / w)
    // 현재는 좌표가 변하지 않도록 1로 설정

    //gl_Position=vec4(aPosition,0,1);
    vColor=aColor;
}
