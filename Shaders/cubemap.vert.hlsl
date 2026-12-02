#include "Uniforms.hlsli"

cbuffer Matrices : register(FRAME_SLOT, VERTEX_UNIFORM_SPACE)
{
    float4x4 View;
    float4x4 Projection;
};

struct Input
{
    float3 position : TEXCOORD0;
};

struct Output
{
    float3 texcoord : TEXCOORD0;
    float4 position : SV_Position;
};

Output main(Input input)
{
    Output output;
    output.texcoord = input.position;
    float3 dir = mul((float3x3) View, input.position);
    float4 pos = mul(Projection, float4(dir, 1.0));
    output.position = pos.xyww;
    return output;
}