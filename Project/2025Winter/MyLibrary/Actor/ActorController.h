#pragma once
#include <memory>
#include <list>
#include <unordered_map>
#include <functional>

class Actor;
class Physics;
class UIBase;
class Enemy;
class Camera;

// Actorをまとめて処理する
// 当たり判定も捜査する
class ActorController
{
public:

	void Init();

	void AddActor(std::shared_ptr<Actor> addActor);
	void Update();
	void Draw() const;

	// カメラの当たり判定
	void CameraCollision(std::shared_ptr<Camera> camera);

	// 条件にあったActorをすべて返します
	std::vector<std::shared_ptr<Actor>> SearchActor(std::function<bool(std::shared_ptr<Actor>)>) const;

private:
	std::vector<std::shared_ptr<Actor>> m_actors;
	// 重力、当たり判定、押し戻し
	std::shared_ptr<Physics> m_physics;

	// デバッグ用
	// 当たり判定を描画するか
	bool m_isDrawColRange = false;
};