#pragma once
#include "UIBase.h"
#include <memory>
#include <vector>
#include <array>

struct UIStatus;
class Canvas;

// カーソルで選択できるようなUI
class SelectableUI abstract : public UIBase, public std::enable_shared_from_this<SelectableUI>
{
public:

	SelectableUI();
	virtual ~SelectableUI() {}

	// 自分の参照を設定
	void Init();

	// 遷移先を設定
	// すべてのSelectableがインスタンス化されてから実行すること
	void SetTransition(std::weak_ptr<Canvas> canvas);
	
	virtual void OnSelect() abstract;
	virtual void OnDiselect() abstract;

	void Update() override final
	{
		// 選択時か非選択時のUpdateを実行
		(this->*m_update)();
	}

	virtual void SelectUpdate() abstract;
	virtual void DiselectUpdate() abstract;

	// UpdateをSelect⇔Diselectに切り替える
	void InvertState()
	{
		if (m_update == &SelectableUI::DiselectUpdate)
		{
			m_update = &SelectableUI::SelectUpdate;
		}
		else
		{
			m_update = &SelectableUI::DiselectUpdate;
		}
	}

	// カーソルの遷移先
	std::weak_ptr<SelectableUI> RightUI() const { return m_rightUI; }
	std::weak_ptr<SelectableUI> LeftUI()  const { return m_leftUI;  }
	std::weak_ptr<SelectableUI> UpUI()    const { return m_upUI;    }
	std::weak_ptr<SelectableUI> DownUI()  const { return m_downUI;  }

	void SetRightUI(std::weak_ptr<SelectableUI> transition) { m_rightUI = transition; }
	void SetLeftUI (std::weak_ptr<SelectableUI> transition) { m_leftUI  = transition; }
	void SetUpUI   (std::weak_ptr<SelectableUI> transition) { m_upUI    = transition; }
	void SetDownUI (std::weak_ptr<SelectableUI> transition) { m_downUI  = transition; }

	// 最後に実行する
	static void DeletePSH();

protected:

	// 選択表示のハイライト
	static int s_highLightPSH;

	struct CBuffer
	{
		// 0～1
		float bright;
		// 0～1
		float alpha;
		float dammy[2];
	};

	int m_cBuffH = -1;
	CBuffer* m_cBuff = nullptr;

private:

	std::weak_ptr<SelectableUI> m_rightUI;
	std::weak_ptr<SelectableUI>  m_leftUI;
	std::weak_ptr<SelectableUI>    m_upUI;
	std::weak_ptr<SelectableUI>  m_downUI;

	using Update_t = void (SelectableUI::*)();
	Update_t m_update;
};