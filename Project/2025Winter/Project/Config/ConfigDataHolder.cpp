#include "ConfigDataHolder.h"
#include <string>
#include <DxLib.h>
#include <cassert>
#include <fstream>

namespace
{
	const std::string kFilePath = "Data/Save/Config.dat";
}

ConfigDataHolder::ConfigDataHolder()
{
}

ConfigDataHolder& ConfigDataHolder::GetInstance()
{
	static ConfigDataHolder instance;
	return instance;
}

void ConfigDataHolder::InverseCameraReverseH()
{
	m_data.m_isCameraReverseH = !m_data.m_isCameraReverseH;

#if _DEBUG

	if (IsCameraReverseH())
	{
		printf("カメラH反転：ON\n");
	}
	else
	{
		printf("カメラH反転：OFF\n");
	}

#endif
}

void ConfigDataHolder::InverseCameraReverseV()
{
	m_data.m_isCameraReverseV = !m_data.m_isCameraReverseV;


#if _DEBUG

	if (IsCameraReverseV())
	{
		printf("カメラV反転：ON\n");
	}
	else
	{
		printf("カメラV反転：OFF\n");
	}

#endif
}

void ConfigDataHolder::InverseAutoLockOn()
{
	m_data.m_isAutoLockOn = !m_data.m_isAutoLockOn;


#if _DEBUG

	if (IsAutoLockOn())
	{
		printf("自動ロックオン：ON\n");
	}
	else
	{
		printf("自動ロックオン：OFF\n");
	}

#endif
}

void ConfigDataHolder::LoadData(ConfigDatas& buf)
{
	const int fileH = FileRead_open(kFilePath.c_str());
	if (fileH == -1)
	{
		assert(false && "コンフィグファイルが見つからなかった");
		return;
	}

	// 一括で読み込む
	// 文字列など、サイズがわからないデータを読む場合は改良が必要
	int result = FileRead_read(&buf, sizeof(ConfigDatas), fileH);
	if (result == -1)
	{
		assert(false && "コンフィグファイルの読み込みに失敗した");
		return;
	}

	FileRead_close(fileH);
}

void ConfigDataHolder::LoadData()
{
	LoadData(m_data);
}

void ConfigDataHolder::SaveData()
{
	// DxLibにファイル書き込みがないのがks

	std::ofstream file(kFilePath, std::ios::binary);

	if (!file.is_open())
	{
		assert(false && "ファイルが開けなかった");
		return;
	}

	file.write(reinterpret_cast<const char*>(&m_data), sizeof(ConfigDatas));

	file.close();
}

void ConfigDataHolder::ResetData()
{
	m_data = ConfigDatas{};
}

bool ConfigDataHolder::CheckChanges()
{
	// ファイルを読み込む
	ConfigDatas data{};
	LoadData(data);

	// 一緒かどうかチェック
	return !(m_data == data);
}