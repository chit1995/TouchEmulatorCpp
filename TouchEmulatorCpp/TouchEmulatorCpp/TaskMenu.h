// Copyright (c) 2026 chit1995
// Released under the MIT license
// https://opensource.org/licenses/mit-license.php

#ifndef TASKMENU_H
#define TASKMENU_H

#include <windows.h>
#include <shellapi.h>

// カスタムメッセージとID
#define WM_TRAYICON (WM_USER + 100)
#define ID_TRAY_START 1001
#define ID_TRAY_STOP  1002
#define ID_TRAY_EXIT  1003

class TaskMenu {
public:
    TaskMenu();
    ~TaskMenu();

    bool Initialize();
    void HandleTrayMessage(LPARAM lParam); // 右クリックなどの検知
    void HandleCommand(WPARAM wParam);    // Start/Stopなどの実行
    void UpdateStatus(bool running);       // 内部状態の切り替え

    bool IsExitRequested() const { return m_exitRequested; }
    static LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

private:
    void ShowPopupMenu();

    HWND m_hWnd;
    HWND m_notifyWnd = NULL;
    NOTIFYICONDATA m_nid;
    bool m_isRunning;
    bool m_exitRequested;
};

#endif