#include "UIBase.h"
#include "Project/CSV/UIStatus.h"

UIBase::UIBase()
{
}

const std::string& UIBase::GetName() const
{
	return m_data->name;
}

const std::string& UIBase::GetKind() const
{
	return m_data->kind;
}

void UIBase::SetPos(const Vector2& pos)
{
	m_data->pos = pos;
}

const Vector2& UIBase::GetPos() const
{
	return m_data->pos;
}

void UIBase::SetScale(float scale)
{
	m_data->scale = scale;
}

float UIBase::GetScale() const
{
	return m_data->scale;
}