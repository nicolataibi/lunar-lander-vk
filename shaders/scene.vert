#version 460
layout(location=0) in vec4 p;
layout(location=1) in vec4 c;
layout(location=0) out vec4 color;
void main(){gl_Position=vec4(p.x/640-1,1-p.y/360,0,1);color=c;}
