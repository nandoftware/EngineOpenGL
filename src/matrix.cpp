#include <iostream>
#include <string>
#include <math.h>
#include <array>
#include "matrix.hpp"

using namespace std;

// ** es importante recordar que hay que trasponer estas 
    //matrices para que cuadren con lo que opengl espera

    // matriz de escalado, S1, S2, S3 son el factor por el cual 
    // escalamos las coordenadas de un vector
    //| S1  0   0   0  |        | x |   | x * S1 |
    //| 0   S2  0   0  |    *   | y | = | y * S2 |
    //| 0   0   S3  0  |    ->  | z |   | z * S3 |
    //| 0   0   0   1  |        | w |   |   w    |


    // matriz de traslacion, donce Tx, Ty, Tz son la cantidad de 
    // desplazamiento de las respectivas coordenadas
    //| 1   0   0   Tx |        | x |   | x + Tx |
    //| 0   1   0   Ty |    *   | y | = | y + Ty |
    //| 0   0   1   Tz |    ->  | z |   | z + Tz |
    //| 0   0   0   1  |        | w |   |   w    |


    // matriz de rotacion en Euler angles, "a" es el angulo en radianes
    // rotar en el eje X
    //| 1   0       0       0 |        | x |   |         x           |
    //| 0   cos(a)  -sin(a) 0 |    *   | y | = | cos(a)*y - sin(a)*z |
    //| 0   sin(a)  cos(a)  0 |    ->  | z |   | sin(a)*y + cos(a)*z |
    //| 0   0       0       1 |        | w |   |         w           |

    // rotar en el eje Y
    //| cos(a)  0   sin(a)  0 |        | x |   | cos(a)*y + sin(a)*z |
    //| 0       1   0       0 |    *   | y | = |         y           |
    //| -sin(a) 0   cos(a)  0 |    ->  | z |   |-sin(a)*x + cos(a)*z |
    //| 0       0   0       1 |        | w |   |         w           |

    // rotar en el eje Z
    //| cos(a)  -sin(a) 0   0 |        | x |   | cos(a)*x -sin(a)*y  |
    //| sin(a)  cos(a)  0   0 |    *   | y | = | sin(a)*x + cos(a)*y |
    //| 0       0       1   0 |    ->  | z |   |         z           |
    //| 0       0       0   1 |        | w |   |         w           |


string printMatrix4(float* A){
    string view = "-----------------------------------------------------------------------\n";
    view += "|  " + to_string(A[0]) + "  " + to_string(A[1]) + "  " + to_string(A[2]) + "  " + to_string(A[3]) + "  |\n";
    view += "|  " + to_string(A[4]) + "  " + to_string(A[5]) + "  " + to_string(A[6]) + "  " + to_string(A[7]) + "  |\n";
    view += "|  " + to_string(A[8]) + "  " + to_string(A[9]) + "  " + to_string(A[10]) + "  " + to_string(A[11]) + "  |\n";
    view += "|  " + to_string(A[12]) + "  " + to_string(A[13]) + "  " + to_string(A[14]) + "  " + to_string(A[15]) + "  |\n";
    view += "-----------------------------------------------------------------------\n";
    return view;
}

string PrintMatrix4Tras(float* A){
    string view = "-----------------------------------------------------------------------\n";
    view += "|  " + to_string(A[0]) + "  " + to_string(A[4]) + "  " + to_string(A[8]) + "  " + to_string(A[12]) + "  |\n";
    view += "|  " + to_string(A[1]) + "  " + to_string(A[5]) + "  " + to_string(A[9]) + "  " + to_string(A[13]) + "  |\n";
    view += "|  " + to_string(A[2]) + "  " + to_string(A[6]) + "  " + to_string(A[10]) + "  " + to_string(A[14]) + "  |\n";
    view += "|  " + to_string(A[3]) + "  " + to_string(A[7]) + "  " + to_string(A[11]) + "  " + to_string(A[15]) + "  |\n";
    view += "-----------------------------------------------------------------------\n";
    return view;
}




array<float, 16> MultiplicarMatrices(array<float, 16>* A, array<float, 16>* B)
{
    array<float, 16> C = {
    //  |-------------------------C11-------------------------|  |-------------------------C12-------------------------|  |-------------------------C13-------------------------|  |-------------------------C14-------------------------|
        ((*A)[0 ]*(*B)[0 ])+((*A)[1 ]*(*B)[4 ])+((*A)[2 ]*(*B)[8 ])+((*A)[3 ]*(*B)[12]), ((*A)[0 ]*(*B)[1 ])+((*A)[1 ]*(*B)[5 ])+((*A)[2 ]*(*B)[9 ])+((*A)[3 ]*(*B)[13]), ((*A)[0 ]*(*B)[2 ])+((*A)[1 ]*(*B)[6 ])+((*A)[2 ]*(*B)[10])+((*A)[3 ]*(*B)[14]), ((*A)[0 ]*(*B)[3 ])+((*A)[1 ]*(*B)[7 ])+((*A)[2 ]*(*B)[11])+((*A)[3 ]*(*B)[15]),

    //  |-------------------------C21-------------------------|  |-------------------------C22-------------------------|  |-------------------------C23-------------------------|  |-------------------------C24-------------------------|  
        ((*A)[4 ]*(*B)[0 ])+((*A)[5 ]*(*B)[4 ])+((*A)[6 ]*(*B)[8 ])+((*A)[7 ]*(*B)[12]), ((*A)[4 ]*(*B)[1 ])+((*A)[5 ]*(*B)[5 ])+((*A)[6 ]*(*B)[9 ])+((*A)[7 ]*(*B)[13]), ((*A)[4 ]*(*B)[2 ])+((*A)[5 ]*(*B)[6 ])+((*A)[6 ]*(*B)[10])+((*A)[7 ]*(*B)[14]), ((*A)[4 ]*(*B)[3 ])+((*A)[5 ]*(*B)[7 ])+((*A)[6 ]*(*B)[11])+((*A)[7 ]*(*B)[15]),

    //  |-------------------------C31-------------------------|  |-------------------------C32-------------------------|  |-------------------------C33-------------------------|  |-------------------------C34-------------------------|
        ((*A)[8 ]*(*B)[0 ])+((*A)[9 ]*(*B)[4 ])+((*A)[10]*(*B)[8 ])+((*A)[11]*(*B)[12]), ((*A)[8 ]*(*B)[1 ])+((*A)[9 ]*(*B)[5 ])+((*A)[10]*(*B)[9 ])+((*A)[11]*(*B)[13]), ((*A)[8 ]*(*B)[2 ])+((*A)[9 ]*(*B)[6 ])+((*A)[10]*(*B)[10])+((*A)[11]*(*B)[14]), ((*A)[8 ]*(*B)[3 ])+((*A)[9 ]*(*B)[7 ])+((*A)[10]*(*B)[11])+((*A)[11]*(*B)[15]),

    //  |-------------------------C41-------------------------|  |-------------------------C42-------------------------|  |-------------------------C43-------------------------|  |-------------------------C44-------------------------|
        ((*A)[12]*(*B)[0 ])+((*A)[13]*(*B)[4 ])+((*A)[14]*(*B)[8 ])+((*A)[15]*(*B)[12]), ((*A)[12]*(*B)[1 ])+((*A)[13]*(*B)[5 ])+((*A)[14]*(*B)[9 ])+((*A)[15]*(*B)[13]), ((*A)[12]*(*B)[2 ])+((*A)[13]*(*B)[6 ])+((*A)[14]*(*B)[10])+((*A)[15]*(*B)[14]), ((*A)[12]*(*B)[3 ])+((*A)[13]*(*B)[7 ])+((*A)[14]*(*B)[11])+((*A)[15]*(*B)[15])
    };

    return C;
}

float Degr2Rad(float d){
    return d * PI / 180;
}


array<float, 16> ProjPerspective(float degrees, float near, float far, int whidth, int height){
    float fov = Degr2Rad(degrees);
    float tanHalf = tanf(fov/2.0f);
    float distance = 1 / tanHalf;

    // aspect ratio
    float ar = (float)whidth / (float)height;

    
    float rangeNF = near - far;

    float aa = (far + near)/ rangeNF;
    float bb = (2.0f * far * near) / rangeNF;

    

    std::array<float, 16> projection = {
        distance/ar, 0.0f,     0.0f, 0.0f,
        0.0f,        distance, 0.0f, 0.0f,
        0.0f,        0.0f,     aa,   -1.0f,
        0.0f,        0.0f,     bb, 0.0f
    };

    return projection;
}

array<float, 16> ProjOrthografhic(){
    array<float, 16> I = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
    return I;
}

vector3 crossProduct(vector3 A, vector3 B){
    vector3 C;
    C.x = (A.y*B.z) - (A.z*B.y);
    C.y = (A.z*B.x) - (A.x*B.z);
    C.z = (A.x*B.y) - (A.y*B.x);
    return C;
}

float dotProdut(vector3 A, vector3 B){
    return (A.x*B.x) + (A.y*B.y) + (A.z*B.z);
}

void normalize(vector3* A){
    float N = sqrt((A->x*A->x) + (A->y*A->y) + (A->z*A->z));
    
    A->x = A->x / N;
    A->y = A->y / N;
    A->z = A->z / N;
}

array<float, 16> makeView(vector3* target, vector3* up){
    vector3 N = *target;
    normalize(&N);

    vector3 U = crossProduct(N, *up); // la derecha

    vector3 V = crossProduct(U, N); // arriba

    std::array<float, 16> view = {
        U.x,         V.x,         N.x,         0.0f,
        U.y,         V.y,         N.y,         0.0f,
        U.z,         V.z,         N.z,         0.0f,
        0.0f,        0.0f,        0.0f,        1.0f
    };

    return view;
}