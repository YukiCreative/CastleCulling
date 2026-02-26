#include "TransparentDraw.h"

#include "MyLibrary/Model/Model.h"

#include <DxLib.h>

TransparentDraw::TransparentDraw()
{
}

TransparentDraw::~TransparentDraw()
{
}

TransparentDraw& TransparentDraw::GetInstance()
{
	static TransparentDraw instance;
	return instance;
}

void TransparentDraw::Draw()
{
	for (const auto& model : m_models)
	{
		model->Draw();
	}

	m_models.clear();
}

void TransparentDraw::AddDraw(std::shared_ptr<Model> model)
{
	m_models.push_back(model);
}
