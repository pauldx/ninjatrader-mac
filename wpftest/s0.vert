#version 150
#extension GL_ARB_gpu_shader5 : enable
#extension GL_ARB_shader_bit_encoding : enable
#extension GL_ARB_texture_cube_map_array : enable
#extension GL_ARB_texture_gather : enable
#extension GL_ARB_uniform_buffer_object : enable
#extension GL_ARB_viewport_array : enable
#extension GL_EXT_texture_array : enable
#extension GL_ARB_draw_instanced : enable
#extension GL_ARB_explicit_attrib_location : enable
invariant gl_Position;
layout(std140) uniform block_vs_cb0 { vec4 vs_cb0[4]; };
vec4 vs_out[16];
vec4 R0;
vec4 tmp0;
vec4 tmp1;
precise vec4 tmp_precise[2];
layout(location = 0) in vec4 vs_in0;
uniform vec4 pos_fixup;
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
void setup_vs_output(in vec4 outputs[16])
{
gl_Position.xyzw = outputs[4].xyzw;
shader_out.reg0.xy = outputs[0].xy;
shader_out.reg1.xyzw = outputs[1].xyzw;
shader_out.reg2.xy = outputs[2].xy;
shader_out.reg3.xy = outputs[3].xy;
shader_out.reg4.xyzw = outputs[4].xyzw;
}
void main()
{
R0.x = (dot(vs_in0.xy, vs_cb0[0].xy));
R0.x = (R0.x + vs_cb0[0].z);
R0.y = (dot(vs_in0.xy, vs_cb0[1].xy));
R0.y = (R0.y + vs_cb0[1].z);
R0.z = (R0.x);
R0.w = (R0.y);
vs_out[0].xy = (R0.zw);
R0.z = (vs_cb0[2].x * R0.x);
R0.w = (vs_cb0[2].y * R0.y);
R0.z = (R0.z + R0.w);
R0.z = (R0.z + vs_cb0[2].z);
R0.x = (vs_cb0[3].x * R0.x);
R0.y = (vs_cb0[3].y * R0.y);
R0.x = (R0.x + R0.y);
R0.x = (R0.x + vs_cb0[3].z);
R0.y = (R0.z);
R0.z = (R0.x);
R0.xy = (R0.yz);
R0.z = (vs_cb0[2].w);
R0.w = (vs_cb0[3].w);
R0.zw = (R0.zw);
R0.xy = (R0.xy * R0.zw);
R0.xy = (R0.xy + intBitsToFloat(ivec4(0xbf800000 /* -1.00000000e+00 */, 0x3f800000 /* 1.00000000e+00 */, 0 /* 0.00000000e+00 */, 0 /* 0.00000000e+00 */)).xy);
R0.xy = (R0.xy);
R0.z = (intBitsToFloat(0 /* 0.00000000e+00 */));
R0.w = (intBitsToFloat(0x3f800000 /* 1.00000000e+00 */));
vs_out[4].xyzw = (R0.xyzw);
vs_out[1].xyzw = (intBitsToFloat(ivec4(0x3f800000 /* 1.00000000e+00 */, 0 /* 0.00000000e+00 */, 0x3f800000 /* 1.00000000e+00 */, 0x3f800000 /* 1.00000000e+00 */)).xyzw);
vs_out[2].xy = (intBitsToFloat(ivec4(0x3f800000 /* 1.00000000e+00 */, 0 /* 0.00000000e+00 */, 0 /* 0.00000000e+00 */, 0 /* 0.00000000e+00 */)).xy);
vs_out[3].xy = (intBitsToFloat(ivec4(0 /* 0.00000000e+00 */, 0x3f800000 /* 1.00000000e+00 */, 0 /* 0.00000000e+00 */, 0 /* 0.00000000e+00 */)).xy);
setup_vs_output(vs_out);
gl_Position.y = gl_Position.y * pos_fixup.y;
gl_Position.xy += pos_fixup.zw * gl_Position.ww;
gl_Position.z = gl_Position.z * 2.0 - gl_Position.w;
return;
}
