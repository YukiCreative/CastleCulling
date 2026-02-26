#pragma once
#include <vector>
#include <string>

struct CSVBaseData
{
public:
	std::vector<std::vector<std::string>> data;

	// 列の要素数、つまり、縦の線の数。増えるとCSVは横に伸びる ||
	int ColumnSize() const { return static_cast<int>(data[0].size()); }

	// 行の要素数、つまり、横の線の数。増えるとCSVは縦に伸びる ＝
	int RowSize() const { return static_cast<int>(data.size()); }
};