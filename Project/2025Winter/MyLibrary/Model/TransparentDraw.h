#pragma once

#include <memory>
#include <list>

class Model;

// “§‰ßƒ‚ƒfƒ‹‚Ì‚½‚ß‚É’x‚ê‚Ä•`‰æ‚·‚é‚½‚ß‚Ì‹@”\‚ğ’ñ‹Ÿ‚·‚é
class TransparentDraw
{
private:
	TransparentDraw();
	TransparentDraw(const TransparentDraw&) = delete;
	void operator=(const TransparentDraw&) = delete;

public:
	~TransparentDraw();

	static TransparentDraw& GetInstance();

	// ‚±‚ÌƒtƒŒ[ƒ€‚É“o˜^‚³‚ê‚½•`‰æˆ—‚ğÁ‰»‚·‚é
	void Draw();

	// •`‰æ‚ğ’Ç‰Á
	void AddDraw(std::shared_ptr<Model> model);

private:

	std::list<std::shared_ptr<Model>> m_models;
};