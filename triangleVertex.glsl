/*
From Qt Docs hello world OpenGL tutorial

static const char *vertexShaderSource = "attribute highp vec4 posAttr;\n"
                                        "attribute lowp vec4 colAttr;\n"
                                        "varying lowp vec4 col;\n"
                                        "uniform highp mat4 matrix;\n"
                                        "void main() {\n"
                                        "   col = colAttr;\n"
                                        "   gl_Position = matrix * posAttr;\n"
                                        "}\n";

*/


attribute highp vec4 posAttr;
attribute lowp vec4 colAttr;

varying lowp vec4 col;
uniform highp mat4 matrix;

void main() {
    col = colAttr;
    gl_Position = matrix * posAttr;
}
