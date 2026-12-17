#pragma once
#include <array>
#include <vector>
#include <string>
#include "matrix.hpp"



class Transform{
    public:
        vector3 position = {0.0f, 0.0f, 0.0f};
        vector3 scale = {1.0f, 1.0f, 1.0f};
        Quaternion rotation = {1.0f, 0.0f, 0.0f, 0.0f};

        bool mustTrans = false;
        std::array<float, 16> localTransform = {
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f
        };

        std::array<float, 16> globalTransform = localTransform; // copia :p
        void SetPosition(float x, float y, float z);
        void Traslate(float x, float y, float z);
        void SetLocalScale(float x, float y, float z);
        void SetLocalRotate(float angle, float x, float y, float z);

};


    
class object : public Transform{
    private:
        
        unsigned int vbo;
        unsigned int ebo;
        
    public:
        
        unsigned int vao;
        std::string name;
        unsigned int* textures;
        unsigned short texLen;

        object();
        void setBuffers(float *vertices, unsigned long vertN, int* groupVertex, unsigned int stride, int* offsets, int offN, unsigned int* indices = nullptr, unsigned long indexN = 0);
        void DrawObject(unsigned int ID, int triangles, bool hasTexture);
        ~object();
};

class Node
{
private:
    
public:

    Node* father = nullptr;
    object* value;
    std::vector<Node*> children;

    void addChild(Node* chlid);
    Node(object* v, Node* f = nullptr);
    ~Node();
};

std::string printTree(Node* root, std::string acc, int n);

void PropagateModel(Node* root, std::array<float, 16>* acc = nullptr);