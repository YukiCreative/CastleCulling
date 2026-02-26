#pragma once

#include <string>

namespace Dialog
{
	// 実行するとダイアログが生えて、ゲームループが止まる
	// YesかNoを選択するとtrueかfalseが帰ってきて実行が再開される
	bool Dialog(const std::string& message);
}