#include "../../MyLibrary/Shader/MV1Shader/PixelShader.h"
#define USESPC false

// ピクセルシェーダーの入力
struct PS_INPUT
{
    float4 Position : SV_POSITION;
    float4 DiffuseColor : COLOR0;
#if USESPEC
    float4 SpecularColor : COLOR1;
#endif
    float2 TextureCoord0 : TEXCOORD0;
    float2 TextureCoord1 : TEXCOORD1;
};

// ピクセルシェーダーの出力
struct PS_OUTPUT
{
    float4 Color0 : SV_TARGET0; // 色
};

cbuffer Cbuff : register(b4)
{
    // 色RGB
    float3 color;
    // 画面の浸食度 1.0でcolor一色になる ようにしたいなあ
    float size;
}

Texture2D tex : register(t0);
Texture2D dissolveTex : register(t1);
SamplerState smp : register(s0);

// main関数
PS_OUTPUT main(PS_INPUT PSInput)
{
    PS_OUTPUT PSOutput;
	
    // いつもの
    // UV座標からテクスチャを画面に張り付ける
    float4 texCol = tex.Sample(smp, PSInput.TextureCoord0.xy);
	
    // 一回0～1を-1～1に変える
    float2 correctedUV = (PSInput.TextureCoord0.xy - 0.5) * 2.0;
    
    // 画面中央からこのピクセルへの距離で指定した色へlerp
    float distance = length(correctedUV) * size;
    // distanceの最大値が√2だから掛けて1になるようにする
    float4 vignnetColor = float4(color, 1.0);
    PSOutput.Color0 = lerp(texCol, vignnetColor, distance * 0.70710678118);
    
    return PSOutput;
}