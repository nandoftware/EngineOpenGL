#pragma once
#include <array>
#include <string>

const float PI = 3.14159265358979323846264338327950288f;

struct vector3
{
    float x ;
    float y ;
    float z ;
};

struct Quaternion
{
    float s;
    float x;
    float y;
    float z;

};

std::array<float, 16> MultiplicarMatrices(std::array<float, 16>* A, std::array<float, 16>* B);

std::string printMatrix4(float* A);

float Degr2Rad(float d);

std::array<float, 16> ProjPerspective(float degrees, float near, float far, int whidth, int height);

std::array<float, 16> ProjOrthografhic();

std::array<float, 16> makeView(vector3* target, vector3* up);