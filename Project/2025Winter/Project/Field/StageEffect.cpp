#include "StageEffect.h"

#include "MyLibrary/Effect/EffectManager.h"
#include "MyLibrary/Effect/EffekseerEffect.h"
#include "MyLibrary/Geometry/Geometry.h"
#include "MyLibrary/Physics/NoCollidable.h"

namespace
{
	const std::string kFileExtension = ".efkefc";
}

StageEffect::StageEffect() :
	Actor(false)
{

}

StageEffect::~StageEffect()
{
	// エフェクト削除
	m_effect.lock()->Kill();
}

void StageEffect::Init(const StageObjectStatus& status)
{
	// エフェクト生成
	m_effect = EffectManager::GetInstance().GenerateEffect(status.path + kFileExtension, status.pos);
	m_pos = status.pos;

	m_effect.lock()->SetRotate(status.euler * Geometry::kDegToRad);

	m_collidable = std::make_shared<NoCollidable>();
}

void StageEffect::Update()
{
	// 何もなし
}

void StageEffect::Draw() const
{
}

void StageEffect::CommitMove()
{
}

void StageEffect::Kill()
{
	m_effect.lock()->Kill();

	// 自身を削除
	Destroy();
}
