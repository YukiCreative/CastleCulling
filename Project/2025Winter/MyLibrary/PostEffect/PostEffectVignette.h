#pragma once

#include "MyLibrary/Geometry/Vector3.h"

#include "PostEffect.h"

class PostEffectVignette : public PostEffect
{
public:
	~PostEffectVignette();

	void Init() override;
	void Update() override;
	void Draw(const int rt) const override;

	void SetColor(const Vector3& color);
	void SetSize(const float size);

private:

	struct CBuffer
	{
		Vector3 color;
		float size;
	};

	CBuffer* m_cBuff = nullptr;
	int m_cBuffH = -1;

};

