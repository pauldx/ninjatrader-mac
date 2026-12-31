#version 150
out shader_in_out {
    vec4 reg0;
    vec4 reg1;
    flat vec4 reg2;
    flat vec4 reg3;
    vec4 reg4;
    vec4 reg5;
    vec4 reg6;
    vec4 reg7;
    vec4 reg8;
    vec4 reg9;
    vec4 reg10;
    vec4 reg11;
    vec4 reg12;
    vec4 reg13;
    vec4 reg14;
    vec4 reg15;
    vec4 reg16;
    vec4 reg17;
    vec4 reg18;
    vec4 reg19;
    vec4 reg20;
    vec4 reg21;
    vec4 reg22;
    vec4 reg23;
    vec4 reg24;
    vec4 reg25;
    vec4 reg26;
    vec4 reg27;
    vec4 reg28;
    vec4 reg29;
    vec4 reg30;
} shader_out;
void main(){vec2 p=vec2(gl_VertexID==1?3.:-1.,gl_VertexID==2?3.:-1.);gl_Position=vec4(p,0,1);shader_out.reg0=vec4(p,0,0);shader_out.reg1=vec4(1,0,1,1);shader_out.reg2=vec4(1,0,0,0);shader_out.reg3=vec4(0,1,0,0);shader_out.reg4=gl_Position;}
