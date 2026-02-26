#pragma once
#include <string>
#include <fstream>

// Excelの名前を付けて保存から作成したCSVが純粋なCSVじゃなかったので
// 自前でCSVを作るツールが必要になった
// 本当にただただ作るだけ
// 
// 使い方
// CSVを作りたい時にCreateCSVを呼ぶだけ
// 作り終わったら消してください
namespace CSVCreator
{
	// 指定されたパスと名前のCSVを作ります
	// 拡張子は付けなくていいです
	inline void CreateCSVWithoutExtension(const std::string& createPath)
	{
		// すでに存在してるときは何も起こらない
		std::ofstream output(createPath + ".csv");

		// 閉じる
		output.close();
	}

	// CSVを作成～.csvがパスに入っちゃっている時のための関数
	inline void CreateCSVWithExtension(const std::string& createPath)
	{
		std::ofstream output(createPath);

		output.close();
	}

	// CSVを作成～.csvがパスに入っちゃっている時のための関数
	// 一番最初の行も入れられます
	inline void CreateCSVWithExtension(const std::string& createPath, const std::string& header)
	{
		std::ofstream output(createPath);

		output << header << std::endl;

		output.close();
	}
}

