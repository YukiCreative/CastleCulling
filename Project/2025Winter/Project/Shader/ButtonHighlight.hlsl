Texture2D tex : register(t0);
SamplerState smp : register(s0);

cbuffer Bright : register(b4)
{
    // 0～1
    float bright;
    // 0～1
    float alpha;
    float2 dammy;
};

struct PS_INPUT
{
    float4 Position : SV_POSITION; // 座標
    float4 DiffuseColor : COLOR0; // ディフューズカラー
    //float4 SpecularColor : COLOR1; // スペキュラカラー
    float2 TextureCoord0 : TEXCOORD0; // テクスチャ座標０
    float2 TextureCoord1 : TEXCOORD1; // テクスチャ座標１
};

float4 main(PS_INPUT input) : SV_TARGET
{
    // brightの数値だけ輝度を下げる
    
    float4 col = tex.Sample(smp, input.TextureCoord0);
    // brightが1に近い程元の画像の明るさ
    col = lerp(float4(0, 0, 0, col.a), col, bright);
    
    col.a *= alpha;
    
    return col;
}