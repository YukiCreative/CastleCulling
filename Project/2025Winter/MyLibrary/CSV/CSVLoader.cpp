#include "CSVLoader.h"

#include "MyLibrary/CSV/CSVBaseData.h"
#include "MyLibrary/CSV/CSVCreator.h"

#include <fstream>
#include <cassert>
#include <sstream>

CSVBaseData CSVLoader::LoadCSV(const std::string& loadPath, const std::string& _header)
{
	CSVBaseData result{};

	std::ifstream input(loadPath);
	if (!input) // csvが読めない時
	{
		input.close();
		// 新しくCSVを作る
		CSVCreator::CreateCSVWithExtension(loadPath, _header);
	}
	assert(input && "CSVが読み込めなかったので新しくその名前のCSVを作成しました");

	std::string header;
	std::getline(input, header);
	// ヘッダを照合
	assert(header == _header && "ヘッダが違いました");

	std::string row;

	while (std::getline(input, row))
	{
		std::istringstream iStream(row);
		std::vector<std::string> rowData;

		std::string item;
		while (std::getline(iStream, item, ','))
		{
			rowData.emplace_back(item);
		}

		result.data.emplace_back(rowData);
	}

	return result;
}
