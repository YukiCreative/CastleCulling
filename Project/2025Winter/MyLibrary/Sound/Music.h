#pragma once
#include <string>

// 長い音声ファイルを流す
class Music
{
private:
	Music();
	Music(const Music&) = delete;
	void operator=(const Music&) = delete;

public:
	static Music& GetInstance();

	void Init();
	// フェードなど
	// Applicationで読んでください
	void Update();

	void Play(const std::string& path);
	void Loop(const bool& loopOrNot);
	bool IsPlaying() const;
	void Stop() const;
	// 0~255
	// 255が等倍の音量
	void SetVolume(const int volume) const;
	// frameかけて曲を切り替える
	void FadeMusic(const std::string& path, const int frame);

private:

	int m_playType;
	float m_fadeParam = 0.0f;
	float m_fadeSpeed = 0.0f;
	bool m_isFading = false;
	std::string m_nowPlayingFilePath;
	int m_musicH = -1;
	int m_fadeMusicH = -1;

private:

	void StopStreamingMusic();
};