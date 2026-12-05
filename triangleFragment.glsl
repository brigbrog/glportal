/*
static const char *fragmentShaderSource =  "varying lowp vec4 col;\n"
                                          "void main() {\n"
                                          "   gl_FragColor = col;\n"
  					  "}\n";
*/

varying lowp vec4 col;

void main() {
	gl_FragColor = col;
}
