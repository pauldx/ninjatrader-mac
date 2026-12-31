#version 150
#extension GL_ARB_gpu_shader5 : enable
#extension GL_ARB_shader_bit_encoding : enable
#extension GL_ARB_texture_cube_map_array : enable
#extension GL_ARB_texture_gather : enable
#extension GL_ARB_uniform_buffer_object : enable
#extension GL_ARB_viewport_array : enable
#extension GL_EXT_texture_array : enable
#extension GL_ARB_explicit_attrib_location : enable
#extension GL_ARB_fragment_coord_conventions : enable
#extension GL_ARB_sample_shading : enable
layout(std140) uniform block_ps_cb0 { vec4 ps_cb0[9]; };
uniform samplerBuffer ps_sampler0;
uniform sampler2D ps_sampler1;
uniform samplerBuffer ps_sampler2;
uniform sampler2D ps_sampler3;
vec4 R0=vec4(0.0);
vec4 R1=vec4(0.0);
vec4 R2=vec4(0.0);
vec4 R3=vec4(0.0);
vec4 R4=vec4(0.0);
vec4 R5=vec4(0.0);
vec4 R6=vec4(0.0);
vec4 R7=vec4(0.0);
vec4 R8=vec4(0.0);
vec4 R9=vec4(0.0);
vec4 R10=vec4(0.0);
vec4 R11=vec4(0.0);
vec4 R12=vec4(0.0);
vec4 R13=vec4(0.0);
vec4 R14=vec4(0.0);
vec4 R15=vec4(0.0);
vec4 tmp0=vec4(0.0);
vec4 tmp1=vec4(0.0);
precise vec4 tmp_precise[2];
in shader_in_out {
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
} shader_in;
vec4 ps_in[31];
vec4 ps_out[8];
layout(location = 0) out vec4 color_out0;
void main()
{
ps_in[0].xy = shader_in.reg0.xy;
ps_in[1].xyzw = shader_in.reg1.xyzw;
ps_in[2].xy = shader_in.reg2.xy;
ps_in[3].xy = shader_in.reg3.xy;
R0.x = uintBitsToFloat(floatBitsToInt(ps_cb0[1]).x == 0 ? 0xffffffffu : 0u);
R1.xyzw = (ps_cb0[2].xyzw * ps_cb0[1].yyyy);
R2.xyzw = (R3.xyzw);
tmp0.xyzw = (bool(floatBitsToUint(R0).x) ? R1.xyzw : R2.xyzw);
R1.xyzw = (tmp0.xyzw);
R3.xyzw = (R1.xyzw);
R0.x = (R0.x);
R0.y = uintBitsToFloat(floatBitsToInt(ps_cb0[1]).x != 0 ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R0).y))
{
R0.y = uintBitsToFloat(floatBitsToInt(ps_cb0[1]).x == 0x1 ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R0).y))
{
R0.yz = (ps_in[0].xy + -ps_cb0[2].xy);
R1.xy = (ps_cb0[2].zw + -ps_cb0[2].xy);
R0.y = (dot(R1.xy, R0.yz));
R0.z = (dot(R1.xy, R1.xy));
R0.y = (R0.y / R0.z);
R1.xyzw = (texelFetch(ps_sampler0, ivec4(0, 0, 0, 0).x).xyzw);
R0.z = (R1.x);
R2.xyzw = (texelFetch(ps_sampler0, ivec4(0x1, 0, 0, 0x1).x).xyzw);
R4.xyzw = (R2.xyzw);
R5.xyzw = (R2.xyzw);
R0.w = uintBitsToFloat(R0.y < R1.x ? 0xffffffffu : 0u);
R1.xyzw = (R6.xyzw);
tmp0.xyzw = (bool(floatBitsToUint(R0).w) ? R2.xyzw : R1.xyzw);
R1.xyzw = (tmp0.xyzw);
R6.xyzw = (R1.xyzw);
R1.x = (R0.w);
R0.w = uintBitsToFloat(~floatBitsToUint(R0).w);
if (bool(floatBitsToUint(R0).w))
{
R0.w = (intBitsToFloat(0x1 /* 1.40129846e-45 */));
for (;;)
{
R1.y = (R0.w);
R1.y = uintBitsToFloat(floatBitsToUint(R1).y >= floatBitsToUint(ps_cb0[3]).x ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R1).y))
{
break;
}
R1.y = (R0.w);
R2.x = intBitsToFloat(floatBitsToInt(R1).y * 0x2);
R2.xyzw = (texelFetch(ps_sampler0, floatBitsToInt(R2).x).xyzw);
R1.y = (R0.w);
R7.x = intBitsToFloat(floatBitsToInt(R1).y * 0x2);
R1.y = intBitsToFloat(floatBitsToInt(R7).x + 0x1);
R7.xyzw = (texelFetch(ps_sampler0, floatBitsToInt(R1).y).xyzw);
R5.xyzw = (R7.xyzw);
R1.y = (R0.z);
R1.y = uintBitsToFloat(R0.y >= R1.y ? 0xffffffffu : 0u);
R1.z = uintBitsToFloat(R2.x >= R0.y ? 0xffffffffu : 0u);
R1.y = uintBitsToFloat(floatBitsToUint(R1).y & floatBitsToUint(R1).z);
if (bool(floatBitsToUint(R1).y))
{
R8.xyzw = (R4.xyzw);
R1.y = (R0.z);
R1.y = (R0.y + -R1.y);
R1.z = (R0.z);
R1.z = (R2.x + -R1.z);
R1.y = (R1.y / R1.z);
R9.xyzw = (R7.xyzw + -R8.xyzw);
R9.xyzw = (R1.yyyy * R9.xyzw);
R8.xyzw = (R8.xyzw + R9.xyzw);
R6.xyzw = (R8.xyzw);
R1.x = (intBitsToFloat(0xffffffff /* -nan(ind) */));
break;
}
R0.z = (R2.x);
R4.xyzw = (R7.xyzw);
R1.y = (R0.w);
R1.y = intBitsToFloat(floatBitsToInt(R1).y + 0x1);
R0.w = (R1.y);
}
R0.y = (R1.x);
R1.y = uintBitsToFloat(~floatBitsToUint(R0).y);
R2.xyzw = (R5.xyzw);
R7.xyzw = (R6.xyzw);
tmp0.xyzw = (bool(floatBitsToUint(R1).y) ? R2.xyzw : R7.xyzw);
R2.xyzw = (tmp0.xyzw);
R6.xyzw = (R2.xyzw);
R1.y = (R1.x);
tmp0.y = (bool(floatBitsToUint(R0).y) ? R1.y : intBitsToFloat(0xffffffff /* -nan(ind) */));
R0.y = (tmp0.y);
R1.x = (R0.y);
}
R2.xyzw = (R6.xyzw);
R2.xyzw = (R2.xyzw * ps_cb0[1].yyyy);
R3.xyzw = (R2.xyzw);
R0.x = (intBitsToFloat(0xffffffff /* -nan(ind) */));
}
R0.y = (R0.x);
R0.y = uintBitsToFloat(~floatBitsToUint(R0).y);
if (bool(floatBitsToUint(R0).y))
{
R0.y = uintBitsToFloat(floatBitsToInt(ps_cb0[1]).x == 0x2 ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R0).y))
{
R0.y = (dot(ps_cb0[3].xy, ps_cb0[3].xy));
R1.y = (dot(ps_cb0[3].zw, ps_cb0[3].zw));
R1.z = (R0.y);
R1.w = (R1.y);
R2.xy = (R1.zw);
R2.zw = (ps_cb0[2].xy + ps_cb0[2].zw);
R2.zw = (ps_in[0].xy + -R2.zw);
R0.y = (dot(R2.zw, ps_cb0[3].xy));
R1.y = (dot(R2.zw, ps_cb0[3].zw));
R2.z = (R0.y);
R2.w = (R1.y);
R7.xy = (R2.zw);
R7.xy = (R7.xy / R2.xy);
R0.y = (dot(ps_cb0[2].zw, ps_cb0[3].xy));
R1.y = (dot(ps_cb0[2].zw, ps_cb0[3].zw));
R7.z = (R0.y);
R7.w = (R1.y);
R8.xy = (R7.zw);
R2.xy = (R8.xy / R2.xy);
R0.y = (dot(R7.xy, R7.xy));
R0.y = (sqrt(R0.y));
R1.y = (dot(R7.xy, R2.xy));
R1.y = (R1.y / R0.y);
R2.x = (dot(R2.xy, R2.xy));
R2.x = (R2.x + intBitsToFloat(0xbf800000 /* -1.00000000e+00 */));
R2.y = (R1.y * R1.y);
R2.x = (R2.y + -R2.x);
R2.x = (sqrt(R2.x));
R1.y = (-R1.y + R2.x);
R0.y = (R0.y / R1.y);
R8.xyzw = (texelFetch(ps_sampler0, ivec4(0, 0, 0, 0).x).xyzw);
R0.z = (R8.x);
R9.xyzw = (texelFetch(ps_sampler0, ivec4(0x1, 0, 0, 0x1).x).xyzw);
R4.xyzw = (R9.xyzw);
R5.xyzw = (R9.xyzw);
R1.y = uintBitsToFloat(R0.y < R8.x ? 0xffffffffu : 0u);
R8.xyzw = (R6.xyzw);
tmp0.xyzw = (bool(floatBitsToUint(R1).y) ? R9.xyzw : R8.xyzw);
R8.xyzw = (tmp0.xyzw);
R6.xyzw = (R8.xyzw);
R1.x = (R1.y);
R1.y = uintBitsToFloat(~floatBitsToUint(R1).y);
if (bool(floatBitsToUint(R1).y))
{
R0.w = (intBitsToFloat(0x1 /* 1.40129846e-45 */));
for (;;)
{
R1.y = (R0.w);
R1.y = uintBitsToFloat(floatBitsToUint(R1).y >= floatBitsToUint(ps_cb0[4]).x ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R1).y))
{
break;
}
R1.y = (R0.w);
R2.x = intBitsToFloat(floatBitsToInt(R1).y * 0x2);
R8.xyzw = (texelFetch(ps_sampler0, floatBitsToInt(R2).x).xyzw);
R1.y = (R0.w);
R2.x = intBitsToFloat(floatBitsToInt(R1).y * 0x2);
R1.y = intBitsToFloat(floatBitsToInt(R2).x + 0x1);
R9.xyzw = (texelFetch(ps_sampler0, floatBitsToInt(R1).y).xyzw);
R5.xyzw = (R9.xyzw);
R1.y = (R0.z);
R1.y = uintBitsToFloat(R0.y >= R1.y ? 0xffffffffu : 0u);
R2.x = uintBitsToFloat(R8.x >= R0.y ? 0xffffffffu : 0u);
R1.y = uintBitsToFloat(floatBitsToUint(R1).y & floatBitsToUint(R2).x);
if (bool(floatBitsToUint(R1).y))
{
R10.xyzw = (R4.xyzw);
R1.y = (R0.z);
R1.y = (R0.y + -R1.y);
R2.x = (R0.z);
R2.x = (R8.x + -R2.x);
R1.y = (R1.y / R2.x);
R11.xyzw = (R9.xyzw + -R10.xyzw);
R11.xyzw = (R1.yyyy * R11.xyzw);
R10.xyzw = (R10.xyzw + R11.xyzw);
R6.xyzw = (R10.xyzw);
R1.x = (intBitsToFloat(0xffffffff /* -nan(ind) */));
break;
}
R0.z = (R8.x);
R4.xyzw = (R9.xyzw);
R1.y = (R0.w);
R1.y = intBitsToFloat(floatBitsToInt(R1).y + 0x1);
R0.w = (R1.y);
}
R0.y = (R1.x);
R1.y = uintBitsToFloat(~floatBitsToUint(R0).y);
R8.xyzw = (R5.xyzw);
R9.xyzw = (R6.xyzw);
tmp0.xyzw = (bool(floatBitsToUint(R1).y) ? R8.xyzw : R9.xyzw);
R8.xyzw = (tmp0.xyzw);
R6.xyzw = (R8.xyzw);
R1.y = (R1.x);
tmp0.y = (bool(floatBitsToUint(R0).y) ? R1.y : intBitsToFloat(0xffffffff /* -nan(ind) */));
R0.y = (tmp0.y);
R1.x = (R0.y);
}
R8.xyzw = (R6.xyzw);
R8.xyzw = (R8.xyzw * ps_cb0[1].yyyy);
R3.xyzw = (R8.xyzw);
R0.x = (intBitsToFloat(0xffffffff /* -nan(ind) */));
}
R0.y = (R0.x);
R0.y = uintBitsToFloat(~floatBitsToUint(R0).y);
if (bool(floatBitsToUint(R0).y))
{
R0.y = uintBitsToFloat(floatBitsToInt(ps_cb0[1]).x == 0x3 ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R0).y))
{
R0.y = uintBitsToFloat(floatBitsToInt(ps_cb0[3]).w != 0 ? 0xffffffffu : 0u);
R1.y = (dot(ps_in[0].xy, ps_cb0[2].xy));
R1.y = (R1.y + ps_cb0[2].z);
R2.x = (R1.y);
R1.y = (dot(ps_in[0].xy, ps_cb0[3].xy));
R1.y = (R1.y + ps_cb0[3].z);
R2.y = (R1.y);
R7.xy = (R2.xy);
R8.xyzw = (texture(ps_sampler1, R7.xy).xyzw);
R9.xyzw = (R8.xyzw);
tmp0.y = (bool(floatBitsToUint(R0).y) ? intBitsToFloat(0x3f800000 /* 1.00000000e+00 */) : R8.w);
R0.y = (tmp0.y);
R9.w = (R0.y);
R8.xyzw = (R9.xyzw);
R8.xyzw = (R8.xyzw * ps_cb0[1].yyyy);
R3.xyzw = (R8.xyzw);
R0.x = (intBitsToFloat(0xffffffff /* -nan(ind) */));
}
R0.y = (R0.x);
R1.y = uintBitsToFloat(~floatBitsToUint(R0).y);
R8.xyzw = (R10.xyzw);
R7.x = (bool(floatBitsToUint(R0).y) ? R8.x : intBitsToFloat(0 /* 0.00000000e+00 */));
R10.x = (R7.x);
R8.xyzw = (R10.xyzw);
R7.x = (bool(floatBitsToUint(R0).y) ? R8.y : intBitsToFloat(0 /* 0.00000000e+00 */));
R10.y = (R7.x);
R8.xyzw = (R10.xyzw);
R7.x = (bool(floatBitsToUint(R0).y) ? R8.z : intBitsToFloat(0 /* 0.00000000e+00 */));
R10.z = (R7.x);
R8.xyzw = (R10.xyzw);
R7.x = (bool(floatBitsToUint(R0).y) ? R8.w : ps_cb0[1].y);
R10.w = (R7.x);
R8.xyzw = (R10.xyzw);
R11.xyzw = (R3.xyzw);
tmp0.xyzw = (bool(floatBitsToUint(R1).y) ? R8.xyzw : R11.xyzw);
R8.xyzw = (tmp0.xyzw);
R3.xyzw = (R8.xyzw);
R1.y = (R0.x);
tmp0.y = (bool(floatBitsToUint(R0).y) ? R1.y : intBitsToFloat(0xffffffff /* -nan(ind) */));
R0.y = (tmp0.y);
R0.x = (R0.y);
}
}
}
R8.xyzw = (R3.xyzw);
R11.xyzw = (R8.xyzw);
R0.y = uintBitsToFloat(floatBitsToUint(ps_cb0[5]).x < 0x4u ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R0).y))
{
R0.y = uintBitsToFloat(floatBitsToInt(ps_cb0[5]).x == 0 ? 0xffffffffu : 0u);
R12.xyzw = (ps_cb0[6].xyzw * ps_cb0[5].yyyy);
R13.xyzw = (R3.xyzw);
tmp0.xyzw = (bool(floatBitsToUint(R0).y) ? R12.xyzw : R13.xyzw);
R12.xyzw = (tmp0.xyzw);
R3.xyzw = (R12.xyzw);
R0.x = (R0.y);
R0.y = uintBitsToFloat(floatBitsToInt(ps_cb0[5]).x != 0 ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R0).y))
{
R0.y = uintBitsToFloat(floatBitsToInt(ps_cb0[5]).x == 0x1 ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R0).y))
{
R7.xy = (ps_in[0].xy + -ps_cb0[6].xy);
R12.xy = (ps_cb0[6].zw + -ps_cb0[6].xy);
R0.y = (dot(R12.xy, R7.xy));
R1.y = (dot(R12.xy, R12.xy));
R0.y = (R0.y / R1.y);
R12.xyzw = (texelFetch(ps_sampler2, ivec4(0, 0, 0, 0).x).xyzw);
R0.z = (R12.x);
R13.xyzw = (texelFetch(ps_sampler2, ivec4(0x1, 0, 0, 0x1).x).xyzw);
R4.xyzw = (R13.xyzw);
R5.xyzw = (R13.xyzw);
R1.y = uintBitsToFloat(R0.y < R12.x ? 0xffffffffu : 0u);
R12.xyzw = (R6.xyzw);
tmp0.xyzw = (bool(floatBitsToUint(R1).y) ? R13.xyzw : R12.xyzw);
R12.xyzw = (tmp0.xyzw);
R6.xyzw = (R12.xyzw);
R1.x = (R1.y);
R1.y = uintBitsToFloat(~floatBitsToUint(R1).y);
if (bool(floatBitsToUint(R1).y))
{
R0.w = (intBitsToFloat(0x1 /* 1.40129846e-45 */));
for (;;)
{
R1.y = (R0.w);
R1.y = uintBitsToFloat(floatBitsToUint(R1).y >= floatBitsToUint(ps_cb0[7]).x ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R1).y))
{
break;
}
R1.y = (R0.w);
R7.x = intBitsToFloat(floatBitsToInt(R1).y * 0x2);
R12.xyzw = (texelFetch(ps_sampler2, floatBitsToInt(R7).x).xyzw);
R1.y = (R0.w);
R7.x = intBitsToFloat(floatBitsToInt(R1).y * 0x2);
R1.y = intBitsToFloat(floatBitsToInt(R7).x + 0x1);
R13.xyzw = (texelFetch(ps_sampler2, floatBitsToInt(R1).y).xyzw);
R5.xyzw = (R13.xyzw);
R1.y = (R0.z);
R1.y = uintBitsToFloat(R0.y >= R1.y ? 0xffffffffu : 0u);
R7.x = uintBitsToFloat(R12.x >= R0.y ? 0xffffffffu : 0u);
R1.y = uintBitsToFloat(floatBitsToUint(R1).y & floatBitsToUint(R7).x);
if (bool(floatBitsToUint(R1).y))
{
R14.xyzw = (R4.xyzw);
R1.y = (R0.z);
R1.y = (R0.y + -R1.y);
R7.x = (R0.z);
R7.x = (R12.x + -R7.x);
R1.y = (R1.y / R7.x);
R15.xyzw = (R13.xyzw + -R14.xyzw);
R15.xyzw = (R1.yyyy * R15.xyzw);
R14.xyzw = (R14.xyzw + R15.xyzw);
R6.xyzw = (R14.xyzw);
R1.x = (intBitsToFloat(0xffffffff /* -nan(ind) */));
break;
}
R0.z = (R12.x);
R4.xyzw = (R13.xyzw);
R1.y = (R0.w);
R1.y = intBitsToFloat(floatBitsToInt(R1).y + 0x1);
R0.w = (R1.y);
}
R0.y = (R1.x);
R1.y = uintBitsToFloat(~floatBitsToUint(R0).y);
R12.xyzw = (R5.xyzw);
R13.xyzw = (R6.xyzw);
tmp0.xyzw = (bool(floatBitsToUint(R1).y) ? R12.xyzw : R13.xyzw);
R12.xyzw = (tmp0.xyzw);
R6.xyzw = (R12.xyzw);
R1.y = (R1.x);
tmp0.y = (bool(floatBitsToUint(R0).y) ? R1.y : intBitsToFloat(0xffffffff /* -nan(ind) */));
R0.y = (tmp0.y);
R1.x = (R0.y);
}
R12.xyzw = (R6.xyzw);
R12.xyzw = (R12.xyzw * ps_cb0[5].yyyy);
R3.xyzw = (R12.xyzw);
R0.x = (intBitsToFloat(0xffffffff /* -nan(ind) */));
}
R0.y = (R0.x);
R0.y = uintBitsToFloat(~floatBitsToUint(R0).y);
if (bool(floatBitsToUint(R0).y))
{
R0.y = uintBitsToFloat(floatBitsToInt(ps_cb0[5]).x == 0x2 ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R0).y))
{
R0.y = (dot(ps_cb0[7].xy, ps_cb0[7].xy));
R1.y = (dot(ps_cb0[7].zw, ps_cb0[7].zw));
R1.z = (R0.y);
R1.w = (R1.y);
R1.yz = (R1.zw);
R7.xy = (ps_cb0[6].xy + ps_cb0[6].zw);
R7.xy = (ps_in[0].xy + -R7.xy);
R0.y = (dot(R7.xy, ps_cb0[7].xy));
R1.w = (dot(R7.xy, ps_cb0[7].zw));
R2.z = (R0.y);
R2.w = (R1.w);
R2.zw = (R2.zw);
R2.zw = (R2.zw / R1.yz);
R0.y = (dot(ps_cb0[6].zw, ps_cb0[7].xy));
R1.w = (dot(ps_cb0[6].zw, ps_cb0[7].zw));
R7.z = (R0.y);
R7.w = (R1.w);
R7.xy = (R7.zw);
R1.yz = (R7.xy / R1.yz);
R0.y = (dot(R2.zw, R2.zw));
R0.y = (sqrt(R0.y));
R1.w = (dot(R2.zw, R1.yz));
R1.w = (R1.w / R0.y);
R1.y = (dot(R1.yz, R1.yz));
R1.y = (R1.y + intBitsToFloat(0xbf800000 /* -1.00000000e+00 */));
R1.z = (R1.w * R1.w);
R1.y = (R1.z + -R1.y);
R1.y = (sqrt(R1.y));
R1.y = (-R1.w + R1.y);
R0.y = (R0.y / R1.y);
R7.xyzw = (texelFetch(ps_sampler2, ivec4(0, 0, 0, 0).x).xyzw);
R0.z = (R7.x);
R12.xyzw = (texelFetch(ps_sampler2, ivec4(0x1, 0, 0, 0x1).x).xyzw);
R4.xyzw = (R12.xyzw);
R5.xyzw = (R12.xyzw);
R1.y = uintBitsToFloat(R0.y < R7.x ? 0xffffffffu : 0u);
R7.xyzw = (R6.xyzw);
tmp0.xyzw = (bool(floatBitsToUint(R1).y) ? R12.xyzw : R7.xyzw);
R7.xyzw = (tmp0.xyzw);
R6.xyzw = (R7.xyzw);
R1.x = (R1.y);
R1.y = uintBitsToFloat(~floatBitsToUint(R1).y);
if (bool(floatBitsToUint(R1).y))
{
R0.w = (intBitsToFloat(0x1 /* 1.40129846e-45 */));
for (;;)
{
R1.y = (R0.w);
R1.y = uintBitsToFloat(floatBitsToUint(R1).y >= floatBitsToUint(ps_cb0[8]).x ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R1).y))
{
break;
}
R1.y = (R0.w);
R7.x = intBitsToFloat(floatBitsToInt(R1).y * 0x2);
R7.xyzw = (texelFetch(ps_sampler2, floatBitsToInt(R7).x).xyzw);
R1.y = (R0.w);
R12.x = intBitsToFloat(floatBitsToInt(R1).y * 0x2);
R1.y = intBitsToFloat(floatBitsToInt(R12).x + 0x1);
R12.xyzw = (texelFetch(ps_sampler2, floatBitsToInt(R1).y).xyzw);
R5.xyzw = (R12.xyzw);
R1.y = (R0.z);
R1.y = uintBitsToFloat(R0.y >= R1.y ? 0xffffffffu : 0u);
R1.z = uintBitsToFloat(R7.x >= R0.y ? 0xffffffffu : 0u);
R1.y = uintBitsToFloat(floatBitsToUint(R1).y & floatBitsToUint(R1).z);
if (bool(floatBitsToUint(R1).y))
{
R13.xyzw = (R4.xyzw);
R1.y = (R0.z);
R1.y = (R0.y + -R1.y);
R1.z = (R0.z);
R1.z = (R7.x + -R1.z);
R1.y = (R1.y / R1.z);
R14.xyzw = (R12.xyzw + -R13.xyzw);
R14.xyzw = (R1.yyyy * R14.xyzw);
R13.xyzw = (R13.xyzw + R14.xyzw);
R6.xyzw = (R13.xyzw);
R1.x = (intBitsToFloat(0xffffffff /* -nan(ind) */));
break;
}
R0.z = (R7.x);
R4.xyzw = (R12.xyzw);
R1.y = (R0.w);
R1.y = intBitsToFloat(floatBitsToInt(R1).y + 0x1);
R0.w = (R1.y);
}
R0.y = (R1.x);
R0.y = uintBitsToFloat(~floatBitsToUint(R0).y);
R1.xyzw = (R5.xyzw);
R4.xyzw = (R6.xyzw);
tmp0.xyzw = (bool(floatBitsToUint(R0).y) ? R1.xyzw : R4.xyzw);
R1.xyzw = (tmp0.xyzw);
R6.xyzw = (R1.xyzw);
}
R1.xyzw = (R6.xyzw);
R1.xyzw = (R1.xyzw * ps_cb0[5].yyyy);
R3.xyzw = (R1.xyzw);
R0.x = (intBitsToFloat(0xffffffff /* -nan(ind) */));
}
R0.y = (R0.x);
R0.y = uintBitsToFloat(~floatBitsToUint(R0).y);
if (bool(floatBitsToUint(R0).y))
{
R0.y = uintBitsToFloat(floatBitsToInt(ps_cb0[5]).x == 0x3 ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R0).y))
{
R0.y = uintBitsToFloat(floatBitsToInt(ps_cb0[7]).w != 0 ? 0xffffffffu : 0u);
R0.z = (dot(ps_in[0].xy, ps_cb0[6].xy));
R0.z = (R0.z + ps_cb0[6].z);
R2.x = (R0.z);
R0.z = (dot(ps_in[0].xy, ps_cb0[7].xy));
R0.z = (R0.z + ps_cb0[7].z);
R2.y = (R0.z);
R0.zw = (R2.xy);
R1.xyzw = (texture(ps_sampler3, R0.zw).xyzw);
R9.xyzw = (R1.xyzw);
tmp0.y = (bool(floatBitsToUint(R0).y) ? intBitsToFloat(0x3f800000 /* 1.00000000e+00 */) : R1.w);
R0.y = (tmp0.y);
R9.w = (R0.y);
R1.xyzw = (R9.xyzw);
R1.xyzw = (R1.xyzw * ps_cb0[5].yyyy);
R3.xyzw = (R1.xyzw);
R0.x = (intBitsToFloat(0xffffffff /* -nan(ind) */));
}
R0.x = (R0.x);
R0.y = uintBitsToFloat(~floatBitsToUint(R0).x);
R1.xyzw = (R10.xyzw);
tmp0.z = (bool(floatBitsToUint(R0).x) ? R1.x : intBitsToFloat(0 /* 0.00000000e+00 */));
R0.z = (tmp0.z);
R10.x = (R0.z);
R1.xyzw = (R10.xyzw);
tmp0.z = (bool(floatBitsToUint(R0).x) ? R1.y : intBitsToFloat(0 /* 0.00000000e+00 */));
R0.z = (tmp0.z);
R10.y = (R0.z);
R1.xyzw = (R10.xyzw);
tmp0.z = (bool(floatBitsToUint(R0).x) ? R1.z : intBitsToFloat(0 /* 0.00000000e+00 */));
R0.z = (tmp0.z);
R10.z = (R0.z);
R1.xyzw = (R10.xyzw);
tmp0.x = (bool(floatBitsToUint(R0).x) ? R1.w : ps_cb0[5].y);
R0.x = (tmp0.x);
R10.w = (R0.x);
R1.xyzw = (R10.xyzw);
R2.xyzw = (R3.xyzw);
tmp0.xyzw = (bool(floatBitsToUint(R0).y) ? R1.xyzw : R2.xyzw);
R0.xyzw = (tmp0.xyzw);
R3.xyzw = (R0.xyzw);
}
}
}
R0.xyzw = (R3.xyzw);
R0.xyzw = (R8.xyzw * R0.wwww);
R11.xyzw = (R0.xyzw);
}
R0.x = (bool(floatBitsToUint(ps_cb0[0]).x) ? intBitsToFloat(0xffffffff /* -nan(ind) */) : intBitsToFloat(0 /* 0.00000000e+00 */));
if (bool(floatBitsToUint(R0).x))
{
R0.xy = (dFdx(ps_in[1].xy));
R0.zw = (dFdy(ps_in[1].xy));
R1.x = (R0.x);
R1.y = (R0.z);
R1.xy = (R1.xy);
R0.x = (R0.y);
R0.y = (R0.w);
R0.xy = (R0.xy);
R0.z = (bool(floatBitsToUint(ps_cb0[0]).y) ? intBitsToFloat(0xffffffff /* -nan(ind) */) : intBitsToFloat(0 /* 0.00000000e+00 */));
R0.z = uintBitsToFloat(~floatBitsToUint(R0).z);
if (bool(floatBitsToUint(R0).z))
{
R0.zw = (ps_in[1].xx * intBitsToFloat(ivec4(0x40000000 /* 2.00000000e+00 */, 0x40000000 /* 2.00000000e+00 */, 0x40000000 /* 2.00000000e+00 */, 0x40000000 /* 2.00000000e+00 */)).zw);
R0.zw = (R0.zw * R1.xy);
R0.zw = (R0.zw + -R0.xy);
R1.z = (dot(R0.zw, ps_in[1].zw));
R1.z = uintBitsToFloat(R1.z < intBitsToFloat(0 /* 0.00000000e+00 */) ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R1).z))
    discard;
R1.zw = (ps_in[2].xy * R0.zz);
R0.zw = (ps_in[3].xy * R0.ww);
R0.zw = (R1.zw + R0.zw);
R0.z = (dot(R0.zw, R0.zw));
R0.z = (sqrt(R0.z));
R0.w = (ps_in[1].x * ps_in[1].x);
R0.w = (R0.w + -ps_in[1].y);
R0.z = (R0.z + -abs(R0.w));
R0.z = uintBitsToFloat(R0.z < intBitsToFloat(0 /* 0.00000000e+00 */) ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R0).z))
    discard;
} else {
R2.xyzw = (ps_in[1].xxyy * intBitsToFloat(ivec4(0x40000000 /* 2.00000000e+00 */, 0x40000000 /* 2.00000000e+00 */, 0x40000000 /* 2.00000000e+00 */, 0x40000000 /* 2.00000000e+00 */)).xyzw);
R0.zw = (R2.xy * R1.xy);
R0.xy = (R2.zw * R0.xy);
R0.xy = (R0.zw + R0.xy);
R0.z = (dot(R0.xy, ps_in[1].zw));
R0.z = uintBitsToFloat(R0.z < intBitsToFloat(0 /* 0.00000000e+00 */) ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R0).z))
    discard;
R0.zw = (ps_in[2].xy * R0.xx);
R0.xy = (ps_in[3].xy * R0.yy);
R0.xy = (R0.zw + R0.xy);
R0.x = (dot(R0.xy, R0.xy));
R0.x = (sqrt(R0.x));
R0.y = (dot(ps_in[1].xy, ps_in[1].xy));
R0.y = (R0.y + intBitsToFloat(0xbf800000 /* -1.00000000e+00 */));
R0.x = (R0.x + -abs(R0.y));
R0.x = uintBitsToFloat(R0.x < intBitsToFloat(0 /* 0.00000000e+00 */) ? 0xffffffffu : 0u);
if (bool(floatBitsToUint(R0).x))
    discard;
}
} else {
R0.x = (bool(floatBitsToUint(ps_cb0[0]).y) ? intBitsToFloat(0xffffffff /* -nan(ind) */) : intBitsToFloat(0 /* 0.00000000e+00 */));
R0.y = uintBitsToFloat(~floatBitsToUint(R0).x);
R1.xyz = (ps_in[1].xxy * ps_in[1].xxy);
R0.z = (R1.x + -ps_in[1].y);
R0.z = (R0.z * ps_in[1].z);
R0.z = uintBitsToFloat(R0.z < intBitsToFloat(0 /* 0.00000000e+00 */) ? 0xffffffffu : 0u);
R0.y = uintBitsToFloat(floatBitsToUint(R0).y & floatBitsToUint(R0).z);
if (bool(floatBitsToUint(R0).y))
    discard;
R0.y = (dot(ps_in[1].xy, ps_in[1].xy));
R0.y = (R0.y + intBitsToFloat(0xbf800000 /* -1.00000000e+00 */));
R0.y = (R0.y * ps_in[1].z);
R0.y = uintBitsToFloat(R0.y < intBitsToFloat(0 /* 0.00000000e+00 */) ? 0xffffffffu : 0u);
R0.x = uintBitsToFloat(floatBitsToUint(R0).x & floatBitsToUint(R0).y);
if (bool(floatBitsToUint(R0).x))
    discard;
}
ps_out[0].xyzw = (R11.xyzw);
color_out0 = ps_out[0];
return;
}
