**1.VBO,VAO,EBO의 역할을 각각 한 문장으로 설명하라.**

VBO(vertex buffer object) - 버텍스 정보를 저장하고 있는 버퍼 객체로 좌표(x,y,z),컬러(r,g,b),UV값(u,v)을 가지고 있다.

VAO(vertex array object) - VBO에 담긴 정점 데이터들을 어떻게 읽어올지 알려주는 역할을 한다.

EBO(element buffer object) - 사용할 수 있고 안사용 할 수 있다(EBO 없이도 도형을 그릴 수 있다.). 정점을 인덱스를 저장하여 중복되는 정점 데이터를 사용을 줄이고 인덱스의 순서에 따라 도형을 그릴 수 있도록 하는 버퍼 객체다.

EBO 내용 참조 : https://blog.everdu.com/313

**2.attribute location 1과 buffer binding index 0은 어떻게 다른가?**

Attribute Location 1은 Vertex Shader에서 입력받는 정점 속성을 구분하고 연결하기 위한 인덱스이다. 
GLSL에서 layout(location = 1)과 대응된다.
Buffer Binding Index 0은 VAO 내부에서 어떤 버퍼(VBO)에서 가져올지에 대한 버퍼 연결 슬롯의 번호다.


**3.정점 개수와 glDrawElements의 count가 다른 이유는?**

사각형은 삼각형 2개로 그려지며, 삼각형마다 꼭짓점 3개를 사용하므로 총 6번의 정점 참조가 필요하다.
하지만 두 삼각형이 대각선 쪽 정점 2개를 공유하므로, 고유한 정점은 4개뿐이다.
따라서 인덱스 없이 그리면 정점 데이터 6개(중복 포함)를 저장해야 하지만,
인덱스를 사용하면 정점 데이터는 4개만 저장하고 인덱스 6개로 재사용할 수 있다.
glDrawElements의 count는 정점 수가 아니라 그릴 인덱스의 수이므로 6이 되고,
이것이 정점 개수(4)와 다른 이유이다.

// 내용 참조 : https://hezma.tistory.com/126

