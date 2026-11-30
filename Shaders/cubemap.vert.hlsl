#include "Uniforms.hlsli"

cbuffer Matrices : register(FRAME_SLOT, VERTEX_UNIFORM_SPACE)
{
    float4x4 View;
    float4x4 Projection;
};

struct Input
{
    float3 Position : TEXCOORD0;
};

struct Output
{
    float3 TexCoord : TEXCOORD0;
    float4 Position : SV_Position;
};

Output main(Input input)
{
    Output output;
    
    output.TexCoord = input.Position;
    float3 dir = mul((float3x3) View, input.Position);
    float4 pos = mul(Projection, float4(dir, 1.0));
    output.Position = pos.xyww;
    
    return output;
}