#version 460 core
out vec4 FragColor;

in vec3 ourColor;
in vec2 TexCoord;

uniform bool hasTexture;
uniform sampler2D texture1;
uniform sampler2D texture2;
void main()
{
    if (hasTexture){
        FragColor = mix(texture(texture1, TexCoord), texture(texture2, TexCoord), 0.2) * vec4(ourColor, 1.0);
    }
    else {
        FragColor = vec4(ourColor, 1.0);
    }
}