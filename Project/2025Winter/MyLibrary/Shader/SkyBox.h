#pragma once
#include <string>
#include <memory>
#include "MyLibrary/Actor/Actor.h"

#include <DxLib.h>

class Camera;
class Model;

// 正距円筒図法?とやらのシェーダー
// 画像を球状にスクリーンに貼り付けられる
// ゆがみなく貼り付けるには縦横比が1：2の画像じゃないといけないらしい
class SkyBox
{
public:
	~SkyBox();

	// スカイボックスのテクスチャはたいていサイズがでかいのでImageStoreで取り扱わないようにした
	// というかImageStoreの仕様を早急に改善しないと　全部読み込んでるから重たいんだよな
	void Init(const std::string& texturePath);
	void Update();
	void Draw() const;

private:

	struct CBuffer
	{
		MATRIX cameraDirMat;
	};

	// スカイボックスシェーダー
	int m_psH = -1;
	int m_imgH = -1;
	int m_cbuffH = -1;
	CBuffer* m_cBuff;
};

