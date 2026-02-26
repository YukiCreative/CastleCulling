#pragma once
#include <algorithm>
#include <concepts>

template<typename T>
concept Numeric = 
	// ”äŠr‚Å‚«‚Ä
	std::totally_ordered<T> &&
	// ‘ã“ü‚Å‚«‚Ä
	std::assignable_from<T&, T> &&
	requires(T a, T b)
	{
		// Š|‚¯ZˆÈŠO‚ÌŒvZ‚ª‚Å‚«‚é
		{ a + b } -> std::same_as<T>;
		{ a - b } -> std::same_as<T>;
		{ a - b } -> std::same_as<T>;
	};

// ”ÍˆÍ‚ª§ŒÀ‚³‚ê‚½’l‚ğì‚è‚½‚¢‚Æ‚«‚Ég‚¤
// ¦“–‘R‚È‚ª‚çZp‰‰Zq‚ªÀ‘•‚³‚ê‚Ä‚¢‚È‚¢Œ^‚Å‚Íg‚¦‚Ü‚¹‚ñ
template <typename T, T Min, T Max>
struct RangeLimitedValue
{
private:
	const T kMinValue = Min;
	const T kMaxValue = Max;

	T m_value;

public:
	RangeLimitedValue()
	{
		m_value = kMinValue;
	}
	RangeLimitedValue(const T value)
	{
		m_value = std::clamp(value, kMinValue, kMaxValue);
	}
	void operator=(const RangeLimitedValue& other)
	{
		m_value = other.Value();
	}

	const T Value() const { return m_value; }

	void operator+=(const RangeLimitedValue& other)
	{
		*this = *this + other;
	}
	void operator+=(const T other)
	{
		*this = *this + other;
	}
	RangeLimitedValue<T, Min, Max> operator+(const RangeLimitedValue& other)
	{
		return m_value + other.Value();
	}
	RangeLimitedValue<T, Min, Max> operator+(const T other)
	{
		return m_value + other;
	}
	void operator-=(const RangeLimitedValue& other)
	{
		*this = *this - other;
	}
	void operator-=(const T other)
	{
		*this = *this - other;
	}
	RangeLimitedValue<T, Min, Max> operator-(const RangeLimitedValue& other)
	{
		return m_value - other.Value();
	}
	RangeLimitedValue<T, Min, Max> operator-(const T other)
	{
		return m_value - other;
	}

	// Å‘å”‚©‚Ç‚¤‚©
	bool IsMax() const { return m_value == kMaxValue; }

	// Å¬”‚©‚Ç‚¤‚©
	bool IsMin() const { return m_value == kMinValue; }
	void SetMax() { m_value = kMaxValue; }
	void SetMin() { m_value = kMinValue; }	
	// ¡‚Ì’l‚ªÅ‘å’l‚É‚½‚¢‚µ‚Ä‚Ç‚ê‚­‚ç‚¢‚ÌŠ„‡‚È‚Ì‚©•Ô‚·
	// 0`1
	// ¦float‚ÉƒLƒƒƒXƒg‚Å‚«‚éŒ^‚Å‚ ‚é‚±‚ÆB
	float GetRatio() const
	{
		float ratio = static_cast<float>(m_value) / static_cast<float>(kMaxValue);
		return std::clamp(ratio, 0.0f, 1.0f);
	}

	// —^‚¦‚ç‚ê‚½’l‚ªÅ‘å’l‚Ì‚Ç‚ê‚®‚ç‚¢‚ÌŠ„‡‚©•Ô‚µ‚Ü‚·
	float GetRatio(const T value)
	{
		float ratio = static_cast<float>(value) / static_cast<float>(kMaxValue);
		return std::clamp(ratio, 0.0f, 1.0f);
	}
};