#include "Music.h"
#include <algorithm>
#include <DxLib.h>
#include <cassert>

Music::Music() :
	m_playType(DX_PLAYTYPE_LOOP),
	m_nowPlayingFilePath()
{
}

Music& Music::GetInstance()
{
	static Music instance;
	return instance;
}

void Music::Init()
{
}

void Music::Update()
{
	// 再生が止まっていたら
	if (!CheckSoundMem(m_musicH))
	{
		// 消す
		StopStreamingMusic();
	}

	// フェードが実行中なら
	if (m_isFading)
	{
		m_fadeParam += m_fadeSpeed;
		// 旧BGMは小さく、
		ChangeVolumeSoundMem(static_cast<int>((1.0f - m_fadeParam) * 255.0f), m_musicH);
		// 新BGMは大きく
		ChangeVolumeSoundMem(static_cast<int>(m_fadeParam * 255.0f), m_fadeMusicH);
		// 流れている音楽が完全に切り替わったら
		if (m_fadeParam > 1.0f)
		{
			// フェード終わり
			m_isFading = false;

			StopStreamingMusic();

			// ハンドルを移行
			m_musicH = m_fadeMusicH;
			m_fadeMusicH = -1;
		}
	}
}

void Music::Play(const std::string& path)
{
	// 流そうとしている音楽が同じ奴なら、そのままにする
	if (m_nowPlayingFilePath == path) return;

	// まず今流れているであろう曲を止める
	StopStreamingMusic();

	m_nowPlayingFilePath = path;
	// ストリーミング読み込み
	SetCreateSoundDataType(DX_SOUNDDATATYPE_FILE);
	m_musicH = LoadSoundMem(path.c_str(), m_playType);
	assert(m_musicH != -1 && "BGMの読み込みに失敗した:ファイルが見つからない？");
	// 元に戻しとく
	SetCreateSoundDataType(DX_SOUNDDATATYPE_MEMNOPRESS);
	int result = PlaySoundMem(m_musicH, m_playType);
	assert(result != -1 && "BGMの再生に失敗した");
}

void Music::Loop(const bool& loopOrNot)
{
	m_playType = loopOrNot ? DX_PLAYTYPE_LOOP : DX_PLAYTYPE_BACK;
}

bool Music::IsPlaying() const
{
	return CheckSoundMem(m_musicH);
}

void Music::Stop() const
{
	StopSoundMem(m_musicH);
}

void Music::SetVolume(const int volume) const
{
	// SetVolueとか要らねえだろ
	ChangeVolumeSoundMem(volume, m_musicH);
}

void Music::FadeMusic(const std::string& path, const int frame)
{
	// 同じ曲なら切り替えない
	if (path == m_nowPlayingFilePath) return;

	// すでにフェード中なら、
	// 今のフェード先の曲を消す
	if (m_isFading)
	{
		// 音声停止
		StopSoundMem(m_fadeMusicH);
		// データ削除
		DeleteSoundMem(m_fadeMusicH);
		m_fadeMusicH = -1;
	}

	m_nowPlayingFilePath = path;

	// frame回この値を足したら1になる数
	m_fadeSpeed = 1.0f / frame;

	m_fadeParam = 0.0f;
	m_isFading = true;

	// Playと同じ処理
	// ストリーミング読み込み
	SetCreateSoundDataType(DX_SOUNDDATATYPE_FILE);
	m_fadeMusicH = LoadSoundMem(path.c_str(), m_playType);
	assert(m_fadeMusicH != -1 && "BGMの読み込みに失敗した:ファイルが見つからない？");
	// 元に戻しとく
	SetCreateSoundDataType(DX_SOUNDDATATYPE_MEMNOPRESS);
	int result = PlaySoundMem(m_fadeMusicH, m_playType);
	assert(result != -1 && "BGMの再生に失敗した");
}

void Music::StopStreamingMusic()
{
	// 読み込んでない時はDeleteを通らないようにする
	// ないと思うけど
	if (m_musicH == -1) return;

	// 音声停止 多分ストリーミングはこれをしないとバグるはず
	StopSoundMem(m_musicH);
	// データ削除
	DeleteSoundMem(m_musicH);
	m_musicH = -1;
}