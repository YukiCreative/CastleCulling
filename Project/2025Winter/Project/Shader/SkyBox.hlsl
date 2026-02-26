Texture2D tex : register(t0);
SamplerState smp : register(s0);

cbuffer CameraDirMat : register(b4)
{
    // これをスクリーンのUVに掛ければそのピクセルがカメラからどの方向に伸びているかのベクトルが出ます
    Matrix cameraMat;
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
    // スクリーンのUVを0～1から-1～1に変換
    // 4x4行列と掛け算するのでfloat4
    float4 correctedScreenUV = float4(input.TextureCoord0 * 2.0 - 1.0, 1.0, 1.0);
    // 反転したら直った　ヤッター
    correctedScreenUV.y *= -1;
    
    // 例の行列と掛け算してこのピクセルの視錐台での位置が分かる
    float4 worldPos = mul(cameraMat, correctedScreenUV);
    // farの位置にあるのをnearにしている？
    worldPos.xyz /= worldPos.w;
    
    float3 dir = normalize(worldPos.xyz);
    
    // カメラからスクリーンの1ピクセルの向きがどの色になるかを計算
    // 経度（左右）
    float u = atan2(dir.x, dir.z);
    // -π～πを0～1に変換
    u = (u / 3.1415926535) * 0.5 + 0.5;
    // 緯度（上下）
    float v = asin(-dir.y);
    // -π/2～π/2 を 0～1 に変換
    v = v * (1.0 / 3.1415926535) + 0.5;

    // まとめて
    float2 uv = float2(u, v);

    // 色参照
    float4 color = tex.Sample(smp, uv);

    // 返す
    return color;
}