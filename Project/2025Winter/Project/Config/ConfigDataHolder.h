#pragma once

#include "MyLibrary/Utility/RangeLimitedValue.h"
#include "MyLibrary/Geometry/Geometry.h"

// 設定のデータを読み込んだり書き込んだりする
class ConfigDataHolder
{
private:
	ConfigDataHolder();
	ConfigDataHolder(const ConfigDataHolder&) = delete;
	void operator=(const ConfigDataHolder&) = delete;

public:

	static ConfigDataHolder& GetInstance();

	float GetCameraRotSpeed() const { return m_data.m_cameraRotSpeed.Value()  ; }
	void SetCameraRotSpeed(const float speed) { m_data.m_cameraRotSpeed = speed; }

	bool IsCameraReverseH () const { return m_data.m_isCameraReverseH; }
	bool IsCameraReverseV () const { return m_data.m_isCameraReverseV; }
	void InverseCameraReverseH();
	void InverseCameraReverseV();
	bool IsAutoLockOn() const { return m_data.m_isAutoLockOn; }
	void InverseAutoLockOn();

	// このインスタンスの設定データをファイルのデータで初期化
	void LoadData();
	// このインスタンスの設定データをファイルに保存
	void SaveData();
	// 今のメモリ上のデータをデフォルトに
	// 保存するときは変わらずSaveを
	void ResetData();

	// 現在の設定が保存されている内容と違うとtrue
	// 検証のためにファイルをロードする
	bool CheckChanges();

private:

	struct ConfigDatas
	{
		// デフォルト値

		RangeLimitedValue<float, 0.1f, 1.0f> m_cameraRotSpeed = 0.1f;
		bool m_isCameraReverseH = false;
		bool m_isCameraReverseV = false;
		// 攻撃対象を自動でロックオン
		bool m_isAutoLockOn = true;

		// これ設定増えるたびに編集しないといけなくないですか
		bool operator==(const ConfigDatas& other) const // <- const をつける
		{
			return std::abs(m_cameraRotSpeed.Value() - other.m_cameraRotSpeed.Value()) < Geometry::kEpsilon &&
				!(m_isCameraReverseH ^ other.m_isCameraReverseH) &&
				!(m_isCameraReverseV ^ other.m_isCameraReverseV) &&
				!(m_isAutoLockOn ^ other.m_isAutoLockOn);
		}
	};

	ConfigDatas m_data;

private:

	// データファイルをロードして引数の構造体を更新する
	void LoadData(ConfigDatas& buf);
};

