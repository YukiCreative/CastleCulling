#pragma once
#include "MyLibrary/Geometry/Vector3.h"
#include "MyLibrary/Geometry/Vector2.h"
#include <memory>
#include <string>

#define ToString(type) #type

class Image;
struct UIStatus;

// UIの基底クラス
// 3Dの描画後に描画される
class UIBase abstract
{
public:
	UIBase();
	virtual ~UIBase() {}

	virtual void Update() abstract;
	virtual void Draw() const abstract;

	const std::string& GetName() const;
	const std::string& GetKind() const;
	void SetPos(const Vector2& pos);
	const Vector2& GetPos() const;

	void SetScale(float scale);
	float GetScale() const;

	std::shared_ptr<UIStatus> GetData() const { return m_data; }

	void SetIsDraw(const bool isDraw) { m_isDraw = isDraw; }
	bool IsDraw() const { return m_isDraw; }

	// パラメータを反映
	// それぞれの派生クラスでスケールとかの情報を解釈する必要があるのでvirtualで宣言
	virtual void Commit() abstract;

	void Delete() { m_isDeleted = true; }
	bool IsDeleted() const { return m_isDeleted; }

protected:

	std::shared_ptr<UIStatus> m_data;

	// 描画するかしないかを設定できるように
	bool m_isDraw = true;

	// 消えます
	bool m_isDeleted = false;
};

