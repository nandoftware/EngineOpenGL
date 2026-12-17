
#include "glad/glad.h"
#include "objects.hpp"
#include "matrix.hpp"
#include <cmath>
#include <array>
#include <iostream>
#include <string>




void Transform::SetPosition(float x, float y, float z){
    if (position.x != x || position.y != y || position.z != z){

        position.x = x;
        position.y = y;
        position.z = z;

        localTransform[12] = position.x;
        localTransform[13] = position.y;
        localTransform[14] = position.z;

        mustTrans = true;
    }
}

void Transform::Traslate(float x, float y, float z){
    if(x != 0 && y != 0 && z != 0){
        position.x += x;
        position.y += y;
        position.z += z;

        localTransform[12] += position.x;
        localTransform[13] += position.y;
        localTransform[14] += position.z;

        mustTrans = true;
    }
}

void Transform::SetLocalScale(float x, float y, float z){
    if(scale.x != x || scale.y != y || scale.z != z){

        scale.x = x;
        scale.y = y;
        scale.z = z;

        float x22 = 2 * rotation.x * rotation.x;
        float y22 = 2 * rotation.y * rotation.y;
        float z22 = 2 * rotation.z * rotation.z;

        float xy2 = 2 * rotation.x * rotation.y;
        float xz2 = 2 * rotation.x * rotation.z;
        float yz2 = 2 * rotation.y * rotation.z;

        float sx2 = 2 * rotation.s * rotation.x;
        float sy2 = 2 * rotation.s * rotation.y;
        float sz2 = 2 * rotation.s * rotation.z;

        localTransform[0] = scale.x * (1 - y22 - z22);
        localTransform[1] = scale.x * (xy2 + sz2);
        localTransform[2] = scale.x * (xz2 - sy2);

        localTransform[4] = scale.y * (xy2 - sz2);
        localTransform[5] = scale.y * (1 - x22 - z22);
        localTransform[6] = scale.y * (yz2 + sx2);

        localTransform[8] = scale.z * (xz2 + sy2);
        localTransform[9] = scale.z * (yz2 - sx2);
        localTransform[10] = scale.z * (1 - x22 - y22);


        mustTrans = true;
    }
}

void Transform::SetLocalRotate(float angle, float x, float y, float z){
    float normal = sqrt( (x*x) + (y*y) + (z*z) );
    float halfAngle = angle * 0.5;

    // estos pasos intermedios para la comparacion son necesarios, porque la variable guardada
    // y la calculada estaran difiriendo en los ultimos bit (tal vez) pero no puede verse cuando se hace cout
    float s = cos(halfAngle);
    float xx = sin(halfAngle) * (x/normal); 
    float yy = sin(halfAngle) * (y/normal);
    float zz = sin(halfAngle) * (z/normal);

    if( rotation.s != s || rotation.x != xx || rotation.y != yy || rotation.z != zz){

        rotation.s = s;
        rotation.x = xx;
        rotation.y = yy;
        rotation.z = zz;

        float x22 = 2 * rotation.x * rotation.x;
        float y22 = 2 * rotation.y * rotation.y;
        float z22 = 2 * rotation.z * rotation.z;

        float xy2 = 2 * rotation.x * rotation.y;
        float xz2 = 2 * rotation.x * rotation.z;
        float yz2 = 2 * rotation.y * rotation.z;

        float sx2 = 2 * rotation.s * rotation.x;
        float sy2 = 2 * rotation.s * rotation.y;
        float sz2 = 2 * rotation.s * rotation.z;

        localTransform[0] = scale.x * (1 - y22 - z22);
        localTransform[1] = scale.x * (xy2 + sz2);
        localTransform[2] = scale.x * (xz2 - sy2);

        localTransform[4] = scale.y * (xy2 - sz2);
        localTransform[5] = scale.y * (1 - x22 - z22);
        localTransform[6] = scale.y * (yz2 + sx2);

        localTransform[8] = scale.z * (xz2 + sy2);
        localTransform[9] = scale.z * (yz2 - sx2);
        localTransform[10] = scale.z * (1 - x22 - y22);

        mustTrans = true;
    }
}


object::object(){
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);
}

/*
ID: ID del shader program a usar
triangles: cantidad de triangulos a dibujar
hasTexture: tiene o no trexturas
textures: arreglo con las texturas
texLenght: tamaño de textures
*/
void object::DrawObject(unsigned int ID, int triangles, bool hasTexture){

    // matriz del modelo
    glUniformMatrix4fv(glGetUniformLocation(ID, "model"), 1, GL_FALSE, globalTransform.data()); 

    glUniform1i(glGetUniformLocation(ID, "hasTexture"), (int)hasTexture); 
    if(hasTexture){
        if (texLen > 16) throw std::out_of_range("total textures must be under 15");

        for (int i = 0; i < texLen; i++)
        {
            glActiveTexture(GL_TEXTURE0 + i);
            glBindTexture(GL_TEXTURE_2D, textures[i]);
        }
    }
    

    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, triangles, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

/*
vertices: arreglo de vertices que definen la malla
vertN: tamaño de vertices
groupVertex: tamaño de divisiones de localizaciones para un vertice
sride: tamaño en B de total componentes de un vertice
offsets: separaciones de localizaciones, empieza en 0 
offN: tamaño del arreglo offset
indices: indices de vertices
indexN tamaño de indices
*/
void object::setBuffers(float *vertices, unsigned long vertN, int* groupVertex, unsigned int stride, int* offsets, int offN, unsigned int* indices, unsigned long indexN){
    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertN, vertices, GL_STATIC_DRAW);

    if (indices != nullptr && indexN != 0){
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexN, indices, GL_STATIC_DRAW);
    }

    for (int i = 0; i < offN; i++)
    {
        glVertexAttribPointer(i, groupVertex[i], GL_FLOAT, GL_FALSE, stride * sizeof(float), (void*)(offsets[i] * sizeof(float)));
        glEnableVertexAttribArray(i);

    }
    
    glBindVertexArray(0);
}

object::~object(){
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
}


void Node::addChild(Node* child){
    children.push_back(child);
}


Node::Node(object* v, Node* f)
{
    value = v;
    father = f;
    if (f != nullptr){
        f->addChild(this);
    }
}

Node::~Node()
{
}

std::string printTree(Node* root, std::string acc, int n){
    std::string view = acc;
    if(root->value == nullptr){
        view += "scene\n";
    }
    else{
        view += root->value->name + "\n";
    }

    for (Node* a : root->children)
    {
        for (int i = 0; i <= n; i++)
        {
            view += "  |";
            
        }
        view =  printTree(a, view, n + 1);
         
    }
    return view;
}


void PropagateModel(Node* root, std::array<float, 16>* acc){
    if(root->value == nullptr){
        // ve directo a ver a los hijos
        for (Node* hijo: root->children)
        {
            std::array<float, 16> I = {1, 0, 0, 0,
                                       0, 1, 0, 0,
                                       0, 0, 1, 0,
                                       0, 0, 0, 1};
            PropagateModel(hijo, &I);
        }
        return;
    }

    bool childMustTrans = false;
    if(root->father->value == nullptr){
        if (root->value->mustTrans){
            // si caemos aqui es porque un elemento sin papa se tiene que transformar de alguna manera
            root->value->globalTransform = root->value->localTransform;
            childMustTrans = true;
            root->value->mustTrans = false;
        }
    }
    else{
        if(root->value->mustTrans){
            root->value->globalTransform = MultiplicarMatrices(&root->value->localTransform, acc);
            root->value->mustTrans = false;
        }
    }

    for (Node* hijo: root->children)
    {
        if(childMustTrans) hijo->value->mustTrans = true;

        PropagateModel(hijo, &root->value->globalTransform);
    }
}