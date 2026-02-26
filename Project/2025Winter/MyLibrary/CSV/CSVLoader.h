#pragma once

#include <string>
#include <vector>

struct CSVBaseData;

class CSVLoader
{
public:

	// CSVを読み込んで得た文字列の塊を返します
	// 一行目をヘッダとして読み込み、第二引数と合致しない場合はエラります
	CSVBaseData LoadCSV(const std::string& loadPath, const std::string& _header);

private:



};

