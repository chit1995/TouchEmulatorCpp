// Copyright (c) 2026 chit1995
// Released under the MIT license
// https://opensource.org/licenses/mit-license.php

#include <windows.h>
#include "TaskMenu.h"
#include "HookHandler.h"

// アプリケーションの初期化（ウィンドウを隠すなど）
HWND SetupWindow() {
    HWND hWnd = GetConsoleWindow();
    // デバッグ時は SW_SHOW に、本番は SW_HIDE に
    ShowWindow(hWnd, SW_HIDE);
    return hWnd;
}

// メッセージループ処理
void RunMessageLoop(TaskMenu& menu) {
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg); // すべての判断は WindowProc に任せる

        if (menu.IsExitRequested()) break;
    }
}

int main() {
    // 1. 準備
    SetupWindow();
    TaskMenu menu;

    HookHandler hook; // フック管理クラスのインスタンス化

    if (!menu.Initialize()) return 1;

    // フックのインストール（この時点では m_enabled = false なので動作はしません）
    if (!hook.InstallHooks()) {
        MessageBox(NULL, L"Failed to install hooks.", L"Error", MB_ICONERROR);
        return 1;
    }

    // 2. 実行
    RunMessageLoop(menu);

    // 3. 終了（スコープを抜ければTaskMenuのデストラクタでアイコンが消える）
    return 0;
}