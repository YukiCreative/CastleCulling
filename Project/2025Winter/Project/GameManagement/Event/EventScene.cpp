#include "EventScene.h"

#include "MyLibrary/Physics/NoCollidable.h"
#include "MyLibrary/Actor/ActorController.h"
#include "MyLibrary/CSV/CSVLoader.h"
#include "MyLibrary/CSV/CSVBaseData.h"
#include "MyLibrary/Camera/CameraController.h"
#include "MyLibrary/Camera/Camera.h"
#include "MyLibrary/Scene/SceneController.h"
#include "MyLibrary/UI/FadeManager.h"
#include "MyLibrary/UI/UIController.h"
#include "MyLibrary/UI/Canvas.h"
#include "MyLibrary/UI/SelectableController.h"
#include "MyLibrary/Core/Input.h"
#include "MyLibrary/Sound/SoundManager.h"

#include "Project/Scene/SceneResult.h"
#include "Project/Scene/SceneGame.h"
#include "Project/Player/Player.h"
#include "Project/Field/BattleWall.h"
#include "Project/GameManagement/GameStatus.h"

#include "EventData.h"
#include "EventTaskBase.h"
#include "MoveTask.h"

namespace
{
	// データの要素の種類
	const std::string kHeader = "BehaviorKind,Prompt,Prompt2,Start,Duration,Pos1X,Pos1Y,Pos1Z,Pos2X,Pos2Y,Pos2Z";
}

EventScene::EventScene() :
	Actor(false)
{
}

void EventScene::Init(const std::string& loadData, std::shared_ptr<ActorController> controller, std::shared_ptr<UIController> UI)
{
	// どうして空のオブジェクトに当たり判定のデータを入れないといけないのでしょう…
	// 次ゲーム作るときは当たり判定関連の処理を分離した基底クラスを作ろう
	m_collidable = std::make_shared<NoCollidable>();

	// CSV読み込み
	CSVLoader loader;
	m_eventDatas = std::make_shared<EventDatas>(loader.LoadCSV(loadData, kHeader));

	// 読み込んだ振る舞いの中で一番最後に終了する物を探してその時間を記憶
	int latestFrame = 0;
	for (auto& behavior : m_eventDatas->behaviors)
	{
		int endFrame = behavior->startFrame + behavior->durationFrame;
		if (endFrame > latestFrame)
		{
			latestFrame = endFrame;
		}
	}
	m_eventTotalFrame = latestFrame;

	m_actors = controller;
	m_UI = UI;

	// プレイヤーを探して覚えておく
	// にしても長いな
	m_player = std::dynamic_pointer_cast<Player>(m_actors->SearchActor([&](std::shared_ptr<Actor> actor) { return actor->GetName() == "Player"; }).front());

	// プレイヤーが取得できてたら
	if (!m_player.expired())
	{
		// プレイヤーを操作禁止に
		m_player.lock()->SetIsOperable(false);
	}

	InitMap();
}

void EventScene::Update()
{
	// やりたいこと
	// 特定のタイミングで特定の操作を行う
	// カメラのイージング開始、字幕表示、プレイヤーアニメーション変更etc...

	// それらのデータを記録したcsvを作って読み込まなければいけないし、
	// 特定の操作に必要なプレイヤーなどをどうやって把握すればいいか見当もつかない

	std::list<std::shared_ptr<EventBehavior>> aliveBeheviors;

	for (auto&  behavior : m_eventDatas->behaviors)
	{
		// 実行するタイミングが来たら
		if (m_frame >= behavior->startFrame)
		{
			assert(m_behaviorMap.contains(behavior->kind) && "存在しない種類のイベントです");
			// 振る舞いの内容を見て処理を実行
			m_behaviorMap[behavior->kind](behavior);
			// 実行したらその振る舞いは消す(残さない)
		}
		else
		{
			// これ思ったけどめっちゃメモリの位置移動するよな
			aliveBeheviors.emplace_back(behavior);
		}
	}

	// 複数フレームにまたがる処理(移動など)を実行する
	for (auto& task : m_taskList)
	{
		// 処理実行
		task->Update();
	}

	// 終了したタスクを消す
	m_taskList.remove_if([](std::shared_ptr<EventTaskBase>& task) { return task->IsEnd(); });

	m_eventDatas->behaviors = aliveBeheviors;
	++m_frame;

	// イベントの総時間を超えたらイベントシーンを終了
	// インスタンスを破棄する
	// +1しているのはカメラのイージングでバグが発生したため
	if (m_frame > m_eventTotalFrame + 1)
	{
		EndEvent();
	}
}

void EventScene::Draw() const
{
}

void EventScene::CommitMove()
{
}

void EventScene::InitMap()
{
	m_sceneFactory["SceneResult"] = [&]()
		{
			return std::make_shared<SceneResult>();
		};
	m_sceneFactory["SceneGame"] = [&]()
		{
			return std::make_shared<SceneGame>();
		};

	m_behaviorMap["CreateCamera"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// 新しくカメラを生成
			std::shared_ptr<Camera> camera = std::make_shared<Camera>();
			// pos1の位置からpos2の位置に向くカメラを生成
			Vector3 targetToCamera = behavior->pos1 - behavior->pos2;
			camera->Init(behavior->pos2, targetToCamera.GetNormalize(), targetToCamera.Magnitude());
			CameraController::GetInstance().AddCamera(camera);
			++m_cameraCount;
		};
	m_behaviorMap["SetCameraDir"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// 今のカメラの注視点→カメラ　の向きを設定する
			auto camera = CameraController::GetInstance().GetCurrentCamera();
			camera->SetCameraDir(behavior->pos1);
		};
	m_behaviorMap["CameraMove"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// 今のカメラを動かす

			// CreateCameraと同じく、移動後の位置を示すカメラを新しく生成
			std::shared_ptr<Camera> camera = std::make_shared<Camera>();
			camera->Init();
			camera->SetTargetPos(behavior->pos2);
			Vector3 targetToCamera = behavior->pos1 - behavior->pos2;
			camera->SetTargetDir(targetToCamera.GetNormalize());
			camera->SetTargetDistance(targetToCamera.Magnitude());

			// durationFrameでイージングが完了するように設定      ↓durationFrameかけて1になる数を計算
			CameraController::GetInstance().EasingCamera(camera, 1.0f / behavior->durationFrame);
		};

	m_behaviorMap["ModelAnimation"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// Actorを探してモデルのアニメーションを変える
			auto actors = m_actors->SearchActor([&](std::shared_ptr<Actor> actor) { return actor->GetName() == behavior->prompt; });
			// 同名のものすべてに適用する
			for (auto& actor : actors)
			{
				// モデルがあるかどうかなんて気にしない
				// durationでループ判定する
				actor->ChangeAnimation(behavior->prompt2, static_cast<bool>(behavior->durationFrame));
			}
		};

	m_behaviorMap["ModelRotation"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// Actorを探してモデルの向きを変える
			auto actors = m_actors->SearchActor([&](std::shared_ptr<Actor> actor) { return actor->GetName() == behavior->prompt; });
			// 同名のものすべてに適用する
			for (auto& actor : actors)
			{
				// モデルがあるかどうかなんて気にしない
				// pos1の方向に向ける
				actor->RotateModelXZ(behavior->pos1);
			}
		};

	m_behaviorMap["FadeOutIn"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			FadeManager::GetInstance().FadeOutIn(behavior->durationFrame);
		};

	m_behaviorMap["SceneChangeWithFade"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// フェードはシングルトンクラスで独立しているのでイベントシーンが終わっても指示通り動きます
			// フェード時間は全体でduration x 2フレームになる
			SceneController::GetInstance().ChangeSceneWithFade(m_sceneFactory[behavior->prompt](), behavior->durationFrame);
		};
	m_behaviorMap["SceneStackWithFade"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// フェードはシングルトンクラスで独立しているのでイベントシーンが終わっても指示通り動きます
			// フェード時間は全体でduration x 2フレームになる
			SceneController::GetInstance().StackSceneWithFade(m_sceneFactory[behavior->prompt](), behavior->durationFrame);
		};
	m_behaviorMap["ModelSetPos"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// 名前で検索
			auto actors = m_actors->SearchActor([&](std::shared_ptr<Actor> actor) { return actor->GetName() == behavior->prompt; });
			// 位置を動かす
			for (auto& actor : actors)
			{
				actor->SetPos(behavior->pos1);
			}
		};
	m_behaviorMap["ActorMove"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// 名前で検索して
			auto actors = m_actors->SearchActor([&](std::shared_ptr<Actor> actor) { return actor->GetName() == behavior->prompt; });
			// 位置を等速直線運動するタスクを追加
			for (auto& actor : actors)
			{
				auto moveTask = std::make_shared<MoveTask>(behavior);
				moveTask->SetActor(actor);
				m_taskList.emplace_back(moveTask);
			}
		};
	m_behaviorMap["CameraShake"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// 今のカメラを振動させる
			CameraController::GetInstance().GetCurrentCamera()->SetShake(behavior->durationFrame, static_cast<int>(behavior->pos1.x));
		};
	m_behaviorMap["TimeScale"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// TimeScale変化
			TimeScale::GetInstance().SetTimeScale(behavior->pos1.x, behavior->durationFrame);
		};
	m_behaviorMap["ResetTimeScale"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// TimeScale解除
			// これをしないと他の演出が機能しなくなるので注意
			TimeScale::GetInstance().ResetTimeScale();
		};
	m_behaviorMap["DeleteBattleWall"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// 戦闘時の障壁を探して消す
			auto walls = m_actors->SearchActor([&](std::shared_ptr<Actor> actor) {return actor->GetName() == "BattleWall"; });
			for (auto& wall : walls)
			{
				std::static_pointer_cast<BattleWall>(wall)->DeleteWall();
				wall->Destroy();
			}
		};
	m_behaviorMap["ButtonSelect"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// UIから指定名のボタンを探してそれを選択した状態にする
			m_UI->GetCanvas(behavior->prompt)->GetSelectableController()->SelectUI(behavior->prompt2);
		};
	m_behaviorMap["ExitButtonFocus"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// ボタン非選択状態に以降
			m_UI->GetCanvas(behavior->prompt)->GetSelectableController()->ExitFocus();
		};
	m_behaviorMap["PlaySound"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// 音鳴らす
			// durationでピッチのばらつきを付けられる
			SoundManager::GetInstance().Play(behavior->prompt, behavior->durationFrame);
		};
	m_behaviorMap["HideUI"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// UIを非表示に
			m_UI->SetVisibility(false);
		};
	m_behaviorMap["ShowUI"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// UIを表示
			m_UI->SetVisibility(true);
		};
	m_behaviorMap["ChangeGameStateClear"] = [&](std::shared_ptr<EventBehavior> behavior)
		{
			// 今まさにクリアした
			GameStatus::GetGameState() = GameStatus::Statement::kCleared;
		};
}

void EventScene::EndEvent()
{
	// 生成したカメラを削除
	for (int i = 0; i < m_cameraCount; ++i)
	{
		CameraController::GetInstance().RemoveCamera();
	}
	// プレイヤーがいるなら操作可能に
	if (!m_player.expired())
	{
		m_player.lock()->SetIsOperable(true);
	}
	Destroy();
}