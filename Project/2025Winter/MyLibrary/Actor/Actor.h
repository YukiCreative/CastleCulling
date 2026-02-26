#pragma once
#include "ActorKind.h"
#include "MyLibrary/Geometry/Vector3.h"
#include <vector>
#include <memory>
#include <string>
#include <cassert>
#include "ActorAttribute.h"

class Collidable;
class Rigid;
class Collider3D;
class Actor;

// ゲーム内に登場する物体
class Actor abstract : public ActorAttribute
{
public:
	Actor(const bool canLockOn);
	virtual ~Actor();

	void ClearActorList();
	virtual void Update() abstract;
	virtual void Draw() const abstract;

	const Vector3&  GetPos()  const { return m_pos; }
	void  SetPos (const Vector3& pos) { m_pos = pos; }
	bool        CanCollide() const;
	Collidable& GetCollidable() const;
	bool        HasCol() const;
	Collider3D& GetCol() const;
	bool        HasRigid() const;
	Rigid&      GetRigid() const;
	bool        IsGround() const;
	const ActorKind GetKind() const;
	const bool		IsAlive() const;
	std::string		GetName() const { return m_name; }
	virtual void    OnCollisionEnter(std::shared_ptr<Actor> other) {}
	virtual void    OnCollisionStay(std::shared_ptr<Actor> other) {}
	virtual void    OnCollisionExit(std::shared_ptr<Actor> other) {}
	// 押し戻し後の移動量を反映させる時間
	virtual void    CommitMove() abstract;

	// 何かActorを生成したか
	const bool IsSpawnedActor() const;
	std::vector<std::shared_ptr<Actor>> GetSpawnActor();

	void SetStopFrame(const int frame);
	bool IsStop() const;
	void CountStopFrame();
	// このActorを削除
	void Destroy();

	// このActorのモデルのアニメーションを変更する
	// もちろんモデルがないやつは何も起こらない
	// EventSceneクラスのために無理やり作ったやつなので、ライブラリとしては無い方がいい
	virtual void ChangeAnimation(const std::string& animName, const bool isLoop) { assert(false && "関数が定義されてない"); }
	// 指定された向きにモデルを向ける
	virtual void RotateModelXZ(const Vector3& dir) { assert(false && "関数が定義されてない"); }

protected:
	Vector3 m_pos;
	std::shared_ptr<Collidable> m_collidable;
	ActorKind m_kind;
	int m_stopFrame;
	// この名前でActorを検索できるようにする
	std::string m_name = "";

protected:
	// Actorを生成する
	// 生成したものはActorControllerに渡され、次のフレームから動き出す
	void SpawnActor(std::shared_ptr<Actor> spawnActor);

private:

	// Controllerがこれを確認してオブジェクトリストに追加する
	// Actorから何か申し出る必要はない
	std::vector<std::shared_ptr<Actor>> m_spawnActorList;
	bool m_isAlive;
};