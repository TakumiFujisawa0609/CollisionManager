#include "Collision/CollisionManager.h"
#include <DxLib.h>
#include <memory>

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    // DXライブラリ初期化
    if (DxLib_Init() == -1) return -1;

    // 画像ロード（自分で差し替えてください）
    int boxGraph = LoadGraph("Data/box.png");     // Box 用
    int playerGraph = LoadGraph("Data/player.png"); // プレイヤー用

    // --- Collider + Rigidbody 設定 ---
    auto box = std::make_shared<BoxCollider>(
        Vector2{ 300, 300 }, Vector2{ 100, 100 }, PhysicsMode::Dynamic);
    auto boxRB = std::make_shared<Rigidbody>(10.0f); // 重め

    auto player = std::make_shared<BoxCollider>(
        Vector2{ 100, 100 }, Vector2{ 30, 30 }, PhysicsMode::Dynamic);
    auto playerRB = std::make_shared<Rigidbody>(1.0f); // 軽め

    CollisionManager::Instance().AddCollider(box, boxRB);
    CollisionManager::Instance().AddCollider(player, playerRB);

    // --- メインループ ---
    while (ProcessMessage() == 0)
    {
        // --- 入力 (WASD) ---
        Vector2 p = player->GetPosition();

        if (CheckHitKey(KEY_INPUT_W)) p.y -= 3.0f;
        if (CheckHitKey(KEY_INPUT_S)) p.y += 3.0f;
        if (CheckHitKey(KEY_INPUT_A)) p.x -= 3.0f;
        if (CheckHitKey(KEY_INPUT_D)) p.x += 3.0f;

        player->SetPosition(p);

        // --- 衝突 & 物理Update ---
        CollisionManager::Instance().Update();
        boxRB->Update();
        playerRB->Update();

        // --- 画面描画 ---
        ClearDrawScreen();

        // Box
        Vector2 boxCenter = box->GetCenterPosition();
        DrawRotaGraph(
            static_cast<int>(boxCenter.x),
            static_cast<int>(boxCenter.y),
            1.0,
            boxRB->GetRotation(),
            boxGraph, TRUE
        );

        // Player
        Vector2 playerCenter = player->GetCenterPosition();
        DrawRotaGraph(
            static_cast<int>(playerCenter.x),
            static_cast<int>(playerCenter.y),
            1.0,
            playerRB->GetRotation(),
            playerGraph, TRUE
        );

        // FPSを安定させる場合
        WaitTimer(16);

        ScreenFlip();
    }

    DxLib_End();
    return 0;
}