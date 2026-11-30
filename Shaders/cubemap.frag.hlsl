#include "Uniforms.hlsli"

TextureCube<float4> cubemap_texture : register(t0, FRAGMENT_TEXTURE_SPACE);
SamplerState cubemap_sampler : register(s0, FRAGMENT_TEXTURE_SPACE);
 
float4 main(float3 dir : TEXCOORD0) : SV_Target0
{
    return cubemap_texture.Sample(cubemap_sampler, dir);
}