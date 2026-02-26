#pragma once

#include <string>
#include <unordered_map>

// 3Dモデルを読みこんで複製する
class ModelStore
{
private:

	ModelStore();
	ModelStore(const ModelStore&) = delete;
	void operator=(const ModelStore&) = delete;

public:

	static ModelStore& GetInstance();

	void Init();
	// モデル開放処理
	void End();

	// 指定されたモデルを読み込んでハンドルを記憶する
	// すでに読み込まれているときは何もしません(エラーも吐かない)
	void AddModel(const std::string& modelName);

	// 読み込んだモデルを削除します
	// 何もないときはエラー出す
	void DeleteModel(const std::string& modelName);

	// すべてのモデルを解放
	void ClearHandle();

	// 指定されたモデルのハンドルを複製します
	// 普通に読み込むより目盛りを節約できる
	// 要素がないときはエラーを吐きます
	const int DupilicateHandle(const std::string& modelName);

private:

	std::unordered_map<std::string, int> m_handleMap;

};

