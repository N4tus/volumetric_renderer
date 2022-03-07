#version 450

in vec4 vertexPosition;
out vec2 texCoord;

void main() {
    gl_Position = vertexPosition;
    texCoord = (vertexPosition.xy+1.0)/2.0;
}
